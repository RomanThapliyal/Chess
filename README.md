# Chess

# ♟️ Chess Engine

<p align="center">
  <b>A chess game and engine built from scratch using C++ and SFML 3.</b>
  <br/>
  Featuring custom move generation, legal move validation, positional evaluation, and an Alpha-Beta Pruned Minimax AI.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B17-blue?style=for-the-badge&logo=cplusplus"/>
  <img src="https://img.shields.io/badge/Graphics-SFML%203-green?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/AI-Minimax%20%2B%20Alpha--Beta-purple?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/Platform-Windows-lightgrey?style=for-the-badge&logo=windows"/>
</p>

---

## 🎮 Demo

<p align="center">
  <img src="Assets/chess-demo.gif" width="850" alt="Chess engine gameplay demonstration"/>
  <br/>
  <i>A chess game featuring custom move generation and an AI-powered opponent.</i>
</p>

---

## ♟️ Overview

This project is a chess game developed in C++ using SFML 3.

It features a custom-built chess engine responsible for board representation, move generation, legal move validation, and game-state detection.

The project also includes a chess AI powered by Minimax with Alpha-Beta Pruning, allowing players to compete against a computer opponent.

The AI evaluates positions using material values and positional bonuses through piece-square tables.

Rather than relying on an existing chess library, the core game logic, move generation, and AI search are implemented independently.

## ✨ Features

- **Custom Chess Engine** – Independently implemented board representation and chess logic.
- **Legal Move Generation** – Generates moves while ensuring the king cannot be left in check.
- **Chess AI** – Uses Minimax with Alpha-Beta Pruning.
- **Positional Evaluation** – Combines material values with piece-square table bonuses.
- **AI Thought Logging** – Records considered moves and their evaluation scores.
- **Special Moves** – Supports castling, en passant, and pawn promotion.
- **Check Detection** – Detects attacked squares and checks.
- **Game State Detection** – Handles checkmate and stalemate.
- **FEN Loading** – Initializes positions from Forsyth-Edwards Notation.
- **Undo System** – Maintains game history to restore previous positions.
- **Interactive UI** – Select pieces and visualize their legal moves.
- **Dynamic Layout** – Board and interface adapt to window resizing.
- **Performance Testing** – Includes a perft-style move-generation benchmark.

## 🕹️ Controls

| Input | Action |
|:---:|---|
| `ENTER` | Start a new game / Return to start screen |
| `Left Click` | Select a piece or make a move |
| `U` | Undo the previous turn |
| `1` | Promote pawn to Queen |
| `2` | Promote pawn to Rook |
| `3` | Promote pawn to Knight |
| `4` | Promote pawn to Bishop |
| `E` | Exit the game after checkmate or stalemate |
| `X` | Close the application from the end screen |

**Gameplay:** White is controlled by the player, while Black is controlled by the AI.

## 🧠 Chess Engine

The engine follows a modular architecture that separates board representation, move generation, game management, and AI.

<details>
<summary><b>♟️ Board Representation</b></summary>

The chessboard is represented using an 8×8 array of `Piece` objects.

Each piece stores:

- Piece type: Pawn, Knight, Bishop, Rook, Queen, or King.
- Piece color: White or Black.

The board also maintains additional game information:

- Castling rights.
- En passant target square.
- Current position.
- King-square information for position tracking.

</details>

<details>
<summary><b>⚙️ Move Generation</b></summary>

The `MoveGenerator` class handles the generation and validation of chess moves.

It implements:

- Pawn movement and captures.
- Knight movement.
- Bishop diagonal movement.
- Rook horizontal and vertical movement.
- Queen movement.
- King movement.
- Castling validation.
- En passant captures.
- Promotion moves.

Generated moves are validated against king safety to prevent illegal positions.

</details>

<details>
<summary><b>👑 Special Chess Moves</b></summary>

**Castling**

