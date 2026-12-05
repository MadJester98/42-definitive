class Plant:
    def __init__(self, name: str, height: float, age: int):
        self.name = name
        self.height = round(height, 1)
        self.a = age

    def show(self):
        print(f"{self.name.capitalize()}: {self.height}cm, {self.a} days old")

    def grow(self):
        self.height += 1.3
        self.height = round(self.height, 1)

    def age(self):
        self.a += 1


if __name__ == "__main__":
    print("=== Plant Factory Output ===")
    p1 = Plant("Rose", 25, 17)
    p2 = Plant("Oak", 200, 365)
    p3 = Plant("cactus", 5, 90)
    p4 = Plant("sunflower", 80, 45)
    p5 = Plant("Fern", 15, 120)
    print("Created: ", end="")
    p1.show()
    print("Created: ", end="")
    p2.show()
    print("Created: ", end="")
    p3.show()
    print("Created: ", end="")
    p4.show()
    print("Created: ", end="")
    p5.show()
