import mazegen as mg
import os
import sys


class InputError(Exception):
    pass


if __name__ == "__main__":
    generator = None
    if len(sys.argv) != 2:
        print("Too many or too few arguments. "
              "Run with 'python3 a_maze_ing.py config.txt'")
        exit()
    file_name = sys.argv[1]
    try:
        wi, hi, en, ex, name, perf = mg.read_config(file_name).values()
    except FileNotFoundError as e:
        print(e)
        exit()
    while True:
        try:
            print("=== A-Maze-ing ===")
            print("1. Generate a new maze")
            print("2. Show/Hide path from entry to exit")
            print("3. Choose maze colors")
            print("4. Quit")
            choice = (input("Choice? (1-4): "))
            choice = choice.strip(" .")
            if choice == "1":
                wi, hi, en, ex, name, perf = mg.read_config(file_name).values()
                os.system("clear")
                mg.verify_data(hi, wi, en, ex)
                generator = mg.Maze(wi, hi, en, ex, name, perf)
                generator.amazeing_project()
            elif choice == "2":
                if generator is not None:
                    generator.showpath()
                else:
                    raise Exception("You must first create a maze with 1.")
                os.system("clear")
                if generator is not None:
                    generator.print_maze()
            elif choice == "3":
                os.system("clear")
                if generator is not None:
                    generator.print_maze()
                else:
                    raise Exception("You must first create a maze with 1.")
                print("Color combos:")
                print("1. Blue/Yellow")
                print("2. Gold/Pink")
                print("3. Red/Cyan")
                print("4. Green/Red")
                color = input("Choose (1-4): ")
                color = color.strip(" .")
                mg.choose_colors(color)
                os.system("clear")
                if generator is not None:
                    generator.print_maze()
            elif choice == "4":
                exit()
            else:
                raise InputError("Choice must be between 1 and 4")
        except FileNotFoundError as e:
            print(e)
            exit()
        except InputError as e:
            os.system("clear")
            if generator is not None:
                generator.print_maze()
            print(e)
        except AttributeError:
            os.system("clear")
            print("You must first create a maze with 1.")
        except mg.ColorError as e:
            os.system("clear")
            if generator is not None:
                generator.print_maze()
            print(e)
        except mg.Coords42Error as e:
            print(f"{e}")
        except Exception as e:
            os.system("clear")
            print(e)
