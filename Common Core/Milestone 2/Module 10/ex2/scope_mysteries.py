from collections.abc import Callable


def mage_counter() -> Callable:
    count = 0

    def counter() -> int:
        nonlocal count
        count += 1
        return count
    return counter


def spell_accumulator(initial_power: int) -> Callable:
    power = initial_power

    def accumulator(num: int) -> int:
        nonlocal power
        power += num
        return power
    return accumulator


def enchantment_factory(enchantment_type: str) -> Callable:
    return lambda item: enchantment_type + " " + item


def memory_vault() -> dict[str, Callable]:
    vault = {}

    return {
        "store": lambda key, value: vault.update({key: value}),
        "recall": lambda key: vault.get(key, "Memory not found")
        }


if __name__ == "__main__":
    print("Testing mage counter...")
    mage_a = mage_counter()
    mage_b = mage_counter()
    for i in range(3):
        print(f"Counter A: {mage_a()}")
    print()
    for i in range(2):
        print(f"Counter B: {mage_b()}")
    print()
    print(f"Counter A: {mage_a()}")
    print(f"Counter B: {mage_b()}")
    print()

    print("Testing spell accumulator...")
    accumulator_a = spell_accumulator(20)
    accumulator_b = spell_accumulator(50)
    print(f"Base 100, add 20: {accumulator_a(100)}")
    print(f"Base 100, add 50: {accumulator_b(100)}")
    print()

    print("Testing enchantment factory...")
    give_fire = enchantment_factory("Flaming")
    give_ice = enchantment_factory("Frozen")
    print("Enchanting 'Sword' with fire and ice")
    print(give_fire("Sword"))
    print(give_ice("Sword"))
    print()

    print("Testing memory vault...")
    vault1 = memory_vault()
    vault2 = memory_vault()

    print("Storing a 'secret' value 42:")
    vault1["store"]("secret", 42)
    print("Recalling the 'secret' value: ", end="")
    print(vault1["recall"]("secret"))
    print("Recalling an 'unknown' value who isn't inside the vault:")
    print(vault1["recall"]("Unknown"))
    print("Recalling 'secret' in a second empty vault")
    print(vault2["recall"]("secret"))
