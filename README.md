# Battleship

By Ivan Hryshyn.

Battleship is a turn-based terminal game written in C++20. You play against the computer on two 10 × 10 boards. You can see your own fleet, but each cell on the enemy board stays hidden until you fire at it. The first player to sink the opposing fleet wins.

## Build and run

You need CMake 3.20 or later and a compiler that supports C++20. Run the following commands from the directory containing `CMakeLists.txt`. On Linux, this builds the game and both test executables, runs the tests, prints the rules, and then starts a game.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/sem --help
./build/sem
```

To build just the game after configuring the project, run `cmake --build build --target sem`. In CLion, open the project root and run the `sem` target. If CLion has already created a MinGW build in `cmake-build-debug` on Windows, you can also run the game from PowerShell.

```powershell
.\cmake-build-debug\sem.exe --help
.\cmake-build-debug\sem.exe
```

When you launch the game outside CLion, Windows needs access to the MinGW runtime libraries. If the game runs in the IDE but exits immediately in PowerShell, add the `bin\mingw\bin` directory from your CLion installation to the current session’s `Path`. Use a terminal that supports ANSI escape sequences so the game can redraw the boards in place.

## Rules and controls

1. **Start the game.** Press Enter on an empty line at the welcome screen to begin placing ships. The game reads keyboard input one line at a time. You can take as long as you need for each turn.
2. **Place your fleet.** Each side has ten ships covering twenty cells in total: one four-cell ship, two three-cell ships, three two-cell ships, and four single-cell ships. Type a starting coordinate such as `B7` and press Enter. For a ship longer than one cell, enter `H` (right) or `V` (down) on the next line. For example, a three-cell ship placed at `B7` facing right occupies `B7`, `C7`, and `D7`. Every ship must fit on the board. Leave a gap between ships, even diagonally. Enter `R` at a coordinate prompt to restart placement. The computer places its fleet automatically.
3. **Take a shot.** You go first. Enter a column letter from A to J followed immediately by a row number from 1 to 10. Lowercase letters work too. Hitting or sinking a ship gives you another shot. A miss passes the turn to your opponent. If you fire at a cell you have already tried, you choose another target. The result of the last shot appears below the boards. Press Enter when prompted to continue.
4. **Finish the game.** Sinking the last enemy ship ends the game immediately and displays the winner. A draw is impossible because the game resolves each shot before the next turn begins.

| Symbol | Meaning |
|---|---|
| `#` | An intact part of one of your ships. Unhit enemy ships stay hidden. |
| `X` | A hit on a ship. |
| `o` | A miss. The shot landed in water. |
| `.` | Water that has not been fired at on your board, or an unexplored cell on the enemy board. |

### Command-line options and welcome screen

| Where | Input | Result |
|---|---|---|
| Command line | `sem --help` | Prints the rules and exits with code 0. |
| Command line | `sem` or `sem --plain` | Opens the welcome screen. Colors are on by default. Use `--plain` to start with colors off. |
| Welcome screen | `--help` | Displays the rules and returns to the welcome prompt. |
| Welcome screen | `--plain` or `--color` | Turns colors off or on. Press Enter on an empty line to start with your most recent choice. |

The game redraws the screen the same way in both color modes. Starting the program with `sem --color`, an unknown argument, or more than one argument prints `Invalid arguments. Use --help.` and exits with code 1. At the welcome screen, an unrecognized command prints `Unknown command.` and prompts you again.

### Strategy

Start by firing at alternating cells in a checkerboard pattern to search for longer ships. After a hit, try a neighboring cell in the same row or column. Once you know the ship’s direction, follow it to find the remaining segments. Single-cell ships can occupy either half of the checkerboard, so you may need to search the remaining cells. The computer chooses uniformly at random from cells it has yet to fire at, so chance plays a part in each game.

## Design and implementation

The game runs on a single thread. The `main` function checks the command-line arguments and creates a `Game` for a normal session. Each game owns two `Player` objects, one for you and one for the computer. Each player owns a separate `Board`.

```mermaid
classDiagram
    direction TB
    Game "1" *-- "2" Player : manages both players
    Game *-- FleetPlacement : sets up fleets
    Game *-- ComputerAI : requests targets
    Game *-- ConsoleUI : handles interaction
    Player "1" *-- "1" Board : owns
    Board "1" *-- "100" Cell : stores
    Board "1" *-- "0..*" Ship : tracks
    Cell --> "0..1" Ship : identifies by index
```

[Full class diagram in PlantUML](Battleship.puml)

### Board and ships

The board stores 100 `Cell` objects in a two-dimensional array and keeps its ships in a `std::vector<Ship>`. Each cell has an `isShot` flag and an integer `shipIndex`. An index of −1 means water. All cells occupied by the same ship share its index, so a hit on any segment updates the damage count of that ship.

