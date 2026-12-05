#!/usr/bin/python3

import sys


def command_quest(input: list):
    x = len(input)
    print("=== Command Quest ===")
    print(f"Program name: {input[0]}")
    if x == 1:
        print("No arguments provided!")
    else:
        print(f"Arguments received: {x - 1}")
        for y in range(1, x):
            print(f"Argument {y}: {input[y]}")
    print(f"Total arguments: {x}")
    print()


if __name__ == "__main__":
    command_quest(sys.argv)
