def bracket_validator(s: str) -> bool:
    rnd = 0
    cur = 0
    sqr = 0
    last = []

    for x in s:
        if x == "(":
            rnd = rnd + 1
            last.append(x)
        elif x == "[":
            sqr = sqr + 1
            last.append(x)
        elif x == "{":
            cur = cur + 1
            last.append(x)

        elif x == ")":
            if rnd <= 0:
                return False
            elif last[-1] != "(":
                return False
            else:
                rnd = rnd - 1
                last.pop(-1)
        elif x == "]":
            if sqr <= 0:
                return False
            elif last[-1] != "[":
                return False
            else:
                sqr = sqr - 1
                last.pop(-1)
        elif x == "}":
            if cur <= 0:
                return False
            elif last[-1] != "{":
                return False
            else:
                cur = cur - 1
                last.pop(-1)
        else:
            pass

    if rnd != 0 or cur != 0 or sqr != 0:
        return False
    return True


if __name__ == "__main__":
    print(bracket_validator("()"))
    print(bracket_validator("()[]{}"))
    print(bracket_validator("(]"))
    print(bracket_validator("([)]"))
    print(bracket_validator("{[]}"))
    print(bracket_validator("hello(world)"))
    print(bracket_validator("((())"))
    print(bracket_validator(""))
    print(bracket_validator("())("))
    print(bracket_validator(")"))
