# setup arduino cli

- download arduino-cli and vscode
- add cli to path (restart vscode)
- init arduino-cli

```bash
arduino-cli config init
arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli lib install U8g2
```

- to compile sketch

```bash
arduino-cli compile --fqbn arduino:avr:micro .
```

- upload

```bash
arduino-cli board list
arduino-cli upload -p COM11 --fqbn arduino:avr:micro .
```

Replace `COM11` with the port shown for the connected board.

- serial monitor

```bash
arduino-cli monitor -p COM11 -c baudrate=9600
```

- added task to run all of this more easily (see ./.vscode/tasks.json)

