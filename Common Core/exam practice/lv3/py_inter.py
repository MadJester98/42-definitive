def inter(s1: str, s2: str) -> str:
    res = ""
    for c in s1:
        if c in s2 and c not in res:
            res += c
    return res


if __name__ == "__main__":
    print(inter("hello", "world"))
    print(inter("banana", "band"))
    print(inter("abcabc", "bc"))
    print(inter("abc", "xyz"))
    print(inter("", "abc"))
