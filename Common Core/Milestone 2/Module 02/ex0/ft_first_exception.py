#!/usr/bin/python3

def input_temperature(temp_str: str) -> int:
    return (int(temp_str))


def test_temperature():
    x = "25"
    print("=== Garden Temperature ===")
    print()
    print(f"Input data is '{x}'")
    try:
        input_temperature(x)
        print(f"Temperature is now {x}°C")
    except ValueError as e:
        print(f"Caught input_temperature error: {e}")
    print()
    x = "abc"
    print(f"Input data is '{x}'")
    try:
        input_temperature(x)
        print(f"Temperature is now {x}°C")
    except ValueError as e:
        print(f"Caught input_temperature error: {e}")
    print()
    print("Hey look the code's still running!")


if __name__ == "__main__":
    test_temperature()
