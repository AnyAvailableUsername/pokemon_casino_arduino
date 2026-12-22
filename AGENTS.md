# Repository guidance

## Firmware

- This is one Arduino CLI sketch rooted at `pokemon_casino.ino`; firmware modules are under `src/IO`, `src/Logic`, and `src/Constants`.
- The connected board is a 5 V / 16 MHz Pro Micro. Build with `SparkFun:avr:promicro:cpu=16MHzatmega32U4`; the README and VS Code FQBN picker still list older Arduino Micro/Leonardo choices.
- Setup requires the `arduino:avr` core, SparkFun AVR boards, and U8g2. Install with `arduino-cli core install arduino:avr`, `arduino-cli core install SparkFun:avr@1.1.13 --additional-urls https://raw.githubusercontent.com/sparkfun/Arduino_Boards/main/IDE_Board_Manager/package_sparkfun_index.json`, and `arduino-cli lib install U8g2`.

## Upload

- Use `scripts/arduino-auto-upload.ps1` for the standard compile-and-upload flow:
  `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/arduino-auto-upload.ps1 -WorkspaceFolder .`
- The running sketch enumerates as a Pro Micro; its Caterina bootloader enumerates as an Arduino Leonardo, often on a different COM port. The script sends `BOOTLOADER` over USB serial, then uploads to the detected Leonardo bootloader with AVR109.
- Use `-Bootstrap` only to install the serial bootloader command for the first time (or to recover it). The script then waits for the bootloader; double-pulse RST to GND when prompted. Normal uploads should not need this.
- Close any serial monitor before upload; the script must open the application COM port to send `BOOTLOADER`. VS Code's `Arduino: Auto Compile + Upload` flashes hardware; `Arduino: Compile + Upload + Monitor` also opens the monitor.
- Upload wait limits are configurable with `-BootloaderTimeoutSeconds` (default 15) and `-UploadTimeoutSeconds` (default 30).
- Serial output uses 9600 baud: `arduino-cli monitor -p <COM-port> -c baudrate=9600`.

## Verification

- There is no configured test or lint suite; compile with `arduino-cli compile --fqbn SparkFun:avr:promicro:cpu=16MHzatmega32U4 .`.
- The ATmega32U4 build currently leaves about 594 bytes of SRAM; be cautious about adding global buffers.
