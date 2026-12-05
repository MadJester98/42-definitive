def to_ten(number: str, from_base: int) -> int:
    power = len(number) - 1
    res = 0

    for c in number:
        if c.isdigit():
            digit = int(c)
        elif c >= "A" and c <= "Z":
            digit = ord(c) - 55
        else:
            raise Exception
        if digit >= from_base:
            raise Exception
        res += digit * (from_base**power)
        power -= 1

    return res


def ten_to_base(number: int, to_base: int) -> str:
    if to_base == 10:
        return str(number)
    res = ""
    true_res = ""
    num = number

    while num != 0:
        digit = num % to_base
        if digit >= 10 and digit <= 35:
            digit = chr(digit + 55)
        res += str(digit)
        num = num // to_base

    for d in range(len(res) - 1, -1, -1):
        true_res += res[d]

    return true_res


def number_base_converter(number: str, from_base: int, to_base: int) -> str:
    if from_base <= 0 or from_base > 36 or to_base <= 0 or to_base > 36:
        return "ERROR"
    try:
        base_ten = to_ten(number, from_base)
    except Exception:
        return "ERROR"
    return ten_to_base(base_ten, to_base)


if __name__ == "__main__":
    print(number_base_converter("1010", 2, 10))
    print(number_base_converter("FF", 16, 10))
    print(number_base_converter("255", 10, 16))
    print(number_base_converter("123", 10, 2))
    print(number_base_converter("Z", 36, 10))
    print(number_base_converter("35", 10, 36))
    print(number_base_converter("123", 1, 10))
    print(number_base_converter("G", 16, 10))
