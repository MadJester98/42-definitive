def hidenp(small: str, big: str) -> bool:
    if small == "":
        return True
    j = 0
    for i in range(0, len(big)):
        if big[i] == small[j]:
            j += 1
        if j == len(small):
            return True
    return False


if __name__ == "__main__":
    print(hidenp("abc", "a1b2c3"))
    print(hidenp("ace", "abcde"))
    print(hidenp("aec", "abcde"))
    print(hidenp("", "abc"))
    print(hidenp("abc", "ab"))
    print(hidenp("aaaa", "aaa"))
    print(hidenp("sing", "subsequence testing"))
