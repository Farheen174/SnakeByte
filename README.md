# SnakeByte

A console-based Snake Game written in C++ with an Auto Play mode powered by Breadth First Search (BFS).
DSA Lab Project, BS(AI), SZABIST Islamabad. Instructor: Mr. Muhammad Waleed.

## Group Members
| Name | Registration No.|
| Dua Fatima | 25108296 | 
| Farheen Mirza | 25108302 | 
| Shumaila Yaseen | 25108335 |

## Features
- Manual play using the keyboard
- Auto Play: BFS finds the shortest path to the food and shows it with dots
- Food, score and snake growth
- Wall and self-collision detection
- Pause, quit and restart
- Top 5 high scores saved in a file

## Data Structures and Algorithms
| Name | Used for:

| Linked list for Snake body |
| Queue for Key presses and BFS |
| 2D array for Game board |
| Array for High scores |
| BFS for Auto Play path finding |
| Bubble sort for Sorting high scores |
| Linear search for Self-collision check |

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
