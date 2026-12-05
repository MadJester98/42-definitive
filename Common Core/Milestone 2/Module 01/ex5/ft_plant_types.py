class Plant:
    def __init__(self, name: str, height: float, age: int):
        self.name = "None"
        self.__height = 0.0
        self.__a = 0

        if name is None:
            print("The plant has not been given a name")
        else:
            self.name = name

        if height < 0:
            print("Error: invalid height")
        else:
            self.__height = round(height, 1)

        if age < 0:
            print("Error: invalid age")
        else:
            self.__a = age

    def show(self):
        print(f"{self.name.capitalize()}: "
              f"{self.__height}cm, {self.__a} days old")

    def grow(self):
        self.__height += 1.3
        self.__height = round(self.__height, 1)

    def age(self):
        self.__a += 1

    def set_height(self, new_h: float):
        if new_h > 0:
            self.__height = new_h
            print(f"Height updated: {self.__height}cm")
        else:
            print("E che e', cresce sotto terra?")

    def set_age(self, new_a: int):
        if new_a > 0:
            self.__a = new_a
            print(f"Age updated: {self.__a} days")
        else:
            print("Non credo la pianta possa tornare indietro nel tempo")

    def get_height(self):
        return (self.__height)

    def get_age(self):
        return (self.__a)


class Flower(Plant):
    def __init__(self, name: str, height: float, age: int,
                 color: str, blom: bool):
        super().__init__(name, height, age)
        self.__color = color
        self.__blom = blom

    def bloom(self):
        if self.__blom is False:
            self.__blom = True

    def show(self):
        super().show()
        print(f"Color: {self.__color}")
        if self.__blom is True:
            print(f"{self.name.capitalize()} is blooming beautifully!")
        else:
            print(f"{self.name.capitalize()} has not bloomed yet")

    def get_color(self):
        return (self.__color)

    def set_color(self, new_c: str):
        if new_c is None:
            print("Non hai messo nulla")
        else:
            self.__color = new_c
            print(f"Color updated: {self.__color}")


class Tree(Plant):
    def __init__(self, name: str, height: float,
                 age: int, trunk_diameter: float):
        super().__init__(name, height, age)
        self.__trunk_diameter = trunk_diameter

    def produce_shade(self):
        print(f"Tree {self.name.capitalize()} now produces a shade "
              f"{self.get_height()}cm long and {self.__trunk_diameter}cm wide")

    def show(self):
        super().show()
        print(f"Trunk diameter: {self.__trunk_diameter}")

    def get_diameter(self):
        return (self.__trunk_diameter)

    def set_diameter(self, new_d):
        if new_d <= 0:
            print("Non credo che sia possibile fra")
        else:
            self.__trunk_diameter = new_d
            print(f"Trunk diameter updated: {self.__trunk_diameter}")


class Vegetable(Plant):
    def __init__(self, name: str, height: float, age: int,
                 harvest_season: str, nutritional_value: int):
        super().__init__(name, height, age)
        self.__nutritional_value = nutritional_value
        self.__harvest_season = harvest_season

    def grow(self):
        super().grow()
        self.__nutritional_value += 1

    def show(self):
        super().show()
        print(f"Harvest season: {self.__harvest_season.capitalize()}")
        print(f"Nutritional value: {self.__nutritional_value}")

    def get_value(self):
        return (self.__nutritional_value)

    def get_month(self):
        return (self.__harvest_season)

    def set_month(self, new_m):
        if new_m is None:
            print("Non hai messo un valore")
        else:
            self.__harvest_season = new_m
            print(f"Harvest season updated: {self.__harvest_season}")


if __name__ == "__main__":
    flowey = Flower("Buttercup", 25, 17, "yellow", False)
    oaktapus = Tree("oak", 200, 365, 10)
    veggietales = Vegetable("Tomato", 12, 25, "August", 0)

    print("=== Garden Plant Types ===")
    print("=== Flower")
    flowey.show()
    print("asking the flower to bloom...")
    flowey.bloom()
    flowey.show()
    print()

    print("=== Tree")
    oaktapus.show()
    print("asking the tree to produce shade...")
    oaktapus.produce_shade()
    print()

    print("=== Vegetable")
    veggietales.show()
    print("making the veggie grow for 20 days")
    for x in range(20):
        veggietales.grow()
        veggietales.age()
    veggietales.show()
