# SnakeByte

A console-based Snake Game written in C++ with an Auto Play mode powered by Breadth First Search (BFS).
DSA Lab Project, BS(AI), SZABIST Islamabad. Instructor: Mr. Muhammad Waleed.

## Group Members
| Name | Registration No. | Contribution |
| Dua Fatima | 25108296 | `Snake.h`: queue, board, linked list snake |
| Farheen Mirza | 25108302 | `Features.h`: food, high scores, BFS auto play |
| Shumaila Yaseen | 25108335 | `main.cpp`: menu and game loop, `README.md` |

## Features
- Manual play using the keyboard
- Auto Play: BFS finds the shortest path to the food and shows it with dots
- Food, score and snake growth
- Wall and self-collision detection
- Pause, quit and restart
- Top 5 high scores saved in a file

## Data Structures and Algorithms
| Name | Used for |

| Linked list | Snake body |
| Queue | Key presses and BFS |
| 2D array | Game board |
| Array | High scores |
| BFS | Auto Play path finding |
| Bubble sort | Sorting high scores |
| Linear search | Self-collision check |

OOP concepts used: classes, encapsulation, inheritance, polymorphism and abstraction.

## How to Play
1. Choose `1` to play yourself or `2` for Auto Play.
2. Move the snake head `@` to the food `*`. Each food gives 10 points.
3. Do not hit the walls or the snake's own body.

| Key | Action |
|---|---|
| W | Up |
| A | Left |
| S | Down |
| D | Right |
| P | Pause |
| Q | Quit |
| R / M | Restart / Menu (after game over) |

## Limitations

- Runs on Windows only (`conio.h`, `windows.h`).
- One level and fixed speed.
- Auto Play scores are not saved.
- Auto Play can trap itself when the snake becomes long.
