A C++ console application that lets you manage a professional football player through a simple menu-driven interface.
It demonstrates object-oriented inheritance concepts using two core classes: `Player` and `ProfessionalPlayer`.

## Project Structure

| File | Description |
|------|-------------|
| `player.h` / `player.cpp` | Defines the base `Player` class |
| `professional_player.h` / `professional_player.cpp` | Defines `ProfessionalPlayer`, built on top of `Player` |
| `main.cpp` | Handles the menu and user interaction |

## How It Works

On startup, the program creates a professional player named `Miguel` with a base wage of `900`.

The user is presented with a menu of 7 options:

| Option | Description |
|--------|-------------|
| 1 - Add goals | Adds between 1 and 13 goals to the current match. A match must be registered first |
| 2 - Add a match | Registers one more match. Up to 10 matches can be played before collecting a salary |
| 3 - Check number of goals | Displays the total goals scored so far |
| 4 - Check number of matches | Displays the total matches played so far |
| 5 - Check goals/game average | Calculates and displays the goals per match average |
| 6 - Check expected monthly salary | Displays the expected salary based on performance, then resets the season |
| 7 - Exit | Ends the program |

## Classes Overview

### `Player`
- Stores the player's `name`, `_matches`, `_goals`, and a `_match_pending` flag
- Enforces that goals can only be added after a match has been registered
- Supports: `addMatch`, `addGoals`, `matches`, `goals`, `matchPending`, and `reset`

### `ProfessionalPlayer`
- Extends `Player` with a `baseWage`
- Monthly salary is calculated as `baseWage + (goalsAverage * 20)`
- Supports: `goalsAverage` and `wage` (which also triggers a season reset)

## Building

### Windows (Git Bash)
```bash
mingw32-make
```

### Linux/macOS
```bash
make
```

## Running

### Windows (Git Bash)
```bash
./player-manager
```

### Linux/macOS
```bash
./player-manager
```

## Notes

- Goals must be between 1 and 13. Values outside this range are rejected.
- A match must be registered before goals can be added. The application enforces this at both the UI and class level.
- Input validation is handled throughout. Invalid entries prompt the user to try again without crashing.
