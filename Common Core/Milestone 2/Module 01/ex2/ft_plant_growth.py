class Plant:
    def __init__(self, name: str, height: float, age: int):
        self.name = name
        self.height = height
        self.a = age

    def show(self):
        print(f"{self.name.capitalize()}: {self.height}cm, {self.a} days old")

    def grow(self):
        self.height += 1.3
        self.height = round(self.height, 1)

    def age(self):
        self.a += 1


def ft_plant_growth():
    p = Plant("Rose", 25, 17)
    days = 0
    height_start = p.height
    print("=== Garden Plant Growth ===")
    p.show()
    for days in range(1, 7):
        print(f"=== Day {days} ===")
        p.grow()
        p.age()
        p.show()
    print(f"Growth this week: {round(p.height - height_start, 1)}cm")


if __name__ == "__main__":
    ft_plant_growth()
