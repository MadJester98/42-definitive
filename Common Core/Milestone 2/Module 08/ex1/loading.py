try:
    from importlib.metadata import version
    import pandas   # type: ignore
    import numpy
    import matplotlib.pyplot as plot  # type: ignore[import-untyped]
except Exception:
    pass


def check_reqs() -> bool:
    with open("requirements.txt") as f:
        reqs = list(f.read().split())
    status = True
    for req in reqs:
        try:
            ver = version(req)
            print(f"[OK] {req} ({ver})")
        except Exception:
            status = False
            print(f"[ERR] Package {req} missing")
    return status


def loading() -> None:
    print("LOADING STATUS: Loading programs...\n")
    print("Checking dependencies:")
    try:
        flag = check_reqs()
    except Exception as e:
        print(f"Missing requirements file: {e}")
        return
    if flag is False:
        print("\nTo install packages using pip, run:")
        print("pip install -r requirements.txt\n")
        print("To install packages using poetry, type:")
        print(" poetry install\nthen run with:")
        print(" poetry run python3 loading.py")
        return
    else:
        print("\nAnalyzing Matrix data...\nProcessing 1000 data points...")
        data = {"Data": numpy.random.rand(1000)}
    # Organizza i dati
    dataFrame = pandas.DataFrame(data)
    # Rende leggibile data frame per plt
    dataFrame.describe()
    print("Generating visualization...")
    # Inizializza l'immagine
    plot.hist(dataFrame["Data"], bins=100)
    # Setta i valori dell'asse y
    plot.ylim(0, 20)
    # Salva l'immagine
    plot.savefig("matrix_analysis.png")
    print()
    print("Results saved to: matrix_analysis.png")


if __name__ == "__main__":
    loading()
