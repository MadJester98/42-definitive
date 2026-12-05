from alchemy import grimoire


if __name__ == "__main__":
    spell = grimoire.light_spell_record("Fantasy", "earth")
    print("Using grimoire module directly")
    print(f"Testing record light spell: {spell}")
