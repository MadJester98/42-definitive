def whisper_cipher(text: str, shift: int) -> str:
    res = []

    for c in text:
        if c.isalpha():
            offset = ord("A") if c.isupper() else ord("a")
            shifted = chr((ord(c) - offset + shift) % 26 + offset)
            res.append(shifted)
        else:
            res.append(c)

    return "".join(res)


if __name__ == "__main__":
    print(whisper_cipher("hello", 3))
    print(whisper_cipher("Hello World!", 1))
    print(whisper_cipher("xyz", 3))
    print(whisper_cipher("ABC123def", 5))
    print(whisper_cipher("", 10))
    print(whisper_cipher("abc", -3))
