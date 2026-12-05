from ex0 import Waterfactory, Flamefactory
from ex1 import HealingCreatureFactory, TransformCreatureFactory
import ex2


def tournament(contendants: list[tuple]):
    if len(contendants) <= 0:
        print("Gimme contendants bro")
        return
    elif len(contendants) == 1:
        c = contendants[0][0].create_base()
        print(f"Checking 'is_valid' method: {contendants[0][1].is_valid(c)}")
    else:
        print("*** Tournament ***")
        print(f"{len(contendants)} oponents involved")
        i = 1
        for x in contendants:
            c = x[0].create_base()
            for y in range(len(contendants) - i):
                try:
                    print()
                    c2 = contendants[i + y][0].create_base()
                    print("* Battle *")
                    print(c.describe())
                    print(" vs.")
                    print(c2.describe())
                    print(" Fight!")
                    x[1].act(c)
                    contendants[i + y][1].act(c2)
                except Exception as e:
                    print(f"Battle error, aborting tournament: {e}")
                    return
            if i < len(contendants):
                i += 1
            else:
                return


if __name__ == "__main__":
    flame = Flamefactory()
    water = Waterfactory()
    heal = HealingCreatureFactory()
    trans = TransformCreatureFactory()
    norm = ex2.NormalStrategy()
    aggro = ex2.AggressiveStrategy()
    defs = ex2.DefensiveStrategy()

    print("Testing strategy validation:")
    print("[(Flameling, Normal)]")
    tournament([(flame, norm)])
    print()
    print("[(Aquabub, Aggressive)]")
    tournament([(water, aggro)])
    print()

    print("Tournament 0 (basic)")
    print("[(Flameling, Normal), (Sproutling, Defensive)]")
    tournament([(flame, norm), (heal, defs)])
    print()

    print("Tournament 1 (error)")
    print("[(Flameling, Aggressive), (Sproutling, Defensive)]")
    tournament([(flame, aggro), (heal, defs)])
    print()

    print("Tournament 2 (multiple)")
    batch_2 = [(water, norm), (heal, defs), (trans, aggro)]
    tournament(batch_2)
