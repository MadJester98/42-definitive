from collections.abc import Callable


def heal(target: str, power: int) -> str:
    return f"Heal restores {target} for {power} HP"


def fireball(target: str, power: int) -> str:
    return f"A fireball strikes the {target} for {power} damage!"


def poison(target: str, power: int) -> str:
    return (f"The {target} is now poisoned! "
            f"It'll take {power} damage every minute")


def is_powerful(target: str, power: int) -> bool:
    if power > 5 and target is not None:
        return True
    return False


def spell_combiner(spell1: Callable, spell2: Callable) -> Callable:
    return lambda target, power: (
        spell1(target, power), spell2(target, power)
    )


def power_amplifier(base_spell: Callable, multiplier: int) -> Callable:
    return lambda target, power: base_spell(target, power * multiplier)


def conditional_caster(condition: Callable, spell: Callable) -> Callable:
    return lambda target, power: (
        "Spell fizzled!" if condition(target, power) is False
        else spell(target, power)
    )


def spell_sequence(spells: list[Callable]) -> Callable:
    return lambda target, power: [(spell(target, power)) for spell in spells]


if __name__ == "__main__":
    print("Testing spell combiner...")
    combined_spell = spell_combiner(fireball, poison)
    if callable(combined_spell):
        print("Combined spell result: ", end="")
        print(combined_spell("Dragon", 5))
    print()

    print("Testing power amplifier...")
    msg = fireball("Dragon", 12)
    print(f"Original spell: {msg}")
    amplified = power_amplifier(fireball, 5)
    msg2 = amplified("Dragon", 12)
    print(f"Amplified: {msg2}\n")

    print("Testing conditional caster...")
    print("Spell will only cast if power is at least 6")
    condition = conditional_caster(is_powerful, fireball)
    print("Casting weak spell: ", end="")
    print(condition("Dragon", 5))
    print("Casting powerful spell: ", end="")
    print(condition("Dragon", 12))
    print()

    print("Testing spell sequence...")
    spell_list = [fireball, heal, poison]
    combo = spell_sequence(spell_list)
    print(combo("Dragon", 12))
