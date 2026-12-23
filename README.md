# Chess

A terminal-based chess game written in C++ by **Kian Davoudi, Param
Khurana, and Zeyd Sheikh**.

The project uses an MVC (Model--View--Controller) design and supports
human and computer players, four computer difficulty levels, custom
board setup, legal-move display, move history, and saving/loading game
history.

## Features

-   **Three player modes**
    -   Computer vs. Computer
    -   Human vs. Computer
    -   Human vs. Human
-   **Four computer levels** (`computer1` through `computer4`).
-   **Legal move generation** for the pieces, with available moves
    displayed to human players.
-   **Level 4 computer evaluation** that weighs captures against the
    potential loss of vulnerable pieces and gives an additional bonus
    for moves that give check.
-   **Custom board setup**, allowing pieces to be placed on chosen
    squares before play continues.
-   **Move history**, displayed in the terminal and saved to a file.
-   **Load saved move history**.
-   **Custom terminal board formatting**.

## Requirements

-   A C++ build environment.
-   `make`.

## Build and run

From the project directory, build the executable:

``` bash
make
```

Then launch the game:

``` bash
./chess.exe
```

If the executable has already been built, you can run it directly.

## Starting a game

When the program starts, choose the desired player combination by
entering one of the following:

  -----------------------------------------------------------------------
  Mode                                Input
  ----------------------------------- -----------------------------------
  Human vs. Human                     `human human`

  Human vs. Computer                  `human computer1` (or another
                                      computer level)

  Computer vs. Human                  `computer1 human` (or another
                                      computer level)

  Computer vs. Computer               `computer1 computer2` (choose
                                      levels independently)
  -----------------------------------------------------------------------

Replace a computer identifier with `computer1`, `computer2`,
`computer3`, or `computer4` to select that computer player's level.

**Player order matters:** the first player entered is White and the
second is Black. Either a human or a computer can occupy either
position.

Human players are prompted to enter a name. The board is then displayed
and the game waits for a command.

## Commands

Enter these commands at the game prompt:

  -----------------------------------------------------------------------
  Command                             Description
  ----------------------------------- -----------------------------------
  `m`                                 Make a move. For a human player,
                                      displays the available legal moves
                                      and prompts for a move. For a
                                      computer player, generates and
                                      plays its move.

  `resign`                            Resign the current game.

  `history`                           Display the recorded moves, with
                                      the newest move first.

  `save`                              Save the current move history. The
                                      program chooses a filename and
                                      prints it.

  `load <filename>`                   Load a saved move-history file.

  `set`                               Enter custom board setup mode.

  `quit`                              Exit the program.
  -----------------------------------------------------------------------

### Making a move as a human

1.  Enter `m` when prompted.
2.  Review the legal moves printed by the game.
3.  Enter the move using the format `Source->Destination`.

For example:

``` text
A2->A3
```

The game applies the move if it is legal. If the move is invalid, the
program prompts you to enter a valid move. Turns alternate between White
and Black.

### Making a move as a computer

When it is a computer player's turn, enter `m` to have the computer
generate and play its move. In mixed games, the same command behaves
according to the current player's type.

## Custom board setup

Enter:

``` text
set
```

The current board is cleared and you can place pieces manually.

First enter the piece symbol:

  Piece    Symbol
  -------- -----------
  Pawn     `p` / `P`
  Knight   `n` / `N`
  Bishop   `b` / `B`
  Rook     `r` / `R`
  Queen    `q` / `Q`
  King     `k` / `K`

Lowercase symbols represent **Black** pieces; uppercase symbols
represent **White** pieces.

Next, enter the square where the piece should be placed, using the same
coordinate format as moves (for example, `A2`). Repeat to place
additional pieces. Enter:

``` text
exit
```

to finish setup. The game then continues from the configured board
position.

## Move history and saved games

-   Enter `history` to print the recorded moves, one move per line,
    newest first.
-   If no moves have been recorded, the game reports that no moves are
    available.
-   Enter `save` to save the current move history. The program generates
    and displays the filename.
-   Enter `load <filename>` to load a saved history file. The loaded
    moves are displayed in the order they were played.

## Computer player: Level 4

The Level 4 computer uses a point-based move evaluation rather than
choosing moves randomly or prioritizing captures alone.

The piece values used by the evaluator are:

  Piece      Value
  -------- -------
  Pawn           1
  Bishop         3
  Knight         5
  Rook           7
  Queen          9

The king is excluded from this material score. For each candidate move,
the computer:

1.  Generates the legal moves for its pieces.
2.  Calculates the material value of any opponent piece that could be
    captured.
3.  Simulates the candidate move without changing the actual board.
4.  Estimates the maximum material value that could be lost if the
    opponent captures a vulnerable piece.
5.  Subtracts the potential loss from the capture value.
6.  Multiplies that result by 10 and adds 5 if the move gives check.
7.  Selects a move with the highest score. If several moves share the
    highest score, one is chosen at random.

This evaluation helps the computer avoid trades where a small capture
could expose a more valuable piece.

## Design and architecture

The code follows the **Model--View--Controller (MVC)** pattern:

-   **Model:** Represents the game state and chess concepts. The
    documented model classes include `Board`, `Piece` and its piece
    subclasses (`Rook`, `Knight`, `King`, `Queen`, and `Pawn`), `Player`
    and its subclasses (`HumanPlayer` and `ComputerPlayer`), `Coord`,
    `Tile`, `Data`, `History`, `Queue`, and `Constants`.
-   **View:** `InputOutput` defines the input/output interface.
    `Terminal` implements it using terminal input and output.
-   **Controller:** `Controller` and `main.cc` coordinate the game,
    interact with the model, and communicate through the view.

The abstract player, piece, and input/output interfaces are intended to
keep components loosely coupled. For example, another input/output
implementation could provide a graphical interface while implementing
the operations defined by `InputOutput`.

## Contributors

-   Kian Davoudi
-   Param Khurana
-   Zeyd Sheikh
