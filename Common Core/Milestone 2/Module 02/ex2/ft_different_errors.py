#!/usr/bin/python3

def input_temperature(temp_str: str) -> int:
    res = int(temp_str)
    if res < 0:
        raise Exception(f"{temp_str}°C is too cold for plants (min 0°C)")
    elif res > 40:
        raise Exception(f"{temp_str}°C is too hot for plants (max 40°C)")
    else:
        return (res)


def garden_operations(operation_number: int):
    try:
        if operation_number == 0:
            print("Testing operation 0...")
            input_temperature("abc")
        elif operation_number == 1:
            print("Testing operation 1...")
            return (42 / 0)
        elif operation_number == 2:
            print("Testing operation 2...")
            return (open('non/existent/file'))
        elif operation_number == 3:
            print("Testing operation 3...")
            return ("ciao" + 3)
        elif operation_number == 4:
            print("Testing operation 4...")
            input_temperature("25")
    except ValueError as e:
        print(f"Caught ValueError: {e}")
    except ZeroDivisionError as e:
        print(f"Caught ZeroDivisionError: {e}")
    except FileNotFoundError as e:
        print(f"Caught FileNotFoundError: {e}")
    except TypeError as e:
        print(f"Caught TypeError: {e}")
    else:
        print("Operation completed successfully")


def test_errors():
    print("=== Garden Error Types Demo ===")
    garden_operations(0)
    garden_operations(1)
    garden_operations(2)
    garden_operations(3)
    garden_operations(4)
    print()
    print("hey look the code's still running!")


if __name__ == "__main__":
    test_errors()
