# Repository guidance

## Firmware
- This is one Arduino CLI sketch rooted at `pokemon_casino.ino`; modules are under `src/IO`, `src/Logic`, and `src/Constants`. `WheelBox` owns the three reels; `Display` renders the reels and paylines.
- The connected board is a 5 V / 16 MHz SparkFun Pro Micro. Build with `SparkFun:avr:promicro:cpu=16MHzatmega32u4`.
- `README.md` and the VS Code board picker still list older Arduino Micro/Leonardo build targets; do not use those for the connected board.
- Install the `arduino:avr` core, SparkFun AVR boards, and U8g2:
  `arduino-cli core install arduino:avr`
  `arduino-cli core install SparkFun:avr@1.1.13 --additional-urls https://raw.githubusercontent.com/sparkfun/Arduino_Boards/main/IDE_Board_Manager/package_sparkfun_index.json`
  `arduino-cli lib install U8g2`
- `Bootloader::begin()` opens serial at 9600 baud and listens for `BOOTLOADER\n` during a 10-second startup window; `Bootloader::update()` continues polling in the main loop.

## Build and upload
- There is no configured test or lint suite. Compile with `arduino-cli compile --fqbn SparkFun:avr:promicro:cpu=16MHzatmega32u4 .`.
- Use `scripts/arduino-auto-upload.ps1` for hardware uploads:
  `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/arduino-auto-upload.ps1 -WorkspaceFolder .`
- The running sketch enumerates as a Pro Micro; its Caterina bootloader enumerates as an Arduino Leonardo, often on a different COM port. The script sends `BOOTLOADER` over the application port, then uploads to the Leonardo port via AVR109. Close serial monitors before uploading.
- Use `-Bootstrap` only to install or recover the serial bootloader command; double-pulse RST to GND when prompted. Normal uploads should not need it. Bootloader and upload wait limits can be set with `-BootloaderTimeoutSeconds` and `-UploadTimeoutSeconds`.
- Serial monitor: `arduino-cli monitor -p <COM-port> -c baudrate=9600`.

## Memory
- The latest ATmega32U4 compile used 2,025 of 2,560 bytes of SRAM (535 bytes free) and warned about low memory. Recheck build output after changes; keep added global buffers small.
