# C++ Learning Guide: Water Sort Game (UI)

A one-month roadmap for learning the C++ you need to build a Water Sort game with a graphical UI. Topics are ordered so each one builds on the last. Every topic has a **"Used in my game"** note so you always know why you're learning it.

---

## 1. Tools and Libraries

| Purpose | Tool | Notes |
|---|---|---|
| Compiler | g++ (MinGW/GCC), Clang, or MSVC | Use C++17 (`-std=c++17`) |
| IDE / Editor | Visual Studio, VS Code, or Code::Blocks | Pick one and stick with it |
| UI / Graphics | **raylib** (recommended) or SFML | Confirm with your instructor that external libraries are allowed |
| Debugger | Built into your IDE (or gdb) | Learn breakpoints early |
| Version control | Git (optional but recommended) | Commit after each working feature |

**Standard library headers you will use**

| Header | What it gives you |
|---|---|
| `<iostream>` | `cin`, `cout` (for testing logic) |
| `<string>` | `std::string` |
| `<vector>` | `std::vector` (dynamic arrays) |
| `<array>` | `std::array` (fixed-size arrays) |
| `<algorithm>` | `std::shuffle`, `std::find`, `std::count`, `std::all_of` |
| `<random>` | Random number generation for level setup |
| `<fstream>` | Saving/loading progress and high scores |
| `<stack>` | Optional: for undo history |

---

## 2. Coding Conventions

Follow these from day one. Consistent style makes bugs easier to spot and earns easy marks.

### Naming

| Item | Style | Example |
|---|---|---|
| Variables | `camelCase` | `moveCount`, `selectedTube` |
| Functions | `camelCase` | `canPourInto()`, `drawTube()` |
| Classes / Structs | `PascalCase` | `Tube`, `GameState` |
| Constants | `UPPER_SNAKE_CASE` | `MAX_CAPACITY`, `WINDOW_WIDTH` |
| Enums | `PascalCase` type, `PascalCase` values | `enum class Color { Red, Blue }` |
| Private members | trailing underscore (optional) | `colors_` |
| Files | `snake_case` or `PascalCase`, be consistent | `tube.h`, `tube.cpp` |

### Formatting

- Indent with 4 spaces (or tabs, but never mix).
- One statement per line.
- Always use braces `{}` for `if`/`for`/`while`, even for one-liners.
- Keep functions short: if it doesn't fit on one screen, split it.
- Limit lines to roughly 80 to 100 characters.

### Good habits

- **Initialize every variable** when you declare it.
- Use `const` whenever a value should not change.
- Avoid "magic numbers": name them (`const int TUBE_CAPACITY = 4;`).
- Avoid `using namespace std;` in header files. It is acceptable in small `.cpp` files while learning, but prefer `std::` once you're comfortable.
- Write a short comment for *why* something is done, not *what* the line does.
- Compile with warnings on (`-Wall -Wextra`) and fix every warning.
- Commit or back up working code before trying something new.

---

## 3. Topic 1: Data Types (Start Here)

### 3.1 Fundamental types

| Type | Holds | Typical size | Example |
|---|---|---|---|
| `int` | Whole numbers | 4 bytes | `int moves = 0;` |
| `short`, `long`, `long long` | Smaller/larger whole numbers | 2 / 4 or 8 / 8 bytes | `long long score = 0;` |
| `unsigned int` | Non-negative whole numbers | 4 bytes | `unsigned int level = 1;` |
| `float` | Decimal numbers (~7 digits) | 4 bytes | `float speed = 2.5f;` |
| `double` | Decimal numbers (~15 digits) | 8 bytes | `double time = 12.75;` |
| `char` | A single character | 1 byte | `char symbol = 'R';` |
| `bool` | `true` or `false` | 1 byte | `bool isSolved = false;` |

Notes:

- Sizes can vary by platform. Check with `sizeof(int)`.
- Use `float` for UI positions in raylib (it expects floats).
- `int` is your default for counting things (moves, tube index, levels).

**Used in my game:** `int` for tube indices and move count, `bool` for `isSolved` and `isSelected`, `float` for screen positions and animation, `char` if you represent colors as letters in early testing.

### 3.2 Strings

```cpp
#include <string>

std::string playerName = "Alex";
std::string title = "Water Sort";
int length = title.length();        // 10
std::string full = title + "!";     // concatenation
```

**Used in my game:** button labels, level text, player name, file I/O.

### 3.3 Constants

```cpp
const int TUBE_CAPACITY = 4;        // fixed at runtime
constexpr int WINDOW_WIDTH = 800;   // fixed at compile time (preferred for true constants)
```

**Used in my game:** window size, tube capacity, number of colors.

### 3.4 `auto` (type deduction)

```cpp
auto count = 10;        // int
auto ratio = 0.5;       // double
```

Use it for long type names (like iterators), but write the type out when clarity matters.

### 3.5 Type casting (conversion)

```cpp
int a = 7, b = 2;
double result = static_cast<double>(a) / b;   // 3.5, not 3
```

- Integer division truncates: `7 / 2` is `3`.
- Prefer `static_cast<>` over C-style casts like `(double)a`.

**Used in my game:** converting `int` positions to `float` for drawing.

### 3.6 Enumerations

```cpp
enum class Color { Empty, Red, Blue, Green, Yellow, Purple, Orange };

Color c = Color::Red;
```

`enum class` is preferred over plain `enum` because names don't leak into the global scope and it is type-safe.

**Used in my game:** representing liquid colors. Far more readable than `1`, `2`, `3`.

### 3.7 Arrays and `std::vector`

