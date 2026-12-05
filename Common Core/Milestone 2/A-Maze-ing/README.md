*This project has been created as part of the 42 curriculum by grappo and aldel-lu*

# A-MAZE-ING

## Description

A-MAZE-ING is a Python maze generator and solver created for the 42 curriculum. The project generates a terminal-based ASCII maze, embeds a stylized "42" pattern inside the maze, and computes the path from a configurable entry point to a configurable exit point. The output is displayed in the terminal with color themes and also saved to a text file.

## Instructions

### Requirements

- Python 3.10 or newer
- `numpy`

### Installation

Install the required dependency:

```bash
python3 -m pip install numpy
```

### Execution

From the repository root, run:

```bash
python3 a_maze_ing.py
```

Use the menu to:

1. Generate a new maze
2. Show/Hide the solution path
3. Choose maze colors
4. Quit

The program reads configuration data from `config.txt` and writes output to a file named `output_<OUTPUT_FILE>`.

## Configuration File Format

The config file must follow this exact structure:

```text
WIDTH=<integer>
HEIGHT=<integer>
ENTRY=<x>,<y>
EXIT=<x>,<y>
OUTPUT_FILE=<name>.txt
PERFECT=<True|False>
```

Example:

```text
WIDTH=51
HEIGHT=51
ENTRY=0,0
EXIT=50,50
OUTPUT_FILE=maze.txt
PERFECT=False
```

- `WIDTH` — number of columns in the maze
- `HEIGHT` — number of rows in the maze
- `ENTRY` — entry coordinates inside the maze boundary, formatted as `x,y`
- `EXIT` — exit coordinates inside the maze boundary, formatted as `x,y`
- `OUTPUT_FILE` — output filename base (must end with `.txt`)
- `PERFECT` — `True` for a perfect maze, `False` to allow random extra passages

## Algorithm

### Maze generation algorithm

The project uses a randomized recursive backtracking style maze carving algorithm. The algorithm traverses the grid, knocks down walls to carve a path, and backtracks when no unvisited neighboring cells remain.

### Why this algorithm?

- It is easy to implement and maintain.
- It produces a fully connected maze with a clear solution path.
- It is efficient for the grid sizes used in this project.
- It supports extension to non-perfect mazes by randomly opening additional walls.

## Reusable Code

The most reusable parts of the code are:

- `Maze_Gen/walls.py`
  - `Maze` class: manages maze grid creation, path carving, solving, display, and file output.
  - `create_maze()`: initializes the maze grid and embeds the 42 pattern.
  - `wallbusting()`: carves the maze using randomized backtracking.
  - `solve_maze()`: computes the maze solution using breadth-first search.
  - `print_maze()`: renders the maze in the terminal using ASCII blocks and colors.
- `Maze_Gen/parser.py`
  - `read_config()`: loads configuration from `config.txt`.
  - `convert_types()`: validates and converts config entries to proper Python types.
  - `verify_data()`: ensures entry and exit coordinates are valid.

These modules can be reused in other maze-related tools, such as alternate display interfaces, maze export formats, or web-based maze generators.

## Resources

- Python 3 documentation: https://docs.python.org/3/
- NumPy documentation: https://numpy.org/doc/
- Maze generation overview: https://en.wikipedia.org/wiki/Maze_generation_algorithm
- Depth-first search maze algorithm: https://en.wikipedia.org/wiki/Maze_generation_algorithm#Depth-first_search

### AI usage

AI was used to help structure and write the README file, ensure it meets the 42 README requirements, and summarize the project features and implementation details. The code itself was developed manually in Python and the AI only assisted with documentation.

## Project Structure

- `a_maze_ing.py` — main program and user interface
- `config.txt` — configuration file for maze parameters
- `output_maze.txt` — example generated output file
- `Maze_Gen/` — maze package
  - `__init__.py`
  - `parser.py`
  - `walls.py`

## Advanced Features

- Embeds a stylized "42" shape in the maze when dimensions are large enough (minimum 11x11).
- Supports toggling display of the solution path.
- Includes multiple terminal color themes for maze visualization.
- Stores the generated maze and solution path in an output file.

## Team and Project Management

### Team roles

- `aldel-lu` — project design, maze generation logic, output formatting, and documentation.
- `grappo` — configuration handling, parser validation, and project testing.


### Tools used

- Python 3
- NumPy
- Terminal shell for execution and testing
