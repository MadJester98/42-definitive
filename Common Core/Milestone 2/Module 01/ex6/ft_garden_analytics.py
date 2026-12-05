#!/usr/bin/python3

class Plant:
    class Stats:
        def __init__(self):
            self.__agecount = 0
            self.__showcount = 0
            self.__growcount = 0
            self.__shadecount = 0

        def plus_show(self):
            self.__showcount += 1

        def plus_age(self):
            self.__agecount += 1

        def plus_grow(self):
            self.__growcount += 1

        def plus_shade(self):
            self.__shadecount += 1

        def get_show(self):
            return (self.__showcount)

        def get_n_age(self):
            return (self.__agecount)

        def get_grow(self):
            return (self.__growcount)

        def get_shade(self):
            return (self.__shadecount)

    def __init__(self, name: str, height: float, age: int):
        self.name = "None"
        self.__height = 0.0
        self.__a = 0
        self.stats = self.Stats()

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
        self.stats.plus_show()

    def grow(self):
        self.__height += 1.3
        self.__height = round(self.__height, 1)
        self.stats.plus_grow()

    def age(self):
        self.__a += 1
        self.stats.plus_age()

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

    @classmethod
    def make(cls):
        return cls("Unknown plant", 0.0, 0)

    @staticmethod
    def is_old(a: int):
        return a > 365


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
        self.stats.plus_shade()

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


class Seed(Flower):
    def __init__(self, name: str, height: float, age: int,
                 color: str, blom: bool, seeds: int):
        super().__init__(name, height, age, color, blom)
        self.__seeds = seeds

    def show(self):
        super().show()
        print(f"Seeds: {self.__seeds}")

    def bloom(self):
        super().bloom()
        self.__seeds += 42


def print_stats(plant: Plant, is_tree: bool):
    print(f"Stats: {plant.stats.get_grow()} grow, "
          f"{plant.stats.get_n_age()} age, {plant.stats.get_show()} show")
    if is_tree is True:
        print(f"{plant.stats.get_shade()} shade")


if __name__ == "__main__":
    flowey = Flower("Buttercup", 25, 30, "yellow", False)
    oaktapus = Tree("oak", 200, 400, 10)
    breloom = Seed("Tulip", 40, 67, "Red", False, 7)
    imposter = Plant.make()

    print("=== Garden statistics ===")
    print("=== Check year-old")
    print(f"Is 30 days more than a year? -> {flowey.is_old(flowey.get_age())}")
    print(f"Is 400 days more than a year? -> "
          f"{oaktapus.is_old(oaktapus.get_age())}")
    print()

    print("=== Flower")
    flowey.show()
    print("asking the flower to grow and bloom...")
    flowey.grow()
    flowey.grow()
    flowey.age()
    flowey.age()
    flowey.age()
    flowey.bloom()
    flowey.show()
    print_stats(flowey, False)
    print()

    print("=== Tree")
    oaktapus.show()
    print("asking the tree to produce shade...")
    oaktapus.produce_shade()
    print_stats(oaktapus, True)
    print()

    print("=== Seed")
    breloom.show()
    print("making the tulip grow and bloom")
    breloom.grow()
    breloom.bloom()
    breloom.show()
    print_stats(breloom, False)
    print()

    print("=== Anonymous")
    imposter.show()
    print_stats(imposter, False)
