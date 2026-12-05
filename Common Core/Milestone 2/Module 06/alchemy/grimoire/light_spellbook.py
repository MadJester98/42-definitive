from alchemy.grimoire.light_validator import validate_ingredients


def light_spell_allowed_ingredients():
    return ["earth", "air", "fire", "water"]


def light_spell_record(spell_name: str, ingredients: str):
    validation = validate_ingredients(ingredients)
    if validation == "VALID":
        return f"Spell recorded: {spell_name}"
    else:
        return f"Spell rejected: {spell_name}"
