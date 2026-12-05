def validate_ingredients(ingredients: str) -> str:
    import alchemy.grimoire.light_spellbook as fratm
    allowed = fratm.light_spell_allowed_ingredients()
    if ingredients in allowed:
        return "VALID"
    else:
        return "INVALID"
