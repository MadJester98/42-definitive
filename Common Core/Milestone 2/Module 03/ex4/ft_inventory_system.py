#!/usr/bin/python3
import sys


class ParamError(Exception):
    pass


class DupError(Exception):
    pass


class NegError(Exception):
    pass


def inventory_system(input: list):
    if len(input) <= 1:
        print("Brother I need parameters (formatted like this: "
              "<item1>:<quantity> <item2>:<quantity> ...)")
        return
    inventory = dict()
    input.pop(0)
    for x in input:
        try:
            new_item = x.split(":")
            if len(new_item) != 2:
                raise ParamError
            if new_item[0] in inventory:
                raise DupError
            new_item[1] = int(new_item[1])
            if new_item[1] <= 0:
                raise NegError
            inventory[new_item[0]] = new_item[1]
        except ParamError:
            print(f"Error - invalid parameter '{x}'")
        except ValueError as e:
            print(f"Quality error for 'key': {e}")
        except DupError:
            print(f"Reduntant item '{new_item[0]}' - discarding")
        except NegError:
            print(f"Invalid item {new_item[0]}: quantity must be at least 1")
    if len(inventory) <= 0:
        print("None of the given parameters were valid; inventory is empty.")
        print("Parameters must be formatted like: ", end="")
        print("<item1>:<quantity> <item2>:<quantity> ...")
        return
    print(f"Got inventory: {inventory}")
    mykeys = list(inventory.keys())
    myprecious = list(inventory.values())
    print(f"Item list: {mykeys}")
    print(f"Total quantity of the {len(mykeys)} items: {sum(myprecious)}")
    for x in inventory:
        percentage = 100 * inventory[x] / sum(myprecious)
        print(f"Item {x} represents {round(percentage, 1)}%")
    most = max(myprecious)
    least = min(myprecious)
    for x in inventory:
        if inventory[x] == most:
            print(f"Item most abundant: {x} with quantity {inventory[x]}")
            break
    for x in inventory:
        if inventory[x] == least:
            print(f"Item least abundant: {x} with quantity {inventory[x]}")
            break
    inventory.update({"magic_item": 1})
    print(f"Updated inventory: {inventory}")


if __name__ == "__main__":
    inventory_system(sys.argv)
