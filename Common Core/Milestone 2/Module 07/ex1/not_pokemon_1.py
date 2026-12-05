from ex0.not_pokemon import Creature, CreatureFactory
from abc import ABC, abstractmethod


class HealCapability(ABC):
    @abstractmethod
    def heal(self):
        pass


class TransformCapability(ABC):
    @abstractmethod
    def transform(self):
        pass

    @abstractmethod
    def revert(self):
        pass


class Sproutling(Creature, HealCapability):
    def __init__(self):
        self.name = "Sproutling"
        self.type = "Grass"

    def heal(self):
        return f"{self.name} heals itself for a small amount!"

    def attack(self):
        return f"{self.name} uses Vine Whip!"


class Bloomelle(Creature, HealCapability):
    def __init__(self):
        self.name = "Bloomelle"
        self.type = "Grass/Fairy"

    def heal(self):
        return f"{self.name} heals itself and allies for a large amount!"

    def attack(self):
        return f"{self.name} uses Petal Dance!"


class Shiftling(Creature, TransformCapability):
    def __init__(self):
        self.name = "Shiftling"
        self.type = "Normal"
        self.tansformed = False

    def transform(self):
        self.tansformed = True
        return f"{self.name} shifts into a sharper form!"

    def revert(self):
        self.tansformed = False
        return f"{self.name} returns to normal."

    def attack(self):
        if self.tansformed is False:
            return f"{self.name} attacks normally"
        else:
            return f"{self.name} performs a boosted attack!"


class Morphagon(Creature, TransformCapability):
    def __init__(self):
        self.name = "Morphagon"
        self.type = "Normal/Dragon"
        self.tansformed = False

    def transform(self):
        self.tansformed = True
        return f"{self.name} morphs into a dragonic battle form!"

    def revert(self):
        self.tansformed = False
        return f"{self.name} stabilizes its form."

    def attack(self):
        if self.tansformed is False:
            return f"{self.name} attacks normally"
        else:
            return f"{self.name} unleashes a devastating strike!"


class HealingCreatureFactory(CreatureFactory):
    def create_base(self):
        return Sproutling()

    def create_evolved(self):
        return Bloomelle()


class TransformCreatureFactory(CreatureFactory):
    def create_base(self):
        return Shiftling()

    def create_evolved(self):
        return Morphagon()
