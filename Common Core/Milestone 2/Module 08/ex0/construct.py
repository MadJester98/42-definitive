import sys
import os
import site


def is_env() -> bool:
    return sys.prefix != sys.base_prefix


def construct() -> None:
    if is_env() is True:
        print("MATRIX STATUS: Welcome to the construct")
        print()
        print(f"Current Python: {sys.executable}")
        print(f"Virtual Environment: {os.path.basename(sys.prefix)}")
        print(f"Environment path: {sys.prefix}")
        print()
        print("SUCCESS: You're in an isolated environment!")
        print("Safe to install packages without affecting the global system.")
        print()
        print("Package installation path:")
        path = site.getsitepackages()
        for x in path:
            print(x)
        print()
    else:
        print("MATRIX STATUS: You're still plugged in")
        print()
        print(f"Current Python: {sys.executable}")
        print("Virtual Environment: None detected")
        print()
        print("WARNING! You're in a global environment!")
        print("The machine can see everything you install")
        print()
        print("to enter the construct, run:")
        print("python3 -m venv [environment_name]")
        print("source [environment_name]/bin/activate # On Unix")
        print("[environment_name]\\Scripts\\activate # On Windows")
        print()
        print("Then run this program again")


if __name__ == "__main__":
    construct()
