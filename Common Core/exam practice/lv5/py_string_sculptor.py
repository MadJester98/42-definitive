def string_sculptor(text: str) -> str:
    new_word = 0
    alternator = 0
    res = ""

    for c in text:
        if c == " ":
            if new_word == 1:
                new_word == 0
                res += c
        elif c.isalpha():
            if new_word == 0:
                new_word = 1
                alternator = 0
                res += c.lower()
            else:
                if alternator == 0:
                    res += c.upper()
                    alternator = 1
                elif alternator == 1:
                    res += c.lower()
                    alternator = 0
        else:
            res += c

    return res


if __name__ == "__main__":
    print(string_sculptor("hello"))
    print(string_sculptor("Hello World"))
    print(string_sculptor("abc123def"))
    print(string_sculptor("Python3.9!"))
    print(string_sculptor(""))
