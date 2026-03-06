# ♟️ Twixt — Terminal Connection Game in C

---

## 📋 Table of Contents

- [About the Game](#about-the-game)
- [Board Layout](#board-layout)
- [Gameplay Rules](#gameplay-rules)
- [Win Conditions](#win-conditions)
- [How to Play](#how-to-play)
- [Board Display](#board-display)
- [Project Structure](#project-structure)
- [Build & Run](#build--run)

---

## 🎯 About the Game

Twixt is a two-player strategic connection game played on a 25×25 grid (24×24 playable area with borders).

- 🔴 **Red** tries to connect the **top border → bottom border**
- 🔵 **Blue** tries to connect the **left border → right border**

Players alternate placing pegs. The program automatically creates **knight-move links** between pegs of the same player, provided the link does not cross any existing link. The first player to form a complete connected path between their two opposite borders wins.

---

## 🗺️ Board Layout

The board is a 25x25 grid. The outer edges are the goal lines for each player, and the inner 23x23 grid is the main playing area.

| Zone | Rows | Columns | Description |
|------|------|---------|-------------|
| Top border | 1 | 2-24 | Red's starting/ending row |
| Bottom border | 24 | 2-24 | Red's starting/ending row |
| Left border | 2-24 | 1 | Blue's starting/ending column |
| Right border | 2-24 | 24 | Blue's starting/ending column |
| Playable area | 2-23 | 2-23 | Both players |

---

## 📜 Gameplay Rules

### Peg Placement

- **Red** places pegs to connect the top and bottom borders. Red cannot play on the left or right borders.
- **Blue** places pegs to connect the left and right borders. Blue cannot play on the top or bottom borders.

### Automatic Link Creation

After every valid peg placement, the program scans for knight-move neighbors and automatically creates a link if **all** of the following conditions are met:

1. Both pegs belong to the **same player**
2. The pegs are exactly a **knight's move** apart — `(±1, ±2)` or `(±2, ±1)`
3. The link does **not cross** any existing link of any player.

---

## 🏆 Win Conditions

| Player | Win Condition |
|--------|---------------|
| 🔴 Red | A connected path of Red's pegs and links exists from the top border to the bottom border. |
| 🔵 Blue | A connected path of Blue's pegs and links exists from the left border to the right border. |

Win detection runs automatically after every move using a pathfinding algorithm on the link graph.

---

## 💻 How to Play

The game is controlled by entering coordinates.

| Input | Description |
|---------|-------------|
| `r c` | Place a peg at row `r`, column `c`. For example, `5 10`. |
| `-1 -1` | Quit the game. |

Invalid moves will result in an error message, and the player will be prompted to enter a valid move.

---

## 🎨 Board Display

The board uses **ANSI color codes** for clear visual distinction:

| Symbol | Color | Meaning |
|--------|-------|---------|
| `*`      | Default | An empty, playable position |
| `R`      | Default | A Red peg (not part of a link) |
| `B`      | Default | A Blue peg (not part of a link) |
| `R`      | 🔴 Red  | A Red peg that is part of a link |
| `B`      | 🔵 Blue   | A Blue peg that is part of a link |
| `---`    | Red     | Red's goal edges |
| `|`      | Blue    | Blue's goal edges |


---

## 🗂️ Project Structure

```
twixt/
│
├── main.c          → Main game loop & input handling
├── board.c / board.h → Board creation, display logic, and move validation
├── links.c / links.h → Link creation, storage, and crossing detection
├── game.c / game.h   → Win condition checking (pathfinding)
└── makefile        → Build script for the project
```

---

## 🚀 Build & Run

To get a local copy up and running, follow these simple steps.

### Clone the repo

```bash
git clone https://github.com/avinashmuthoju-dev/Twixt_Game.git
cd TWIXT_GAME
```

### Compile

If you have `make` installed, you can compile the project using the provided `makefile`.

```bash
make
```

Alternatively, you can compile the project using `gcc`:

```bash
gcc -o game main.c board.c links.c game.c
```

### Run

```bash
./game
```


