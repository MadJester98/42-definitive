if __name__ == "__main__":
    print("Access to alchemy/grimoire/dark_spellbook.py directly")
    from alchemy.grimoire import dark_spellbook
    spell = dark_spellbook.dark_spell_record("Fantasy", "earth")
    print(f"Testing record light spell: {spell}")
