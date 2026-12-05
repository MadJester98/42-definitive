#!/usr/bin/python3
import random


def gen_player_achievement():
    achievements = {"Welcome to the show!", "Break a leg!", "Intermission",
                    "Curtains!", "Encore!", "Epilogue", "Two Hats",
                    "Kinda sus...", "Jackpot!", "Here's some change",
                    "Armory", "Behind the scenes", "No thanks!"}

    players = {"Alex": "set1",
               "Fede": "set2",
               "Nicco": "set3",
               "Franci": "set4"}

    common = set()
    unique = set()

    for x in players:
        setemp = set()
        for y in (achievements):
            chance = random.randrange(1, 100)
            if chance < 42:
                setemp.add(y)
        players[x] = setemp

    distinct = (players["Alex"] | players["Fede"]
                | players["Nicco"] | players["Franci"])

    for x in achievements:
        count = 0
        for y in players:
            if x in players[y]:
                count += 1
        if count == 1:
            unique.add(x)
        if count == 4:
            common.add(x)

    print("=== Achievement Tracker System ===")
    print()
    for x, y in players.items():
        print(f"> Player {x}: {y}")
    print()
    print(f"All distinct achievements: {distinct}")
    print()
    print(f"Common achievements: {common}")
    print()
    for x in players:
        print(f"Only {x} has: {unique & players[x]}")
    print()
    for x in players:
        missingset = achievements - players[x]
        print(f"{x} is missing: {missingset}")


if __name__ == "__main__":
    gen_player_achievement()