- King-side castling.
- Queen-side castling.
- Checks whether the king is in check or passes through an attacked square.
- Maintains castling rights when the king or rook moves or a rook is captured on its original square.

**En Passant**

- Tracks the target square after a pawn's double advance.
- Supports en passant captures and removes the captured pawn.

**Pawn Promotion**

Supports all four promotion choices:

- Queen
- Rook
- Knight
- Bishop

</details>

<details>
<summary><b>🏁 Game State Management</b></summary>

The engine tracks the current game state:

- Playing
- Check
- Checkmate
- Stalemate

It also maintains move history, allowing previous positions and turns to be restored.

</details>

## 🤖 Chess AI

The computer opponent uses **Minimax with Alpha-Beta Pruning** to explore possible move sequences and select a move based on the resulting position.

### 1. Evaluation Function

The evaluation function combines material values with positional bonuses.

The material values are:

| Piece | Value |
|---|---:|
| Pawn | 100 |
| Knight | 320 |
| Bishop | 330 |
| Rook | 500 |
| Queen | 900 |
| King | 0 |

The evaluation also incorporates a piece-square table for knights, rewarding or penalizing their positions depending on their placement on the board.

The overall evaluation follows:

```cpp
evaluation = whiteScore - blackScore;
```

Positive scores favor White, while negative scores favor Black.

### 2. Minimax Algorithm

Minimax explores possible moves recursively, alternating between maximizing and minimizing players.

- White attempts to maximize the evaluation.
- Black attempts to minimize the evaluation.
- Checkmate positions receive a large positive or negative score.
- Stalemate positions receive a score of zero.

### 3. Alpha-Beta Pruning

Alpha-Beta Pruning improves the Minimax search by eliminating branches that cannot influence the final move selection.

It maintains two values:

- **Alpha (α):** The best score currently available to the maximizing player.
- **Beta (β):** The best score currently available to the minimizing player.

When:

\[
\beta \leq \alpha
\]

The remaining branches of that search path can be skipped.

This reduces unnecessary position evaluations while preserving the result of Minimax.

<details>
<summary><b>How the AI selects a move</b></summary>

1. Generate all legal moves for the current position.
2. Simulate each possible move.
3. Recursively explore subsequent positions using Alpha-Beta Pruning.
4. Evaluate the resulting positions using material and positional scores.
5. Undo simulated moves to restore the previous state.
6. Record considered moves and their evaluation scores.
7. Select the move with the best evaluation for the AI's color.

</details>

The current AI searches to a depth of 4 plies.

## 🏗️ Project Architecture

The project separates the chess engine, AI, and graphical interface into independent modules.

```text
Chess/
│
├── Assets/
│   ├── Fonts/
│   └── Pieces/
│       ├── BlackWood/
│       └── WhiteWood/
│
├── ai/
│   ├── ChessAi.cpp
│   └── ChessAi.hpp
│
├── engine/
│   ├── Board.cpp
│   ├── Board.hpp
│   ├── CastlingRights.hpp
│   ├── ChessGame.cpp
│   ├── ChessGame.hpp
│   ├── FenLoader.cpp
│   ├── FenLoader.hpp
│   ├── Move.hpp
│   ├── MoveGenerator.cpp
│   ├── MoveGenerator.hpp
│   ├── Piece.hpp
│   ├── Position.hpp
│   └── Square.hpp
│
├── tests/
│   └── PerftTest.cpp
│
├── ui/
│   ├── BoardLayout.hpp
│   ├── ChessController.cpp
│   ├── ChessController.hpp
│   ├── Constants.hpp
│   ├── Input.cpp
│   ├── Input.hpp
│   ├── LiveResize.cpp
│   ├── LiveResize.hpp
│   ├── Renderer.cpp
│   ├── Renderer.hpp
│   ├── StartScreenLayout.hpp
│   └── UIState.hpp
│
├── main.cpp
└── README.md
```

