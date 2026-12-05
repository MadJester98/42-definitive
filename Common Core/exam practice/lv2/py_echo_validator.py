def echo_validator(text: str) -> bool:
    if len(text) < 1:
        return False
    txt = text.casefold()
    temp = ''
    for x in txt:
        if x != " ":
            temp = temp + x
    txt = temp

    res = ''
    for x in range(len(txt) - 1, -1, -1):
        res = res + txt[x]
    if txt == res:
        return True
    return False


if __name__ == "__main__":
    print(echo_validator("racecar"))
    print(echo_validator("A man a plan a canal Panama"))
    print(echo_validator("race a car"))
    print(echo_validator("Was it a car or a cat I saw"))
    print(echo_validator("hello"))
    print(echo_validator("Madam Im Adam"))
    print(echo_validator(""))
