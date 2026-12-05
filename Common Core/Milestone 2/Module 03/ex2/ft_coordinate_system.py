#!/usr/bin/python3
import math


def get_player_pos() -> tuple:
    while True:
        try:
            print("Enter new coordinates "
                  "as floats in format 'x,y,z': ", end="")
            coords = list((input().split(",")))
            res = []
            if len(coords) != 3:
                raise Exception
            else:
                try:
                    for i in range(0, 3):
                        elem = float(coords[i])
                        res.append(elem)
                except Exception as e:
                    print(f"Error on parameter '{coords[i]}': "
                          f"{e}")
                else:
                    return (tuple((res)))
        except Exception:
            print("Invalid syntax")


def calc_distance(p1: tuple, p2: tuple) -> float:
    r = math.sqrt((p1[0] - p2[0])**2 + (p1[1] - p2[1])**2 + (p1[2] - p2[2])**2)
    return (round(r, 4))


def coord_sys():
    center = (0, 0, 0)
    print("=== Game Coordinate System ===")
    print()
    print("Getting a first set of coordinates...")
    pos1 = get_player_pos()
    print(f"Got a first tuple: {pos1}")
    print(f"It includes: X = {pos1[0]}, Y = {pos1[1]}, Z = {pos1[2]}")
    print(f"Distance to center: {calc_distance(center, pos1)}")
    print()
    print("Getting a second sets of coordinates...")
    pos2 = get_player_pos()
    print(f"Distance between the 2 sets of "
          f"coordinates: {calc_distance(pos1, pos2)}")


if __name__ == "__main__":
    coord_sys()
