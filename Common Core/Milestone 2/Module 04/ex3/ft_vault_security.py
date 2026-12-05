#!/usr/bin/python3


def secure_archive(file_name: str, operation: int = 0,
                   to_write: str = "") -> tuple[bool, str]:
    res_bool: bool
    res_str: str
    try:
        if operation == 0:
            with open(file_name) as f:
                res_bool = True
                res_str = f.read()
        elif operation > 0:
            with open(file_name, "w") as f:
                f.write(to_write)
                res_bool = True
                res_str = "Content succefully written to file!"
        else:
            with open(file_name, "a") as f:
                f.write(to_write)
                res_bool = True
                res_str = "Content succefully written to file!"
    except Exception as e:
        res_bool = False
        res_str = f"{e}"
    finally:
        return (res_bool, res_str)


if __name__ == "__main__":
    print(secure_archive("ancient_fragment.txt"))
