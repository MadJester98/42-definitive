from typing import Any
from collections.abc import Callable
from functools import reduce, partial, lru_cache, singledispatch
from operator import add, mul


def enchanter(power: int, element: str, target: str) -> str:
    return f"The {target} was hit with a {element} attack of {power} power"


def spell_reducer(spells: list[int], operation: str) -> int:
    if len(spells) == 0:
        return 0
    res = 0
    match operation:
        case "add":
            res = reduce(lambda a, b: add(a, b), spells)
        case "mul":
            res = reduce(lambda a, b: mul(a, b), spells)
        case "max":
            res = max(spells)
        case "min":
            res = min(spells)
        case _:
            raise Exception("Invalid operation")
    return res


def partial_enchanter(base_enchantment: Callable) -> dict[str, Callable]:
    fire = partial(base_enchantment, 50, "fire")
    water = partial(base_enchantment, 50, "water")
    ice = partial(base_enchantment, 50, "ice")
    return {"Fire": fire, "Water": water, "Ice": ice}


@lru_cache(maxsize=128)
def memoized_fibonacci(n: int) -> int:
    res = 1
    if n < 0:
        raise Exception("Index must be greater than 0")
    if n < 2:
        return n
    res = memoized_fibonacci(n - 1) + memoized_fibonacci(n - 2)
    return res


def spell_dispatcher() -> Callable[[Any], str]:
    @singledispatch
    def function(x) -> str:
        return "Unknown spell type"

    @function.register(int)
    def _(x) -> str:
        return f"Damage spell: {x}"

    @function.register(str)
    def _(x) -> str:
        return f"Echantment: {x}"

    @function.register(list)
    def _(x) -> str:
        return f"Multicast: {len(x)} spells"
    return function


if __name__ == "__main__":
    try:
        print("Testing spell reducer...")
        spells = [4, 5, 6, 8, 9]
        print(f"List of spell powers: {spells}")
        print(f"Sum: {spell_reducer(spells, 'add')}")
        print(f"Product: {spell_reducer(spells, 'mul')}")
        print(f"Max: {spell_reducer(spells, 'max')}")
        print(f"Min: {spell_reducer(spells, 'min')}")
        print()

        print("Testing partial enchanter...")
        partials = partial_enchanter(enchanter)
        print(f"Enchanter 1: {partials['Fire']('Goblin')}")
        print(f"Enchanter 2: {partials['Water']('Witch')}")
        print(f"Enchanter 3: {partials['Ice']('Demon')}")
        print()

        print("Testing memoized fibonacci...")
        print(f"Fibonacci number 0: {memoized_fibonacci(0)}")
        print(f"Fibonacci number 1: {memoized_fibonacci(1)}")
        print(f"Fibonacci number 10: {memoized_fibonacci(10)}")
        print(f"Fibonacci number 15: {memoized_fibonacci(15)}")
        print(memoized_fibonacci.cache_info())
        print()

        print("Testing spell dispatcher...")
        dispatcher = spell_dispatcher()
        print(dispatcher(42))
        print(dispatcher("Fireball"))
        print(dispatcher([0, 1, 2]))
        print(dispatcher({"ciao": 20}))
    except Exception as e:
        print(f"Got error: {e}")
