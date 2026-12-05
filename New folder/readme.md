# Battleship: Naval Strike!

A graphical C++ strategy game built with **raylib** for the Programming Fundamentals (BSSE-1B) semester project. Two sides hide fleets on a 7×7 grid and take turns firing until one fleet is completely sunk.

**Authors:** Ali Hassan (`26L-3072`) & Abdullah Khan (`26L-3050`) | **Instructor:** Ma’am Anosha Khan

## Features

* **Player vs Player (Local):** Pass-and-play on one device with hand-off screens to keep fleets hidden.
* **Player vs Computer:** Three AI levels—**Easy** (random), **Medium** (hunt & target), and **Hard** (probability-based).
* **Interactive Setup:** Manual placement with green/red previews, rotation, **Random**, and **Reset** options.
* **High Scores:** Automatically saves the top 10 wins against the computer (fewest shots first) to `highscores.txt`.

## Requirements & Additional Resources

* **IDE / Compiler:** Microsoft Visual Studio (with **Desktop development with C++**).
* **Graphics Library:** [raylib](https://www.raylib.com/) (tested with version `6.2.0`).
* **External Assets:** None required. All graphics are drawn using raylib shapes and text.
* **Data Files:** `highscores.txt` is created automatically in the project folder after your first win against the computer.

## Setting Up raylib & Running the Game

### Microsoft Visual Studio (Recommended)

1. Open **Visual Studio** and create a new **Empty Project (C++)**.
2. Add `actual game.cpp` to the **Source Files** folder.
3. **Install raylib via NuGet:**
   * Open **Project > Manage NuGet Packages...**
   * Go to the **Browse** tab, search for `raylib`, select it, and click **Install**.
   * This automatically links the raylib headers and library files to your project.
4. Set the solution platform in the top toolbar to **x64**.
5. Press **Ctrl + F5** to build and run.

### Command Line (Optional — g++ / MinGW)

If `raylib` is already installed on your system:

* **Windows (MinGW):** `g++ "actual game.cpp" -o battleship.exe -lraylib -lopengl32 -lgdi32 -lwinmm`
* **Linux:** `g++ "actual game.cpp" -o battleship -lraylib -lGL -lm -lpthread -ldl -lrt -lX11`

## Controls

| Action | Control |
| :--- | :--- |
| Menu / Place ship / Fire shot | **Left Click** |
| Rotate ship | **Right Click** or **`R`** |
| Enter / Edit name | **Keyboard**, **`Backspace`**, **`Enter`** |

## Project Files

```text
├── actual game.cpp       # Main C++ source code (game logic + raylib GUI)
├── Game report_2.docx    # Project report
├── README.md             # Setup and usage instructions
└── highscores.txt        # Auto-generated after first win vs. Computer
```