# Minesweeper – Qt / C++

A feature-rich desktop implementation of the classic **Minesweeper game**, developed using **C++17** and **Qt 6**. The project extends traditional Minesweeper gameplay with additional mechanics, a custom scoring system, and a modular object-oriented architecture.

## Features

- **Multiple Difficulty Levels:** Three difficulty settings:
  - Easy: 9×9 board with 10 mines.
  - Medium: 16×16 board with 40 mines.
  - Hard: 30×16 board with 99 mines.
- **Safe First Click:** Ensures that the first revealed cell never contains a mine.
- **Random Mine Placement:** Generates mine positions dynamically across the board.
- **Cell Revealing:** Reveals cells and displays the number of neighboring mines.
- **Flag System:** Allows players to mark cells suspected of containing mines.
- **Timer and Move Counter:** Tracks elapsed time and the number of moves made during a game.
- **Hint System:** Provides hints to help players identify mine locations.
- **X-Ray Feature:** Reveals additional information about a selected cell.
- **Leaderboard System:** Stores and ranks the top 5 game records separately for each difficulty level.
- **Automatic Result Saving:** Saves completed game results automatically and prevents duplicate records.
- **Facade Design Pattern:** Uses the `GameSession` class to provide a unified interface for game operations and score management.
- **Object-Oriented Architecture:** Separates game logic, board management, cell states, session management, score handling, and GUI functionality into independent classes.

## Project Structure

```text
Minesweeper/
│
├── CMakeLists.txt
├── main.cpp
│
├── mainwindow.h
├── mainwindow.cpp
├── mainwindow.ui
│
├── GameSession.hpp
├── GameSession.cpp
│
├── Game.hpp
├── Game.cpp
│
├── Board.hpp
├── Board.cpp
│
├── Cell.hpp
├── Cell.cpp
│
├── scoreManager.hpp
└── scoreManager.cpp
```

### Main Components

| Component | Responsibility |
|---|---|
| `MainWindow` | Handles the Qt graphical user interface and user interactions. |
| `GameSession` | Coordinates game operations and score management. |
| `Game` | Controls the game state, rules, timer, moves, and hints. |
| `Board` | Manages the board, mine placement, and neighboring mine calculations. |
| `Cell` | Represents an individual cell and its properties. |
| `ScoreManager` | Stores, sorts, and manages leaderboard records. |

## Design Pattern

### Facade Pattern

The project implements the **Facade Design Pattern** through the `GameSession` class.

`GameSession` provides a simplified interface between the graphical user interface (`MainWindow`) and the underlying game logic and score management components.

Its main responsibilities include:

- Managing `Game` and `ScoreManager` instances.
- Providing methods for game operations, including starting a new game, making moves, flagging cells, and using hints.
- Managing leaderboard records.
- Automatically saving completed game results.
- Preventing duplicate result entries.

This design reduces direct dependencies between the GUI and internal game components, making the application more modular and easier to maintain.

## Technologies Used

- **Programming Language:** C++17
- **Framework:** Qt 6
- **Build System:** CMake
- **Design Pattern:** Facade
- **Programming Concepts:**
  - Object-Oriented Programming (OOP)
  - Data Structures and Algorithms
  - STL Containers (`vector`, `map`)
  - Encapsulation and Separation of Responsibilities
  - GUI Development

## How to Build and Run

### Prerequisites

- A C++17-compatible compiler
- CMake 3.19 or newer
- Qt 6.5 or newer (Core and Widgets modules)
- Qt Creator (recommended)

### Using Qt Creator

1. Open `CMakeLists.txt` in Qt Creator.
2. Select a configured Kit with Qt 6.5 or newer.
3. Configure the project.
4. Build the project.
5. Run the application.

### Using the Terminal

Clone the repository:

```bash
git clone https://github.com/Lusine06/Minesweeper.git
cd Minesweeper
```

Configure the project:

```bash
cmake -B build
```

Build the application:

```bash
cmake --build build
```

After a successful build, run the generated `Minesweeper` executable. Its location depends on the compiler and build configuration.

## Project Goal

The main goal of this project was to develop practical C++ programming skills by building a complete desktop application.

The project focuses on applying object-oriented programming principles, implementing data structures and algorithms, designing modular software architecture, using design patterns, managing game logic, and integrating C++ with a graphical user interface using Qt.

---

**Developed with C++17 and Qt 6.**
