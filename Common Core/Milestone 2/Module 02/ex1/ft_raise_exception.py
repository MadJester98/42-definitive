#!/usr/bin/python3

def input_temperature(temp_str: str) -> int:
    res = int(temp_str)
    if res < 0:
        raise Exception(f"{temp_str}°C is too cold for plants (min 0°C)")
    elif res > 40:
        raise Exception(f"{temp_str}°C is too hot for plants (max 40°C)")
    else:
        return (res)


def test_temperature():
    test1 = "25"
    test2 = "abc"
    test3 = "100"
    test4 = "-50"
    print("=== Garden Temperature ===")
    print()
    print(f"Input data is '{test1}'")
    try:
        input_temperature(test1)
        print(f"Temperature is now {test1}°C")
    except Exception as e:
        print(f"Caught input_temperature error: {e}")
    print()
    print(f"Input data is '{test2}'")
    try:
        input_temperature(test2)
        print(f"Temperature is now {test2}°C")
    except Exception as e:
        print(f"Caught input_temperature error: {e}")
    print()
    print(f"Input data is '{test3}'")
    try:
        input_temperature(test3)
        print(f"Temperature is now {test3}°C")
    except Exception as e:
        print(f"Caught input_temperature error: {e}")
    print()
    print(f"Input data is '{test4}'")
    try:
        input_temperature(test4)
        print(f"Temperature is now {test4}°C")
    except Exception as e:
        print(f"Caught input_temperature error: {e}")
    print()
    print("Hey look the code's still running!")


if __name__ == "__main__":
    test_temperature()
