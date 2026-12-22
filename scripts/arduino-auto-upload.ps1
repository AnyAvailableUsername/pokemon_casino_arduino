param(
    [string]$WorkspaceFolder = ".",
    [string]$CompileFqbn = "SparkFun:avr:promicro:cpu=16MHzatmega32U4",
    [string]$UploadFqbn = "arduino:avr:leonardo",
    [switch]$Bootstrap,
    [ValidateRange(1, 60)]
    [int]$BootloaderTimeoutSeconds = 15,
    [ValidateRange(1, 3600)]
    [int]$UploadTimeoutSeconds = 30
)

function Get-BoardPortByFqbn([string]$Fqbn) {
    $boardList = arduino-cli board list --json | ConvertFrom-Json
    foreach ($entry in $boardList.detected_ports) {
        foreach ($board in $entry.matching_boards) {
            if ($board.fqbn -eq $Fqbn) {
                return $entry.port.address
            }
        }
    }
    return $null
}

function Get-ApplicationPort {
    $boardList = arduino-cli board list --json | ConvertFrom-Json
    foreach ($entry in $boardList.detected_ports) {
        $vid = $entry.port.properties.vid
        $usbPid = $entry.port.properties.pid
        if (
            ($vid -eq "0x1B4F" -and $usbPid -in @("0x9205", "0x9206")) -or
            ($vid -eq "0x2341" -and $usbPid -eq "0x8037")
        ) {
            return $entry.port.address
        }

        foreach ($board in $entry.matching_boards) {
            if ($board.name -match "Arduino Micro|SparkFun Pro Micro") {
                return $entry.port.address
            }
        }
    }
    return $null
}

Write-Host ("Compiling for: " + $CompileFqbn)
Write-Host ("Bootloader profile: " + $UploadFqbn)

$buildPath = Join-Path ([System.IO.Path]::GetTempPath()) (
    "pokemon-casino-build-" + [guid]::NewGuid().ToString("N")
)

arduino-cli compile --fqbn $CompileFqbn --output-dir $buildPath $WorkspaceFolder
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

$hexFile = Get-ChildItem -Path $buildPath -Filter "*.ino.hex" |
    Select-Object -First 1
if (-not $hexFile) {
    Write-Warning ("No sketch HEX file found in " + $buildPath)
    exit 2
}

if ($Bootstrap) {
    Write-Host "Bootstrap mode: double-pulse RST to GND now."
} else {
    $applicationPort = Get-ApplicationPort
    if (-not $applicationPort) {
        Write-Warning "No Pro Micro application port detected."
        exit 3
    }

    Write-Host ("Sending BOOTLOADER command over " + $applicationPort)
    $serialPort = New-Object System.IO.Ports.SerialPort(
        $applicationPort,
        9600,
        [System.IO.Ports.Parity]::None,
        8,
        [System.IO.Ports.StopBits]::One
    )
    $serialPort.DtrEnable = $true
    $serialPort.ReadTimeout = 50
    $serialPort.WriteTimeout = 1000
    try {
        $serialPort.Open()
        $serialPort.Write("BOOTLOADER`n")
        $drainUntil = [DateTime]::UtcNow.AddMilliseconds(500)
        while ([DateTime]::UtcNow -lt $drainUntil) {
            try {
                [void]$serialPort.ReadExisting()
            } catch {
                break
            }
            Start-Sleep -Milliseconds 20
        }
    } finally {
        if ($serialPort.IsOpen) {
            $serialPort.Close()
        }
        $serialPort.Dispose()
    }
}

Write-Host ("Waiting up to {0} seconds for {1}." -f $BootloaderTimeoutSeconds, $UploadFqbn)
$uploadPort = $null
$deadline = [DateTime]::UtcNow.AddSeconds($BootloaderTimeoutSeconds)
while ([DateTime]::UtcNow -lt $deadline) {
    try {
        $uploadPort = Get-BoardPortByFqbn $UploadFqbn
    } catch {
        $uploadPort = $null
    }
    if ($uploadPort) {
        break
    }
    Start-Sleep -Milliseconds 200
}

if (-not $uploadPort) {
    Write-Warning ("No {0} bootloader port found before timeout." -f $UploadFqbn)
    exit 4
}

Write-Host ("Uploading through bootloader port: " + $uploadPort)
$uploadArguments = "upload --verbose -p `"$uploadPort`" --fqbn `"$UploadFqbn`" --input-file `"$($hexFile.FullName)`" --upload-property `"upload.use_1200bps_touch=false`" --upload-property `"upload.wait_for_upload_port=false`""
$uploadProcess = Start-Process `
    -FilePath "arduino-cli" `
    -ArgumentList $uploadArguments `
    -WorkingDirectory (Get-Location).Path `
    -NoNewWindow `
    -PassThru

if (-not $uploadProcess.WaitForExit($UploadTimeoutSeconds * 1000)) {
    Write-Warning (
        "Upload exceeded the {0}-second timeout. Stopping Arduino CLI and its child processes." `
            -f $UploadTimeoutSeconds
    )
    & taskkill.exe /PID $uploadProcess.Id /T /F | Out-Null
    $uploadProcess.WaitForExit(5000) | Out-Null
    exit 124
}

$uploadProcess.Refresh()
exit $uploadProcess.ExitCode
