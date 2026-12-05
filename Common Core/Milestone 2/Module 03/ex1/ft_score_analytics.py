#!/usr/bin/python3
import sys


def score_analytics(input: list):
    res = []
    print("=== Player Score Analytics ===")
    for x in range(1, len(input)):
        try:
            new_score = int(input[x])
            res.append(new_score)
        except Exception:
            print(f"Invalid parameter: '{input[x]}'")
    if len(res) == 0:
        print("No scores provided. Usage: ", end="")
        print("python3 ft_score_analytics.py <score1> <score2> . . .")
    else:
        print(f"Total players: {len(res)}")
        print(f"Total score: {sum(res)}")
        print(f"Average score: {sum(res) / len(res)}")
        print(f"Top score: {max(res)}")
        print(f"Lowest score: {min(res)}")
        print(f"Score range: {max(res) - min(res)}")
    print()


if __name__ == "__main__":
    score_analytics(sys.argv)
