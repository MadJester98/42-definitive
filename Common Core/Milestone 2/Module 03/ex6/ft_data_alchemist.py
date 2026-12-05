#!/usr/bin/python3
import random


players = ["Alex", "fede", "nicco", "Franci",
           "Ricky", "lore", "margarit", "Giulia",
           "Cami", "chiara"]


def cap_plays():
    return [x.capitalize() for x in players]


def cap_list():
    return [x for x in players if x == x.capitalize()]


def gib_pts(playdict: list):
    return {k: random.randint(0, 1000) for k in playdict}


def high_scores(playdict: dict, ave: float):
    return {k: score for (k, score) in playdict.items() if score > ave}


def data_alchemist():
    print("=== Game Data Alchemist ===")
    print()
    print(f"Initial list of players: {players}")
    print()
    print(f"New list with all names capitalized: {cap_plays()}")
    print()
    capped_list = cap_plays()
    print(f"New list of capitalized names only: {cap_list()}")
    print()
    dict_w_pts = gib_pts(capped_list)
    print(f"Score dict: {dict_w_pts}")
    print()
    scores = list(dict_w_pts.values())
    average = round(sum(scores) / len(scores), 1)
    print(f"Score average is {average}")
    print(f"High scores: {high_scores(dict_w_pts, average)}")


if __name__ == "__main__":
    data_alchemist()
