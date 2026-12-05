def ft_seed_inventory(seed_type: str, quantity: int, unit: str):
    seeds = seed_type.capitalize()
    if unit == "packets":
        print(seeds, "seeds:", quantity, "packets available")
    elif unit == "grams":
        print(seeds, "seeds:", quantity, "grams total")
    elif unit == "area":
        print(seeds, "seeds: covers", quantity, "square meters")
    else:
        print("Unknown unit type")


ft_seed_inventory("Lettuce", 15, "area")
