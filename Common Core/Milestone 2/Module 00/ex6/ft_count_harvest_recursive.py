def ft_count_harvest_recursive():
    x = 1

    def ft_recursion(x):
        if x == n + 1:
            print("Harvest time!")
        else:
            print("Day", x)
            ft_recursion(x + 1)
    n = int(input("Days until harvest: "))
    ft_recursion(x)


ft_count_harvest_recursive()
