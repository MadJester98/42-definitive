def artifact_sorter(artifacts: list[dict]) -> list[dict]:
    res = sorted(artifacts, key=lambda x: x['power'], reverse=True)
    return res


def power_filter(mages: list[dict], min_power: int) -> list[dict]:
    res = list(filter(lambda x: x['power'] > min_power, mages))
    return res


def spell_transformer(spells: list[str]) -> list[str]:
    res = list(map(lambda x: "* " + x + " *", spells))
    return res


def mage_stats(mages: list[dict]) -> dict:
    res = {
        "max_power": max(mages, key=lambda x: x["power"])["power"],
        "min_power": min(mages, key=lambda x: x["power"])["power"],
        "avg_power": round(sum(map(lambda x: x["power"], mages)) /
                           len(mages), 2)
    }
    return res


if __name__ == "__main__":
    artifacts = [{'name': 'Ice Wand', 'power': 94, 'type': 'focus'},
                 {'name': 'Crystal Orb', 'power': 64, 'type': 'weapon'},
                 {'name': 'Water Chalice', 'power': 65, 'type': 'relic'},
                 {'name': 'Wind Cloak', 'power': 79, 'type': 'armor'}]
    mages = [{'name': 'Rowan', 'power': 52, 'element': 'water'},
             {'name': 'River', 'power': 54, 'element': 'fire'},
             {'name': 'Kai', 'power': 76, 'element': 'earth'},
             {'name': 'Riley', 'power': 75, 'element': 'water'},
             {'name': 'Casey', 'power': 69, 'element': 'light'}]
    spells = ['blizzard', 'meteor', 'darkness', 'heal']
    print("=== Artifact Sorter ===\n")
    print("Unsorted artifact list:")
    for art in artifacts:
        print(art)
    print()
    sort_art = artifact_sorter(artifacts)
    print("Sorted artifacts:")
    for art in sort_art:
        print(art)
    print()

    print("=== Power Filter ===\n")
    print("Unfiltered mages:")
    for mage in mages:
        print(mage)
    print()
    filter_mages = power_filter(mages, 60)
    print("Mages with at least 60 power:")
    for mage in filter_mages:
        print(mage)
    print()

    print("=== Spell Transformer ===\n")
    print("Original spells:")
    for spell in spells:
        print(spell)
    print()
    new_spells = spell_transformer(spells)
    print("Transformed spells:")
    for spell in new_spells:
        print(spell)
    print()

    print("=== Mage Statistics ===\n")
    print("Calculating mage stats...")
    mage_statss = mage_stats(mages)
    print("Mage stats:")
    for x, y in mage_statss.items():
        print(f"{x}: {y}")
