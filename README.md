<div align="center">

# 🐍 Arduino Snake

**The classic Snake game on an 8x8 LED matrix — driven directly from the Arduino pins, without a driver chip.**

![Arduino](https://img.shields.io/badge/Arduino-Uno_R3-00878F?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-Arduino_framework-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Libraries](https://img.shields.io/badge/external_libraries-none-success?style=for-the-badge)

<!-- Demo video (snake-demo.mp4) goes here -->

[![Watch the demo on YouTube](https://img.youtube.com/vi/4C6iMZ5zJV4/maxresdefault.jpg)](https://youtu.be/4C6iMZ5zJV4)

▶️ **[Watch the full demo on YouTube](https://youtu.be/4C6iMZ5zJV4)**

</div>

---

## ✨ Highlights

- **No driver chip** — all 16 matrix lines are controlled directly by the Arduino
- **Software multiplexing** — one LED is lit at a time, hundreds of times per second, so the eye sees the full picture
- **Safe current per pin** — lighting a single LED at a time keeps every pin at ≈ 13.6 mA
- **State machine** game logic — `WAITING` → `PLAYING` → `GAME_OVER`
- **Non-blocking loop** — timing with `millis()`, no `delay()` while playing
- Blinking food, a snake that grows and speeds up, blinking game-over screen

## 🎮 How to Play

|               |                                                          |
| ------------- | -------------------------------------------------------- |
| **Start**     | Move the joystick                                        |
| **Steer**     | Push the joystick up, down, left or right                |
| **Eat**       | Reach the blinking dot — the snake grows and gets faster |
| **Game over** | Hitting a wall or the snake's own body makes it blink    |
| **Restart**   | Move the joystick again after the blinking starts        |

## 🧰 Hardware

| Component                                                                  | Qty |
| -------------------------------------------------------------------------- | :-: |
| Arduino Uno R3 (or compatible)                                             |  1  |
| 8x8 red LED matrix, common cathode, 16 pins (1088AS type, no driver board) |  1  |
| Analog joystick module                                                     |  1  |
| 220 Ω resistor                                                             |  8  |
| Breadboard                                                                 |  1  |
| Male-to-male and male-to-female jumper wires                               | ~30 |

## 🔧 How It Works

### The matrix

The matrix has 64 LEDs but only 16 pins: each LED sits where one of the **8 row lines** (anodes) meets one of the **8 column lines** (cathodes).

| Row  | Column |  LED  |
| :--: | :----: | :---: |
| HIGH |  LOW   | 💡 on |
| HIGH |  HIGH  |  off  |
| LOW  |  any   |  off  |

### Multiplexing

The picture is kept in a frame buffer, `bool frame[8][8]`. On every pass of `loop()`, each marked LED is switched on for 300 µs and then off again, one after another. Only one LED is ever on, but the image is redrawn so often that the eye sees all of them at once.

### Why one LED at a time?

```
I = (5 V − 2 V) / 220 Ω ≈ 13.6 mA per LED
```

Lighting a full row at once would put up to 8 × 13.6 mA ≈ **109 mA** through a single pin, far above the ATmega328P's 40 mA absolute maximum. One LED at a time keeps every pin at ≈ 13.6 mA.

### Game states

```mermaid
stateDiagram-v2
    [*] --> WAITING
    WAITING --> PLAYING: joystick moved
    PLAYING --> GAME_OVER: wall or body hit
    GAME_OVER --> WAITING: joystick moved (after 1 s)
```

## 🔌 Wiring

### Matrix pinout

The matrix has no pin markings, so the pinout was identified by testing each pin pair. Pins are numbered **1–8 from left to right, with the LEDs facing you**.

| Pin        |  1  |  2  |  3  |  4  |  5  |  6  |  7  |  8  |
| ---------- | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: |
| **Top**    | R4  | R2  | C7  | C6  | R1  | C4  | R3  | R6  |
| **Bottom** | C1  | C2  | R7  | C8  | R5  | C3  | C5  | R8  |

`R` = row (anode) · `C` = column (cathode)

### Connections

<table>
<tr>
<th>Rows — direct</th>
<th>Columns — through 220 Ω</th>
<th>Joystick</th>
</tr>
<tr>
<td valign="top">

| Row | Arduino |
| :-: | :-----: |
| R1  |   D2    |
| R2  |   D3    |
| R3  |   D4    |
| R4  |   D5    |
| R5  |   D6    |
| R6  |   D7    |
| R7  |   D8    |
| R8  |   D9    |

</td>
<td valign="top">

| Column | Arduino |
| :----: | :-----: |
|   C1   |   D10   |
|   C2   |   D11   |
|   C3   |   D12   |
|   C4   |   D13   |
|   C5   |   A2    |
|   C6   |   A3    |
|   C7   |   A4    |
|   C8   |   A5    |

</td>
<td valign="top">

| Joystick | Arduino |
| :------: | :-----: |
|   GND    |   GND   |
|   +5V    |   5V    |
|   VRx    |   A0    |
|   VRy    |   A1    |
|    SW    |    —    |

</td>
</tr>
</table>

> **Pin budget:** the matrix needs 16 pins and the joystick axes 2, which uses every free pin on the Uno (D0 and D1 are reserved for USB serial). The joystick button is left unconnected; the game restarts on a joystick movement instead.

## Getting Started

1. Wire the circuit as shown above.
2. Open `snake_game/snake_game.ino` in the [Arduino IDE](https://www.arduino.cc/en/software).
3. Select **Tools → Board → Arduino Uno** and the board's port under **Tools → Port**.
4. Click **Upload**.

> If the snake moves the wrong way, swap `UP`/`DOWN` or `LEFT`/`RIGHT` in `readJoystick()` — the direction mapping depends on how the joystick is held relative to the matrix.

## 📁 Project Structure

```
.
├── snake_game/
│   └── snake_game.ino   # Game source code
└── README.md
```
