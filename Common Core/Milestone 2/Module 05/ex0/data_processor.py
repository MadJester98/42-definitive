#!/usr/bin/python3
from typing import Any
from abc import ABC, abstractmethod


class DataProcessor(ABC):
    def __init__(self):
        self.info: list = []
        self.rank: int = 0

    @abstractmethod
    def validate(self, data: Any) -> bool:
        pass

    @abstractmethod
    def ingest(self, data: Any) -> None:
        pass

    def output(self) -> tuple[int, str] | None:
        if not self.info:
            return None
        rank = self.rank
        self.rank += 1
        out = str(self.info.pop(0))
        res: tuple = (rank, out)
        return res


class NumericProcessor(DataProcessor):
    def __init__(self):
        super().__init__()

    def ingest(self, data: int | float | list[int | float]) -> None:
        if not self.validate(data):
            raise ValueError("Improper numeric data")
        if isinstance(data, list):
            self.info.extend(data)
        else:
            self.info.append(data)

    def validate(self, data: Any) -> bool:
        if isinstance(data, (int, float)):
            return True
        if isinstance(data, list):
            return all(isinstance(x, (int, float)) for x in data)
        return False


class TextProcessor(DataProcessor):
    def __init__(self):
        super().__init__()

    def ingest(self, data: str | list[str]) -> None:
        if not self.validate(data):
            raise ValueError("Improper text data")
        if isinstance(data, list):
            self.info.extend(data)
        else:
            self.info.append(data)

    def validate(self, data: Any) -> bool:
        if isinstance(data, str):
            return True
        if isinstance(data, list):
            return all(isinstance(x, str) for x in data)
        return False


class LogProcessor(DataProcessor):
    def __init__(self):
        super().__init__()

    def ingest(self, data: dict | list[dict]) -> None:
        if not self.validate(data):
            raise ValueError("Improper log data")
        if isinstance(data, list):
            for _ in data:
                new_entry = f"{_.get('log_level')}: {_.get('log_message')}"
                self.info.append(new_entry)
        else:
            new_entry = f"{data.get('log_level')}: {data.get('log_message')}"
            self.info.append(new_entry)

    def validate(self, data: Any) -> bool:
        if isinstance(data, dict):
            return True
        if isinstance(data, list):
            return all(isinstance(x, dict) for x in data)
        return False


def testing():
    print("=== Code Nexus - data processor ===")
    print()
    num = NumericProcessor()
    txt = TextProcessor()
    log = LogProcessor()
    print("> Testing Numeric Processor...")
    print(f"Tring to validate input '42': {num.validate(42)}")
    print(f"Tring to validate input 'Hello': {num.validate('Hello')}")
    print("Test invalid ingestion of string 'foo' without prior validation:")
    try:
        num.ingest("foo")
    except Exception as e:
        print(f"Got Exception: {e}")
    print("Processing data: [1, 2, 3, 4, 5]")
    num.ingest([1, 2, 3, 4, 5])
    print("Extracting 3 values...")
    for _ in range(3):
        result = num.output()
        if result is not None:
            rank, out = result
        print(f"Numeric Value {rank}: {out}")
    print()
    print("Testing Text Processor...")
    print(f"Tring to validate input '42': {txt.validate(42)}")
    print(f"Tring to validate input 'Hello': {txt.validate('Hello')}")
    print("Processing data: ['Hello', 'Nexus', 'World']")
    txt.ingest(['Hello', 'Nexus', 'World'])
    print("Extracting 1 value...")
    result = txt.output()
    if result is not None:
        rank, out = result
    print(f"Text value {rank}: {out}")
    print()
    print("Testing Log Processor...")
    print(f"Tring to validate input '42': {log.validate(42)}")
    print("Processing data: [{'log_level': 'NOTICE', 'log_message':",
          "'Connection to server'}, {'log_level': 'ERROR', 'log_message':",
          "'Unauthorized access!!'}]")
    log.ingest([{'log_level': 'NOTICE',
                 'log_message': 'Connection to server'},
                {'log_level': 'ERROR',
                 'log_message': 'Unauthorized access!!'}])
    print("Extracting 2 values...")
    for _ in range(2):
        result = log.output()
        if result is not None:
            rank, out = result
        print(f"Log entry {rank}: {out}")


if __name__ == "__main__":
    testing()
