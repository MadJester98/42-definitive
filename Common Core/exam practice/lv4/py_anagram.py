def anagram(s1: str, s2: str) -> bool:
    str1 = ""
    str2 = ""
    for c in s1:
        if c != " ":
            str1 += c
    for c in s2:
        if c != " ":
            str2 += c
    return sorted(str1.casefold()) == sorted(str2.casefold())


if __name__ == "__main__":
    print(anagram("listen", "silent"))
    print(anagram("Triangle", "Integral"))
    print(anagram("Dormitory", "Dirty Room"))
    print(anagram("hello", "world"))
    print(anagram("", ""))
    print(anagram("abc", "abcc"))
