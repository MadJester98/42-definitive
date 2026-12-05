from setuptools import setup, find_packages

setup(
    name="mazegen",
    version="0.1.0",
    description="A maze generator, solver and renderer with a hidden 42 logo.",
    packages=find_packages(include=["mazegen", "mazegen.*"]),
    install_requires=["numpy"],
    python_requires=">=3.9",
)
