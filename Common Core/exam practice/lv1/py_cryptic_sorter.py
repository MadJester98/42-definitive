def cryptic_sorter(strings: list[str]) -> list[str]:
    if len(strings) <= 1:
        return strings

    while True:
        did_sort = False
        for x in range(0, len(strings) - 1):
            if len(strings[x]) > len(strings[x+1]):
                strings[x], strings[x+1] = strings[x + 1], strings[x]
                did_sort = True

        if did_sort is False:
            break

    while True:
        did_sort = False
        for x in range(0, len(strings) - 1):
            if len(strings[x]) == len(strings[x+1]):
                if strings[x].lower() > strings[x+1].lower():
                    strings[x], strings[x+1] = strings[x + 1], strings[x]
                    did_sort = True

        if did_sort is False:
            break

    while True:
        did_sort = False
        for x in range(0, len(strings) - 1):
            if len(strings[x]) == len(strings[x+1]):
                if strings[x].upper() == strings[x+1].upper():
                    w1 = strings[x].casefold()
                    w2 = strings[x+1].casefold()
                    count_1 = w1.count("a") + w1.count("e") + w1.count("i") + w1.count("o") + w1.count("u")
                    count_2 = w2.count("a") + w2.count("e") + w2.count("i") + w2.count("o") + w2.count("u")
                    if count_1 > count_2:
                        strings[x], strings[x+1] = strings[x + 1], strings[x]
                        did_sort = True

        if did_sort is False:
            break

    return strings


if __name__ == "__main__":
    print(cryptic_sorter(["apple", "cat", "banana", "dog", "elephant"]))
    print(cryptic_sorter(["aaa", "bbb", "AAA", "BBB"]))
    print(cryptic_sorter(["hello", "world", "hi", "test"]))
    print(cryptic_sorter([]))
    print(cryptic_sorter([""]))
