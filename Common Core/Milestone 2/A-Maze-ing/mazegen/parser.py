import typing
import numpy as np


class CoordsError(Exception):
    pass


def check_42_coords(maze: np.ndarray, height: int, width: int,
                    entry: tuple[int, int], exit: tuple[int, int]) -> bool:
    """Return True if entry and exit
    locations are not inside 42 pattern cells."""
    res = True
    for y in range(1, height + 1):
        for x in range(1, width + 1):
            if maze[y, x].vis == 4:
                if entry[0] == y and entry[1] == x:
                    res = False
                if exit[0] == y and exit[1] == x:
                    res = False

    return res


def verify_data(height: int, width: int,
                entry: tuple[int, int], exit: tuple[int, int]) -> None:
    """Validate that maze entry and exit are distinct and inside bounds."""
    res = "" if entry != exit else "Entry and exit are in the same position"
    if res == "":

        if (entry[0] < 0 or entry[0] >= width or
                entry[1] < 0 or entry[1] >= height):
            res = "Entry must be inside maze walls"
        if exit[0] < 0 or exit[0] >= width or exit[1] < 0 or exit[1] >= height:
            res = "Exit must be inside maze walls"
    if res != "":
        raise CoordsError(res)


def convert_types(config_dict: dict) -> dict:
    """Normalize configuration values to correct Python types."""
    for key, value in config_dict.items():
        if key == "WIDTH" or key == "HEIGHT":
            config_dict[key] = int(value)
        elif key == "ENTRY" or key == "EXIT":
            if "," not in value:
                raise Exception(
                    f"Error in config file: {value}"
                    " is not a valid tuple, it should be 'num,num'"
                )
            else:
                config_dict[key] = value.split(",")
                config_dict[key] = [int(x) for x in config_dict[key]
                                    if x.isnumeric()]
                if len(config_dict[key]) != 2:
                    raise Exception(
                        f"Error in config file: {value}"
                        " is not a valid tuple, it should be 'num,num'")
                config_dict[key] = tuple((config_dict[key]))
        elif key == "OUTPUT_FILE":
            if not value.endswith(".txt"):
                raise Exception("OUTPUT_FILE must end with .txt")
        elif key == "PERFECT":
            if value == "False":
                config_dict[key] = False
            elif value == "True":
                config_dict[key] = True
            else:
                raise Exception("Error in config file: "
                                "PERFECT flag must be True or False")
    return config_dict


def read_config(filename: str) -> dict:
    """Read maze generator settings from a config file and convert types."""
    config_dict: dict[str, typing.Any] = {
        "WIDTH": None,
        "HEIGHT": None,
        "ENTRY": None,
        "EXIT": None,
        "OUTPUT_FILE": None,
        "PERFECT": None
    }
    with open(filename) as file:
        content = file.read()
        split_content_n = content.split("\n")
    for el in split_content_n:
        if el[0] == "#":
            continue
        if "=" not in el:
            raise Exception(
                "Error in config.txt, follow rules 'KEY=VALUE'")
        if el.split("=")[0] not in config_dict.keys():
            raise Exception(
                f"Error in config.txt: {el.split('=')[0]} is not valid")
        elist = el.split("=")
        if elist[0] in config_dict.keys():
            config_dict[elist[0]] = elist[1]
        else:
            raise Exception(
                f"Error in config.txt: {el[0]} is not valid")

    if None in config_dict.values():
        missing = [k for k, v in config_dict.items() if v is None]
        raise Exception(
            "Element(s) are missing in config file: "
            f"{missing}")
    return convert_types(config_dict)
