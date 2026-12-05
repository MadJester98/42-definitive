#!/usr/bin/python3
import sys
import typing


def ancient_text(arg: list[str]):
    if len(arg) <= 1:
        print("No files given. Usage: ft_ancient_text.py <file>")
        return
    arg.pop(0)
    print("=== Cyber Archives Recovery ===")
    for x in arg:
        print(f"Accessing file '{x}'")
        try:
            f: typing.IO = open(x)
            print("---")
            print()
            n = f.read()
            print(n)
            print()
            print("---")
            f.close()
            print(f"File '{x}' closed")
            print()
            n = n.replace("\n", "#\n")
            if n.endswith("\n") is False:
                n = n + "#"
            print("Transform data:")
            print("---")
            print()
            print(n)
            print()
            print("---")
            print("Enter new file name (or empty): ", end="", flush=True)
            new_name = sys.stdin.readline().strip()
            if new_name == "":
                print("Not saving data")
            else:
                print(f"Saving data to {new_name}")
                new = open(new_name, "w")
                new.write(n)
                new.close()
                print(f"Data saved in new file '{new_name}'")
        except Exception as e:
            print(f"[STDERR] Error opening file '{x}': {e}", file=sys.stderr)


if __name__ == "__main__":
    ancient_text(sys.argv)
