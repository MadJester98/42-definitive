#!/usr/bin/python3
import typing
import sys


def ancient_text(input: list[str]):
    if len(input) <= 1:
        print("No files given. Usage: ft_ancient_text.py <file>")
        return
    input.pop(0)
    print("=== Cyber Archives Recovery ===")
    for x in input:
        print(f"Accessing file '{x}'")
        try:
            f: typing.IO = open(x)
            print("---")
            print()
            print(f.read())
            print()
            print("---")
            f.close()
            print(f"File '{x}' closed")
        except Exception as e:
            print(f"Error opening file '{x}': {e}")
            break


if __name__ == "__main__":
    ancient_text(sys.argv)
