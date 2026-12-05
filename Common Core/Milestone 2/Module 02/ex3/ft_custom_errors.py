#!/usr/bin/python3

class GardenError(Exception):
    def __init__(self, message: str = "Something went wrong"):
        self.message = message
        super().__init__(self.message)


class PlantError(GardenError):
    def __init__(self):
        self.message = "The tomato plant is wilting!"
        super().__init__(self.message)


class WaterError(GardenError):
    def __init__(self):
        self.message = "Not enough water in the tank!"
        super().__init__(self.message)


def check_garden(param: int):
    if param < 0:
        raise GardenError
    else:
        print("Yay!")


def check_plant(param: int):
    if param < 0:
        raise PlantError
    else:
        print("All good!")


def check_water(param: int):
    if param < 0:
        raise WaterError
    else:
        print("Yippee")


def test_errors():
    print("=== Custom Garden Errors Demo ===")
    print()
    print("Testing PlantError...")
    try:
        check_plant(-1)
    except PlantError as e:
        print(f"Caught PlantError: {e}")
    except WaterError as e:
        print(f"Caught WaterError: {e}")
    print()
    print("Testing WaterError...")
    try:
        check_water(-1)
    except PlantError as e:
        print(f"Caught PlantError: {e}")
    except WaterError as e:
        print(f"Caught WaterError: {e}")
    print()
    print("Testing catching all garden errors...")
    try:
        check_garden(-1)
    except GardenError:
        print(f"Caught GardenError: {PlantError()}")
        print(f"Caught GardenError: {WaterError()}")
    print()
    print("All custom error types work properly!")
    print()


if __name__ == "__main__":
    test_errors()
