#!/usr/bin/python3
import random
import typing

players = ["Alex", "Fede", "Nicco", "Franci",
           "Ricky", "Lore", "Margarit", "Giulia",
           "Cami", "Chiara"]

actions = ["run", "eat", "sleep", "move", "swim",
           "dig", "attack", "block", "craft", "cast"]


def gen_event() -> typing.Generator:
    while True:
        name = random.choice(players)
        move = random.choice(actions)
        yield (name, move)


def consume_event(lst: list) -> typing.Generator:
    while lst:
        yield lst.pop(random.randrange(len(lst)))


def data_stream():
    print("=== Game Data Stream Processor ===")
    g = gen_event()
    for i in range(1000):
        player, action = next(g)
        print(f"Event {i}: Player {player} did action {action}")
    print()
    lst = []
    for _ in range(10):
        tpl = next(g)
        lst.append(tpl)
    print(f"Built list of 10 events: {lst}")
    consume_ev = consume_event(lst)
    for e in consume_ev:
        print(f"> Got event from list: {e}")
        print(f"> Remains in list: {lst}\n")


if __name__ == "__main__":
    data_stream()
