import numpy as np
import random
from collections import deque
import mazegen.parser as parser
import typing
COLORS = {
    "42": "\033[0;43m",
    "wall": "\033[0;34m",
    "reset": "\033[0m",
    "solution": "\033[0;107m",
    "entry": "\033[0;42m",
    "exit": "\033[0;41m"
}


class ColorError(Exception):
    pass


class Coords42Error(Exception):
    pass


class Cell():
    def __init__(self, vis: int) -> None:
        self.north = 1
        self.east = 1
        self.south = 1
        self.west = 1
        self.vis = vis

    def get_value(self) -> int:
        """Return a wall-encoded integer value for this cell."""
        res = 0
        if self.north == 1:
            res += 1
        if self.east == 1:
            res += 2
        if self.south == 1:
            res += 4
        if self.west == 1:
            res += 8
        return res


class Maze():
    """Generate, solve, and print a maze with optional path display."""

    def __init__(self, width: int, height: int,
                 entry: tuple[int, int], exit: tuple[int, int],
                 name: str, perfect: bool) -> None:
        """Initialize a maze generator with size, entry/exit, and options."""
        self.width = width
        self.height = height
        self.entry = entry
        self.exit = exit
        self.name = name
        self.perfect = perfect
        self.maze = np.ones((self.height + 2, self.width + 2), dtype=Cell)
        self.path: list[tuple[int, int]] = []
        self.show = 1

    def create_maze(self) -> str | None:
        """Build the maze frame and add the
        42 pattern if the maze is large enough."""
        for x in range(self.width + 2):
            self.maze[0, x] = Cell(3)

        for y in range(1, self.height + 2):
            self.maze[y, 0] = Cell(3)
            for x in range(1, self.width + 2):
                self.maze[y, x] = Cell(0)
            self.maze[y, self.width + 1] = Cell(3)

        for x in range(self.width + 2):
            self.maze[self.height + 1, x] = Cell(3)

        if self.height > 10 and self.width > 10:
            x_42 = int(self.width / 2 - 2)
            y_42 = int(self.height / 2 - 1)
            self.maze[y_42, x_42].vis = 4
            self.maze[y_42, x_42 + 4].vis = 4
            self.maze[y_42, x_42 + 5].vis = 4
            self.maze[y_42, x_42 + 6].vis = 4
            self.maze[y_42 + 1, x_42].vis = 4
            self.maze[y_42 + 1, x_42 + 6].vis = 4
            self.maze[y_42 + 2, x_42].vis = 4
            self.maze[y_42 + 2, x_42 + 1].vis = 4
            self.maze[y_42 + 2, x_42 + 2].vis = 4
            self.maze[y_42 + 2, x_42 + 4].vis = 4
            self.maze[y_42 + 2, x_42 + 5].vis = 4
            self.maze[y_42 + 2, x_42 + 6].vis = 4
            self.maze[y_42 + 3, x_42 + 2].vis = 4
            self.maze[y_42 + 3, x_42 + 4].vis = 4
            self.maze[y_42 + 4, x_42 + 2].vis = 4
            self.maze[y_42 + 4, x_42 + 4].vis = 4
            self.maze[y_42 + 4, x_42 + 5].vis = 4
            self.maze[y_42 + 4, x_42 + 6].vis = 4
        else:
            return "Couldn't add the 42; maze must be at least 11x11"
        return None

    def check_vis(self, x: int, y: int) -> list[int]:
        """Return open neighbor directions for the cell at (x, y)."""
        res: list[int] = []

        if self.maze[y - 1, x].vis == 0:
            res.append(1)
        if self.maze[y, x + 1].vis == 0:
            res.append(2)
        if self.maze[y + 1, x].vis == 0:
            res.append(3)
        if self.maze[y, x - 1].vis == 0:
            res.append(4)
        return res

    def wallbusting(self) -> None:
        """Carve the maze by visiting cells and
        removing walls until complete."""
        m_x = self.entry[0] + 1
        m_y = self.entry[1] + 1

        while not (self.maze[m_y - 1, m_x].vis in (2, 3) and
                   self.maze[m_y + 1, m_x].vis in (2, 3) and
                   self.maze[m_y, m_x + 1].vis in (2, 3) and
                   self.maze[m_y, m_x - 1].vis in (2, 3)):

            if (self.maze[m_y - 1, m_x].vis == 0 or
                    self.maze[m_y + 1, m_x].vis == 0 or
                    self.maze[m_y, m_x + 1].vis == 0 or
                    self.maze[m_y, m_x - 1].vis == 0):

                self.maze[m_y, m_x].vis = 1
                dirs = self.check_vis(m_x, m_y)
                dir = random.choice(dirs)

                if dir == 1:
                    self.maze[m_y, m_x].north = 0
                    self.maze[m_y - 1, m_x].south = 0
                    m_y -= 1

                elif dir == 2:
                    self.maze[m_y, m_x].east = 0
                    self.maze[m_y, m_x + 1].west = 0
                    m_x += 1

                elif dir == 3:
                    self.maze[m_y, m_x].south = 0
                    self.maze[m_y + 1, m_x].north = 0
                    m_y += 1

                elif dir == 4:
                    self.maze[m_y, m_x].west = 0
                    self.maze[m_y, m_x - 1].east = 0
                    m_x -= 1

            else:
                self.maze[m_y, m_x].vis = 2

                if (self.maze[m_y, m_x].north == 0 and
                        self.maze[m_y - 1, m_x].vis not in (2, 3)):
                    m_y -= 1

                elif (self.maze[m_y, m_x].east == 0 and
                      self.maze[m_y, m_x + 1].vis not in (2, 3)):
                    m_x += 1

                elif (self.maze[m_y, m_x].south == 0 and
                      self.maze[m_y + 1, m_x].vis not in (2, 3)):
                    m_y += 1

                elif (self.maze[m_y, m_x].west == 0 and
                      self.maze[m_y, m_x - 1].vis not in (2, 3)):
                    m_x -= 1

        if self.perfect is False:
            for i in range(1, self.height + 1):
                for j in range(1, self.width + 1):
                    if self.maze[i, j].vis not in (3, 4):
                        chance = random.randrange(100)
                        if chance >= 0 and chance <= 15:
                            if (self.maze[i, j].north == 1 &
                                (self.maze[i, j].east == 1 |
                                 self.maze[i, j].south == 1 |
                                 self.maze[i, j].west == 1)):
                                if self.maze[i - 1, j].vis not in (3, 4):
                                    self.maze[i - 1, j].south = 0
                                    self.maze[i, j].north = 0
                        elif chance > 15 and chance <= 30:
                            if (self.maze[i, j].east == 1 &
                                (self.maze[i, j].north == 1 |
                                 self.maze[i, j].south == 1 |
                                 self.maze[i, j].west == 1)):
                                if self.maze[i, j + 1].vis not in (3, 4):
                                    self.maze[i, j + 1].west = 0
                                    self.maze[i, j].east = 0
                        elif chance > 30 and chance <= 45:
                            if (self.maze[i, j].south == 1 &
                                (self.maze[i, j].east == 1 |
                                 self.maze[i, j].north == 1 |
                                 self.maze[i, j].west == 1)):
                                if self.maze[i + 1, j].vis not in (3, 4):
                                    self.maze[i + 1, j].north = 0
                                    self.maze[i, j].south = 0
                        elif chance > 45 and chance <= 60:
                            if (self.maze[i, j].west == 1 &
                                (self.maze[i, j].east == 1 |
                                 self.maze[i, j].south == 1 |
                                 self.maze[i, j].north == 1)):
                                if self.maze[i, j - 1].vis not in (3, 4):
                                    self.maze[i, j - 1].east = 0
                                    self.maze[i, j].west = 0

    def solve_maze(self) -> None:
        """Find a path from entry to exit and store it in self.path."""
        en_x, en_y = self.entry
        ex_x, ex_y = self.exit
        en_x += 1
        en_y += 1
        ex_x += 1
        ex_y += 1

        queue: typing.Deque = deque()
        queue.append((en_y, en_x, [(en_y, en_x)]))
        visited = set()
        visited.add((en_y, en_x))

        while queue:
            y, x, self.path = queue.popleft()

            if (y, x) == (ex_y, ex_x):
                break

            # Nord
            if self.maze[y, x].north == 0 and (y-1, x) not in visited:
                visited.add((y-1, x))
                queue.append((y-1, x, self.path + [(y-1, x)]))
            # Est
            if self.maze[y, x].east == 0 and (y, x+1) not in visited:
                visited.add((y, x+1))
                queue.append((y, x+1, self.path + [(y, x+1)]))
            # Sud
            if self.maze[y, x].south == 0 and (y+1, x) not in visited:
                visited.add((y+1, x))
                queue.append((y+1, x, self.path + [(y+1, x)]))
            # Ovest
            if self.maze[y, x].west == 0 and (y, x-1) not in visited:
                visited.add((y, x-1))
                queue.append((y, x-1, self.path + [(y, x-1)]))

    def output(self, sol_path: str) -> None:
        """Write the generated maze and its path to the output file."""
        with open(f"output_{self.name}", "w") as f:
            start = False
            for y in self.maze:
                for x in y:
                    if x.vis != 3:
                        f.write(f"{x.get_value():X}")
                        start = True
                if start:
                    f.write("\n")
            f.write("\n")
            f.write(f"{str(self.entry[0])},{str(self.entry[1])}\n")
            f.write(f"{str(self.exit[0])},{str(self.exit[1])}\n")
            f.write(sol_path + "\n")

    def print_maze(self) -> None:
        """Render the maze to the terminal with color-coded walls and path."""
        # Output grid: each cell = 2 chars, plus 1 to close the border
        rows = self.height * 2 + 1
        cols = self.width * 2 + 1
        grid = [[['█', 'wall'] for _ in range(cols)] for _ in range(rows)]

        for y in range(1, self.height + 1):
            for x in range(1, self.width + 1):
                cell = self.maze[y, x]
                coord = (y, x)

                gy = (y - 1) * 2 + 1
                gx = (x - 1) * 2 + 1

                grid[gy][gx] = [" ", "reset"]
                if cell.vis == 4:
                    grid[gy][gx][1] = "42"
                if self.show > 0:
                    if coord in self.path:
                        grid[gy][gx][1] = "solution"
                if coord == (self.entry[1] + 1, self.entry[0] + 1):
                    grid[gy][gx][1] = "entry"
                if coord == (self.exit[1] + 1, self.exit[0] + 1):
                    grid[gy][gx][1] = "exit"

                if cell.north == 0:
                    grid[gy - 1][gx] = [" ", "reset"]
                if cell.south == 0:
                    grid[gy + 1][gx] = [" ", "reset"]
                if cell.west == 0:
                    grid[gy][gx - 1] = [" ", "reset"]
                if cell.east == 0:
                    grid[gy][gx + 1] = [" ", "reset"]

        for row in grid:
            line = ""
            for char, value in row:
                color = COLORS.get(value)
                block = "██" if char == "█" else "  "
                line += f"{color}{block}{COLORS['reset']}"
            print(line)

    def parsing_path(self) -> str:
        """Convert the stored path into a string of compass directions."""
        res = ""
        for key in range(0, len(self.path) - 1):
            if (self.path[key][0] == self.path[key + 1][0] and
                    (self.path[key + 1][1] > self.path[key][1])):
                res += "E"
            elif (self.path[key][0] == self.path[key + 1][0] and
                    (self.path[key + 1][1] < self.path[key][1])):
                res += "W"
            elif (self.path[key][1] == self.path[key + 1][1] and
                    (self.path[key + 1][0] > self.path[key][0])):
                res += "S"
            elif (self.path[key][1] == self.path[key + 1][1] and
                    (self.path[key + 1][0] < self.path[key][0])):
                res += "N"
        return res

    def amazeing_project(self) -> None:
        """Create, validate, solve, and
        display a maze as part of the main flow."""
        message = self.create_maze()
        if not parser.check_42_coords(self.maze, self.height,
                                      self.width, self.entry, self.exit):
            raise Coords42Error("Exit and/or Entry are in 42 walls")
        self.wallbusting()
        self.solve_maze()
        pars_path = self.parsing_path()
        self.output(pars_path)
        self.print_maze()
        if message is not None:
            print(message)

    def showpath(self) -> None:
        """Toggle whether the solved path is shown when printing the maze."""
        self.show *= -1


def choose_colors(choice: str) -> None:
    """Set the terminal color palette for the maze display."""
    if choice == "1":
        COLORS["42"] = "\033[0;43m"
        COLORS["wall"] = "\033[0;34m"
        COLORS["solution"] = "\033[0;107m"
    elif choice == "2":
        COLORS["42"] = "\033[0;105m"
        COLORS["wall"] = "\033[0;93m"
        COLORS["solution"] = "\033[0;101m"
    elif choice == "3":
        COLORS["42"] = "\033[0;106m"
        COLORS["wall"] = "\033[0;91m"
        COLORS["solution"] = "\033[0;100m"
    elif choice == "4":
        COLORS["42"] = "\033[0;41m"
        COLORS["wall"] = "\033[1;92m"
        COLORS["solution"] = "\033[0;103m"
    else:
        raise ColorError("Wrong input")