| Class or methods | Role |
|---|---|
| `Ship(type)`, `getLength`, `hit`, `isSunk` | The `ShipType` determines a length from 1 to 4. Each hit increases the damage count up to the ship’s length. The ship sinks when the count reaches its length. |
| `Board`, `isWithinBounds`, `isAreaFree`, `canPlaceShip` | A new board starts empty. The bounds check verifies that a ship fits in the chosen direction. The area check examines its proposed cells and a one-cell border around them. A valid placement must pass both checks. |
| `Board::placeShip` | Adds a valid ship to the vector and writes its index to the occupied cells. An invalid placement returns `false` before changing the board. |
| `Board::shoot`, `allShipsSunk` | A shot returns `OutOfBounds`, `AlreadyShot`, `Miss`, `Hit`, or `Sunk`. The board detects a repeated shot before applying damage. A fleet counts as sunk when it contains at least one ship and all its ships have sunk. |
| `Board::getSize`, `getCell`, `getUnshotCoordinates` | Return the board size, read-only access to a cell, and a list of available targets, respectively. An out-of-bounds coordinate passed to `getCell` throws `std::out_of_range`. |
| `Player(name)`, `getName`, `getBoard` | Each player stores a name and a board. The two overloads of `getBoard` provide mutable or read-only access. |

### Fleet placement, targeting, and turn order

- **FleetPlacement** sets up both fleets. For a single ship, `placeManualShip` reads a coordinate and, when needed, a direction. For the full fleet, `placeManually` places the predefined ships on a temporary board. Entering `R` discards that board and starts over. Automatic placement also discards a partial layout when an attempt fails. Its helper, `placeRandomShip`, tries up to 1,000 random position and direction combinations per ship. After 100 unsuccessful attempts to place the entire fleet, `placeAutomatically` reports an error. A player receives the completed board only after all ten ships fit.
- **ComputerAI** initializes its random number generator in the constructor. Its `chooseShot` method asks the player’s board for all untried coordinates and picks one at random. An empty target list raises an error. The board then determines the result of the shot.
- **Game** creates both players and sets the initial console mode. Its `run` method displays the welcome screen, calls `setupGame` to place the fleets, and manages turn order. The `playerTurn` method reads a target from the keyboard, while `computerTurn` obtains one from the computer. Both send the target to the opposing board and pass the result to the console. The `isGameOver` method checks both fleets, and `displayWinner` passes the winner’s name to the console.

### Console interface

| ConsoleUI methods | Role |
|---|---|
| `showWelcome`, `showHelp` | Display the welcome menu and print the rules. The constructor sets the initial color mode. |
| `readCoordinates`, `readPlacementCoordinates`, `readCoordinatesImpl` | Share format and range checks. They convert the typed coordinate to a zero-based `Coordinate{row, col}`. During placement, the input handler also recognizes the restart command. |
| `readDirection`, `waitForEnter` | Read a ship’s direction or wait for confirmation. If the input stream closes, the method throws an exception and `main` reports the error. |
| `drawBoard`, `displayBoards`, `drawRow`, `printSymbol` | Draw one board during placement and both boards during play. Each symbol reflects the cell’s state and whether ships on that board are visible. |
| `clearScreen`, `rememberShot`, `displayWinner` | Use ANSI sequences to clear the screen and reposition the cursor, save the latest shot result for the next redraw, and print the winner, respectively. |

## Testing

The project includes Catch2. The default CMake configuration registers two suites with CTest, covering **27 Catch2 test cases**.

| Executable | Test files | Coverage |
|---|---|---|
| `sem_tests` (24 cases) | `test_ship.cpp` (6), `test_board.cpp` (5), `test_game_rules.cpp` (6), `test_console_ui.cpp` (7) | Ship and board state, placement rules, random fleet generation, target selection, keyboard input, restarting placement, and enemy ship visibility. |
| `sem_turn_tests` (3 cases) | `test_game_turns.cpp` | Runs the actual `Game::run()` and `Board::shoot()` methods with predefined fleets. The tests control input, output, and computer targets to check the exact shot order and the winner. |

All 27 cases passed when compiled with g++ in C++20 mode, with 74 assertions in the first suite and 115 in the second.

### Sample inputs and expected results

| Scenario | Input or setup | Expected result |
|---|---|---|
| Correcting invalid input | At the firing prompt, enter a blank line, then `K5`, `A0`, `A01`, `J11`, `A!`, and `B7`. | The game keeps prompting until it accepts `B7`, which maps to row 6, column 1 in zero-based indexing. |
| Board edge and diagonal neighbors | Place a three-cell ship vertically from `J8`. On a separate empty board, try placing single-cell ships at `A1` and `B2`. | The first ship fits exactly, ending at `J10`. On the other board, the game rejects `B2` because the ships would touch diagonally. |
| Restarting placement | Enter `J1`, then `V`. At the next coordinate prompt, enter `R`. | Placement starts again with the first ship. The previous placement at `J1` is discarded. |
| Player victory | The test fleet has ships at `A1–B1` and `D1`. The player fires at `A1`, `A1`, `B1`, then `D1`. | The results are `Hit`, `AlreadyShot`, `Sunk`, and `Sunk`. The player wins before the computer fires. |
| Computer victory | In the same test setup, the player misses at `J10`. The computer then chooses `A1`, `B1`, and `D1`. | Each hit gives the computer another shot. Sinking the last ship wins the game. |
| Passing the turn both ways | The player and the computer each miss at `J10` on their opponent’s board. | The player takes the third shot. |
| One available target | Only `C7` remains untried on the board. | `ComputerAI::chooseShot` selects `C7`. |
| End of input | Close standard input while the game is waiting for a coordinate. | The program prints `Error: Input closed` and exits with code 1. |

## Credits

- The Catch2 authors developed Catch2 3.4.0, which the project uses for automated testing.
- OpenAI’s ChatGPT assisted with console interface changes, test design and preparation, the class diagram, and documentation.