<details>
<summary><b>📦 Engine Module</b></summary>

Responsible for the actual rules and mechanics of chess.

- Board representation and piece management.
- Move generation and legal move validation.
- Special move handling.
- Position loading through FEN.
- Game-state management.
- Move history and undo functionality.
- King position tracking.

</details>

<details>
<summary><b>🤖 AI Module</b></summary>

Responsible for computer move selection.

- Material-based position evaluation.
- Piece-square positional evaluation.
- Recursive Minimax search.
- Alpha-Beta Pruning.
- Maximizing and minimizing player decisions.
- Checkmate and stalemate evaluation.
- Move evaluation logging.

</details>

<details>
<summary><b>🖥️ UI Module</b></summary>

Responsible for rendering and player interaction.

- Chessboard and piece rendering.
- Mouse input handling.
- Legal move highlighting.
- Piece selection.
- Promotion selection.
- Responsive board positioning.
- Live window resizing on Windows.

</details>

<details>
<summary><b>🧪 Tests Module</b></summary>

Contains a perft-style performance test that recursively explores legal move sequences.

The benchmark reports:

- Search depth.
- Number of explored nodes.
- Execution time.
- Cumulative execution time.

</details>

## ⚡ Implementation Highlights

### 1. Double-Stage Position Evaluation

The AI evaluates a position using both material and positional information.

Material evaluation determines the relative value of pieces on the board, while positional bonuses help distinguish between otherwise similar material configurations.

### 2. Alpha-Beta Pruning

Instead of exploring every possible continuation, the search skips branches that cannot improve the current best result.

This makes deeper search more practical without changing the Minimax decision.

### 3. Position Restoration

The engine stores previous positions in its game history.

Before making a move, the previous board position, turn, and game state are saved.

This allows the engine to restore the board after undo operations and during AI search.

### 4. Legal Move Validation

Move generation and move validation are handled separately.

Pseudo-legal moves are generated first, then checked to ensure the moving player's king is not left under attack.

Castling receives additional validation for attacked intermediate squares.

### 5. FEN Position Loading

The `FenLoader` class parses FEN position data to initialize the board.

It handles:

- Piece placement.
- Active color.
- Castling availability.
- En passant target square.

This allows the engine to initialize positions beyond the standard starting arrangement.

### 6. Performance Testing

The `PerftTest.cpp` file recursively explores legal move sequences from the starting position.

It measures the number of explored nodes and execution time at increasing search depths, providing a way to examine move-generation performance.

## 🚀 Getting Started

### Prerequisites

- C++ compiler supporting C++17.
- [SFML 3](https://www.sfml-dev.org/) installed and configured.
- MinGW or another compatible C++ toolchain.
- Windows environment for the native live-resizing implementation.

### Build & Run

From the project root, compile using MinGW:

```bash
g++ main.cpp engine/*.cpp ai/*.cpp ui/*.cpp -std=c++17 -Iengine -Iai -Iui -o Chess -lsfml-graphics -lsfml-window -lsfml-system -lcomctl32
```

Run the executable from the project root so the relative asset paths resolve correctly:

```bash
./Chess
```

### Running the Performance Test

Compile the perft benchmark separately:

```bash
g++ tests/PerftTest.cpp engine/*.cpp -std=c++17 -Iengine -o PerftTest
```

Run:

```bash
./PerftTest
```

## 🔮 Future Improvements

- [ ] Piece-square tables for all piece types.
- [ ] Improved move ordering.
- [ ] Iterative deepening.
- [ ] Transposition tables.
- [ ] Improved endgame evaluation.
- [ ] Quiescence search.
- [ ] More comprehensive perft validation using known reference positions.
- [ ] Move history display and chess notation.
- [ ] Adjustable AI difficulty.

---

<p align="center">
  <b>Built with C++ & SFML 3</b>
  <br/>
  <i>Understanding chess, one move at a time.</i>
</p>
