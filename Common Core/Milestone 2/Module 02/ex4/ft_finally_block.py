#!/usr/bin/python3

class GardenError(Exception):
    def __init__(self, message: str = "Something went wrong"):
        self.message = message
        super().__init__(self.message)


class PlantError(GardenError):
    def __init__(self):
        self.message = "Invalid plant name to water"
        super().__init__(self.message)


def water_plant(plant_name: str):
    temp = plant_name.capitalize()
    if temp == plant_name:
        return
    else:
        raise PlantError


def test_watering_system():
    plants = ["Oak", "Buttercup", "Carrot"]
    print("=== Garden Watering System ===")
    print()
    print("Testing valid plants...")
    print("Opening watering system")
    try:
        for x in plants:
            water_plant(x)
            print(f"Watering {x}: [OK]")
    except PlantError as e:
        print(f"Caught PlantError: {e}: {x}")
        print(".. ending tests and returning to main")
    finally:
        print("Closing watering system")
    print()
    plants2 = ["Oak", "buttercup", "Carrot"]
    print("Testing invalid plants...")
    print("Opening watering system")
    try:
        for x in plants2:
            water_plant(x)
            print(f"Watering {x}: [OK]")
    except PlantError as e:
        print(f"Caught PlantError: {e}: {x}")
        print(".. ending tests and returning to main")
    finally:
        print("Closing watering system")
    print()
    print("See? closing always happens, the code keeps running")


if __name__ == "__main__":
    test_watering_system()