```cpp
int fixed[4] = {1, 2, 3, 4};          // C-style array (fixed size, avoid when possible)

#include <vector>
std::vector<int> colors;               // dynamic size
colors.push_back(3);                   // add to the end (top of the tube)
colors.pop_back();                     // remove from the end
int topColor = colors.back();          // peek at the last element
bool empty = colors.empty();
size_t size = colors.size();
```

**Used in my game:** each `Tube` is a `vector<Color>` where the last element is the top. The whole game is a `vector<Tube>`.

### 3.8 Structs and classes (preview)

```cpp
struct Point {
    float x;
    float y;
};

Point p = {100.0f, 50.0f};
```

A `struct` bundles related data. Classes add behavior and access control (covered in Topic 7).

### 3.9 Pointers and references (preview)

```cpp
int x = 10;
int& ref = x;     // reference: another name for x
int* ptr = &x;    // pointer: holds the address of x
```

For now, focus on **references** in function parameters (`const Tube& other`). Pointers can wait until you need them.

### Practice exercises (Topic 1)

1. Declare one variable of each fundamental type and print it along with its `sizeof`.
2. Demonstrate integer division vs. `double` division using a cast.
3. Create an `enum class Color` and print a color's name using a `switch`.
4. Create a `vector<int>`, push 4 values, pop one, and print the rest.
5. Create a `struct Point` and print its fields.

---

## 4. Full Learning Roadmap

| Order | Topic | Key ideas | Used in my game |
|---|---|---|---|
| 1 | **Data types** | Section 3 above | Representing colors, counts, positions |
| 2 | Variables, operators, input/output | `cin`, `cout`, arithmetic, comparison, logical operators | Testing logic in the console |
| 3 | Control flow | `if/else`, `switch`, `for`, `while`, `break`, `continue` | Game loop, checking tubes |
| 4 | Functions | Parameters, return values, pass by value/reference/const reference, overloading | `canPour()`, `drawTube()` |
| 5 | Arrays and vectors in depth | Iteration, range-based `for`, 2D vectors | Storing tubes and colors |
| 6 | Strings and basic algorithms | `std::string`, `<algorithm>` | Labels, shuffling |
| 7 | **Classes and OOP basics** | Constructors, access specifiers, member functions, encapsulation | `Tube`, `Game` classes |
| 8 | Header/source file separation | `.h` / `.cpp`, include guards (`#pragma once`) | Organizing the project |
| 9 | File I/O | `ifstream`, `ofstream` | Save progress, high scores |
| 10 | Randomness | `<random>`, `std::shuffle` | Generating levels |
| 11 | Debugging and testing | Breakpoints, watch variables, test small pieces | Fixing logic bugs |
| 12 | Library usage (raylib) | Window, drawing, mouse input, game loop | The UI |

### Suggested schedule

| Week | Focus |
|---|---|
| **1** | Topics 1 to 5. Install the compiler/IDE **and raylib**, and get an empty window open by day 3 to 4. |
| **2** | Topics 6 to 8. Build and test the `Tube` class and pour rules in the console. |
| **3** | Topic 12. Draw tubes, handle click-to-select and pour, win detection, restart button. |
| **4** | Topics 9 to 11. Level generation, undo, move counter, polish, bug fixing, documentation. |

---

## 5. Suggested Project Structure

```
WaterSort/
├── src/
│   ├── main.cpp        // window + game loop
│   ├── tube.h
│   ├── tube.cpp        // Tube class: stack of colors, pour rules
│   ├── game.h
│   ├── game.cpp        // Game class: list of tubes, selection, win check
│   └── renderer.h/.cpp // drawing code only (optional)
├── assets/             // fonts, sounds (optional)
├── saves/              // saved progress
└── README.md
```

**Rule of thumb:** keep *game logic* (`Tube`, `Game`) completely separate from *drawing code*. You should be able to test the logic without opening a window.

---

## 6. Game Rules Checklist (Reference)

- [ ] A tube holds up to a fixed capacity of colors (usually 4).
- [ ] You can pour from tube A into tube B only if A is not empty, B is not full, and B is empty or B's top color matches A's top color.
- [ ] A pour moves all consecutive matching top colors from A that fit into B.
- [ ] The level is won when every tube is empty or full of a single color.
- [ ] Levels must be solvable (generate by starting solved, then making random reverse moves).

---

## 7. Feature Priority List

**Must have**

- [ ] Draw tubes and colors
- [ ] Click to select a source tube and a destination tube
- [ ] Legal-move check and pour
- [ ] Win detection and a "You win" screen
- [ ] Restart button

**Should have**

- [ ] Move counter
- [ ] Undo
- [ ] Random solvable level generation
- [ ] Multiple levels or difficulty settings

**Nice to have**

- [ ] Pour animation
- [ ] Sound effects
- [ ] Save/load progress and high scores
- [ ] Hint button

---

## 8. Study Tips

- Type out examples yourself rather than copy-pasting.
- After each topic, do the practice exercises before moving on.
- Keep a "bug diary": write down each bug and how you fixed it. It's great material for documentation.
- When stuck for more than 30 minutes, simplify the problem, print values, or use the debugger.
- Re-read your project requirements weekly to make sure you're covering the rubric.

---

## 9. Recommended Resources

- **learncpp.com**: free, thorough, beginner-friendly tutorials (follow its chapter order)
- **cppreference.com**: the reference for every standard library function
- **raylib.com/examples** and the raylib cheatsheet: short example programs for drawing and input
- **The Cherno (YouTube)**: C++ series for visual explanations
