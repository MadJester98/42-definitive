from ex0 import CreatureFactory, Flamefactory, Waterfactory


def factory_test(factory: CreatureFactory) -> None:
    try:
        c1 = factory.create_base()
        print(c1.describe())
        print(c1.attack())
    except Exception:
        print("No create_base")
    print()
    try:
        c2 = factory.create_evolved()
        print(c2.describe())
        print(c2.attack())
    except Exception:
        print("no create_evolved")


def battle_test(f1: CreatureFactory, f2: CreatureFactory):
    c1 = f1.create_base()
    c2 = f2.create_base()
    print(c1.describe())
    print(" vs.")
    print(c2.describe())
    print(" Fight!")
    print(c1.attack())
    print(c2.attack())


if __name__ == "__main__":
    f1 = Flamefactory()
    f2 = Waterfactory()
    print("Testing factory")
    factory_test(f1)
    print("Testing factory")
    factory_test(f2)
    print()

    print("Testing battle")
    battle_test(f1, f2)
