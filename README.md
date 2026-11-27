\# Arduino Snake — 8x8 LED Matrix



The classic Snake game running on an Arduino Uno, displayed on a bare 8x8 LED matrix and controlled with an analog joystick.



The matrix is driven \*\*directly from the Arduino pins, without a driver chip\*\* (no MAX7219). The image is drawn with software multiplexing, lighting one LED at a time fast enough for the eye to see the full picture.



<!-- Demo video / GIF goes here -->



\## Features



\- Snake moves on its own; the joystick changes its direction

\- Blinking food, placed at a random free position

\- The snake grows with every piece of food and speeds up as it gets longer

\- Game over on hitting a wall or the snake's own body, shown by a blinking snake

\- Restart by moving the joystick

\- Non-blocking game loop based on `millis()` — no `delay()` while playing

\- No external libraries



\## Hardware



| Component | Quantity |

|---|---|

| Arduino Uno R3 (or compatible) | 1 |

| 8x8 red LED matrix, common cathode, 16 pins (1088AS type, no driver board) | 1 |

| Analog joystick module (VRx, VRy, SW) | 1 |

| 220 Ω resistor | 8 |

| Breadboard | 1 |

| Male-to-male and male-to-female jumper wires | \~30 |

| USB cable | 1 |



\## Wiring



\### Matrix rows (no resistor)



| Row | Matrix pin | Arduino pin |

|---|---|---|

| R1 | top 5 | D2 |

| R2 | top 2 | D3 |

| R3 | top 7 | D4 |

| R4 | top 1 | D5 |

| R5 | bottom 5 | D6 |

| R6 | top 8 | D7 |

| R7 | bottom 3 | D8 |

| R8 | bottom 8 | D9 |



\### Matrix columns (each through a 220 Ω resistor)



| Column | Matrix pin | Arduino pin |

|---|---|---|

| C1 | bottom 1 | D10 |

| C2 | bottom 2 | D11 |

| C3 | bottom 6 | D12 |

| C4 | top 6 | D13 |

| C5 | bottom 7 | A2 |

| C6 | top 4 | A3 |

| C7 | top 3 | A4 |

| C8 | bottom 4 | A5 |



Matrix pins are numbered \*\*1 to 8 from left to right, with the matrix facing up\*\* (LEDs toward you).



\### Joystick



| Joystick pin | Arduino pin |

|---|---|

| GND | GND |

| +5V | 5V |

| VRx | A0 |

| VRy | A1 |

| SW | not connected |



\## Getting Started



1\. Wire the circuit as described above.

2\. Open `snake/snake.ino` in the Arduino IDE.

3\. Select \*\*Tools → Board → Arduino Uno\*\* and the correct port under \*\*Tools → Port\*\*.

4\. Click \*\*Upload\*\*.



\## How to Play



1\. After power-up, a 3-dot snake waits on the screen.

2\. Move the joystick to start. The blinking dot is the food.

3\. Steer the snake to eat the food and grow.

4\. Hitting a wall or the snake's own body ends the game.

5\. After the snake stops blinking, move the joystick to start again.



\## Project Structure



```

.

├── snake/

│   └── snake.ino          # Game source code

├── docs/

│   └── DOCUMENTATION.md   # Detailed technical documentation

└── README.md

```



\## How It Works



\- \*\*Display:\*\* a frame buffer (`bool frame\[8]\[8]`) holds the picture. Every pass of `loop()` lights each marked LED for 300 µs, one at a time — software multiplexing.

\- \*\*Game logic:\*\* a state machine with three states — `WAITING`, `PLAYING`, `GAME\_OVER`.

\- \*\*Timing:\*\* the snake moves only when enough time has passed since its last move (`millis()`), so the display and joystick keep running between moves.



The full explanation — matrix pinout identification, current calculations, multiplexing and game algorithms — is in \[docs/DOCUMENTATION.md](docs/DOCUMENTATION.md).



\## Technologies



\- C++ (Arduino framework)

\- Arduino IDE

