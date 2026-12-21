# Repository guidance

- Firmware is a single Arduino CLI sketch rooted at `pokemon_casino.ino`; firmware modules live under `src/` (`IO`, `Logic`, and `Constants`).
- Build from the repository root with `arduino-cli compile --fqbn arduino:avr:micro .` (requires the `arduino:avr` core and the U8g2 library used by `U8g2lib.h`).
- There is no configured test or lint suite; compiling the sketch is the relevant verification step.
- VS Code tasks are in `.vscode/tasks.json`. `Arduino: Compile + Upload + Monitor` and `Arduino: Auto Compile + Upload` both upload to physical hardware; the latter auto-detects a connected Arduino board.
