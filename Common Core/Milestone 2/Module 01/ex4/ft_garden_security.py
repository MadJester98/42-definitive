class Plant:
    def __init__(self, name: str, height: float, age: int):
        self.name = "None"
        self.__height = 0.0
        self.__a = 0

        if name is None:
            print("The plant has not been given a name")
        else:
            self.name = name

        if height < 0:
            print("Error: invalid height")
        else:
            self.__height = round(height, 1)

        if age < 0:
            print("Error: invalid age")
        else:
            self.__a = age

    def show(self):
        print(f"{self.name.capitalize()}: "
              f"{self.__height}cm, {self.__a} days old")

    def grow(self):
        self.__height += 1.3
        self.__height = round(self.__height, 1)

    def age(self):
        self.__a += 1

    def set_height(self, new_h: float):
        if new_h > 0:
            self.__height = new_h
            print(f"Height updated: {self.__height}cm")
        else:
            print("E che e', cresce sotto terra?")

    def set_age(self, new_a: int):
        if new_a > 0:
            self.__a = new_a
            print(f"Age updated: {self.__a} days")
        else:
            print("Non credo la pianta possa tornare indietro nel tempo")

    def get_height(self):
        return (self.__height)

    def get_age(self):
        return (self.__a)


if __name__ == "__main__":
    p1 = Plant("rose", 25.1, 17)
    print("Plant created: ", end="")
    p1.show()
    print()
    p1.set_height(42.7)
    p1.set_age(28)
    print()
    print("Provando a inserire una altezza negativa (-234567)")
    p1.set_height(-234567)
    print("Provando a inserire una eta' invalida (-1)")
    p1.set_age(-1)
    print()
    print("Current state: ", end="")
    p1.show()
