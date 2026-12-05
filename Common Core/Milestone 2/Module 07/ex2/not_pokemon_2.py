from ex0.not_pokemon import Creature
from ex1.not_pokemon_1 import HealCapability, TransformCapability
from abc import ABC, abstractmethod


class NormalError(Exception):
    def __init__(self, msg):
        self.msg = msg


class AggressiveError(Exception):
    def __init__(self, msg):
        self.msg = msg


class DefensiveError(Exception):
    def __init__(self, msg):
        self.msg = msg


class BattleStrategy(ABC):
    @abstractmethod
    def act(self, c: Creature):
        pass

    @abstractmethod
    def is_valid(self, c: Creature):
        pass


class NormalStrategy(BattleStrategy):
    def act(self, c: Creature):
        try:
            print(c.attack())
        except Exception:
            raise NormalError(f"'{c.name}' is not a creature")

    def is_valid(self, c: Creature):
        try:
            c.attack()
        except Exception:
            return False
        else:
            return True


class AggressiveStrategy(BattleStrategy):
    def act(self, c):
        try:
            print(c.transform())
            print(c.attack())
            print(c.revert())
        except Exception:
            raise AggressiveError(f"Invalid Creature '{c.name}' "
                                  f"for this aggressive strategy")

    def is_valid(self, c: Creature):
        return isinstance(c, TransformCapability)


class DefensiveStrategy(BattleStrategy):
    def act(self, c):
        try:
            print(c.attack())
            print(c.heal())
        except Exception:
            raise DefensiveError(f"Invalid Creature '{c.name}' "
                                 f"for this defensive strategy")

    def is_valid(self, c: Creature):
        return isinstance(c, HealCapability)
