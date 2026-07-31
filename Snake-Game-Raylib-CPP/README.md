# 🐍 Retro Snake Game

A feature-rich recreation of the classic Snake game developed in **C++** using the **Raylib graphics library**. The project goes beyond traditional gameplay by integrating object-oriented programming principles, persistent player record management, game customization, and a hybrid console/graphical user interface.

Designed as a software engineering project, this application demonstrates practical implementation of data structures, file handling, game development, and modular programming while maintaining a clean and extensible architecture.

---

# 📽️ Project Demonstration

**Video Demo:**

> https://youtu.be/63OlJf3qhcQ

---

# 📸 Screenshots

### Main Menu

![Main menu](ScreenShot/Mainmenu.png)

### Gameplay

![Game Play](ScreenShot/GamePlay.png)

### Game Over Screen

![Game Over](ScreenShot/GameOver.png)

### Player Records

![Game Play](ScreenShot/Record.png)

### Customization Menu

![Choice](ScreenShot/CustomizeChoice.png)
![Choice](ScreenShot/CustomizeSnake.png)
![Choice](ScreenShot/CustomizeFood.png)

---

# 🚀 Technologies Used

- C++
- Raylib Graphics Library
- Raymath
- Object-Oriented Programming (OOP)
- File Handling
- Arrays
- Real-Time Rendering
- Collision Detection
- Visual Studio / Code::Blocks (depending on your IDE)

---

# ✨ Key Features

### 🎮 Hybrid User Interface

The application combines a **console-based management system** with a **graphical gameplay interface**.

The console interface handles:

- Player registration
- Game customization
- Record management
- Navigation menus

The graphical interface (Raylib) provides:

- Real-time gameplay
- Animated snake movement
- Food rendering
- Background graphics
- Game Over screen
- Score display

This separation keeps gameplay independent from administrative functions and results in a clean, maintainable architecture.

---

### 🐍 Classic Snake Gameplay

- Smooth movement
- Real-time controls
- Dynamic snake growth
- Random food spawning
- Boundary collision detection
- Self-collision detection
- Automatic Game Over handling

---

### 🎨 Game Customization

Players can personalize the experience by changing:

- Snake color
- Food type (Apple, Orange, Watermelon)

---

### 👤 Player Management

Before starting the game, players register by entering:

- Name
- Username
- Age

The information is automatically saved alongside the final score.

---

### 💾 Persistent High Score System

Player records are stored permanently using text-file storage.

The application supports:

- Display all records
- Search by player name
- Search by username
- Display highest score
- Update player information
- Delete individual records
- Delete all records

---

### 🧠 Object-Oriented Design

The project follows a modular object-oriented architecture using dedicated classes such as:

- Snake
- Food
- Player
- Game

Each class is responsible for a single part of the application, making the code easier to maintain, debug, and extend.

---

# 🏗️ Project Architecture

```
                    +----------------------+
                    |   Console Interface  |
                    +----------------------+
                              │
          ┌───────────────────┼───────────────────┐
          │                   │                   │
          ▼                   ▼                   ▼
  Player Registration   Record Management   Game Customization
          │
          ▼
     Launch Game
          │
          ▼
+---------------------------------------------+
|           Raylib Game Engine                |
+---------------------------------------------+
|                                             |
|  Snake Movement                             |
|  Food Generation                            |
|  Collision Detection                        |
|  Rendering                                  |
|  Score Tracking                             |
|  Game Over Logic                            |
|                                             |
+---------------------------------------------+
          │
          ▼
     Save Final Score
```

---

# 📂 Project Structure

```
Retro-Snake/
│
├── Graphics/
│   ├── apple2.png
│   ├── Orange.png
│   ├── watermelon.png
│   └── ground.png
│
├── records.txt
├── main.cpp
└── README.md
```

---

# ▶️ Installation

## Prerequisites

- C++ Compiler
- Raylib Library
- Raymath
- Windows

## Steps

1. Clone the repository

```
git clone https://github.com/Laiba-Ahmad1/Snake-Game-Raylib-CPP.git
```

2. Open the project.

3. Ensure Raylib is correctly installed.

4. Build and run the project.

---

# 🎮 How to Play

1. Launch the application.
2. Enter player information.
3. Start the game.
4. Use the arrow keys to move.
5. Eat food to increase your score.
6. Avoid colliding with walls or yourself.
7. Your score will automatically be saved after the game ends.

---

# 📚 Programming Concepts Demonstrated

- Object-Oriented Programming
- Classes and Objects
- Encapsulation
- Arrays
- File Handling
- Random Number Generation
- Collision Detection
- Real-Time Event Handling
- Game Loop
- Modular Programming
- User Interface Design
- Persistent Data Storage

---

# 🔮 Future Improvements

Potential enhancements include:

- Difficulty selection
- Sound effects and background music
- Animated menus
- Power-ups
- Multiple game modes
- Leaderboard sorting
- Settings menu
- Cross-platform support
- Save game functionality

---

# 👨‍💻 Author

**Laiba Ahmad**
**Alina Ahmad**
C++ Developer | Game Programming Enthusiast

---

# ⭐ Acknowledgements

This project was developed as part of academic learning to strengthen practical knowledge of:

- Software Engineering
- Game Development
- Data Structures
- Object-Oriented Programming
- Graphics Programming with Raylib

It represents the application of theoretical programming concepts to a complete, interactive software project.

---

## 📄 License

This project is intended for educational and portfolio purposes.
