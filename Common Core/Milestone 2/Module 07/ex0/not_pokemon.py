from abc import ABC, abstractmethod


class Creature(ABC):
    def __init__(self):
        self.name = ""
        self.type = ""

    @abstractmethod
    def attack(self):
        pass

    def describe(self):
        return f"{self.name} is a {self.type} type creature"


class Flameling(Creature):
    def __init__(self):
        self.name = "Flameling"
        self.type = "Fire"

    def attack(self):
        return f"{self.name} used Ember!"


class Pyrodon(Creature):
    def __init__(self):
        self.name = "Pyrodon"
        self.type = "Fire/Flying"

    def attack(self):
        return f"{self.name} used Flamethrower!"


class Aquabub(Creature):
    def __init__(self):
        self.name = "Aquabub"
        self.type = "Water"

    def attack(self):
        return f"{self.name} used Water Gun!"


class Torragon(Creature):
    def __init__(self):
        self.name = "Torragon"
        self.type = "Water"

    def attack(self):
        return f"{self.name} used Hydro Pump!"


class CreatureFactory(ABC):
    @abstractmethod
    def create_base(self):
        pass

    @abstractmethod
    def create_evolved(self):
        pass


class Flamefactory(CreatureFactory):
    def create_base(self):
        return Flameling()

    def create_evolved(self):
        return Pyrodon()


class Waterfactory(CreatureFactory):
    def create_base(self):
        return Aquabub()

    def create_evolved(self):
        return Torragon()
