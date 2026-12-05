#!/usr/bin/python3
from typing import Any
from abc import ABC, abstractmethod


class DataProcessor(ABC):
    def __init__(self):
        self.info: list = []
        self.rank: int = 0
        self.name: str = ""
        self.tot: int = 0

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
        self.name = "Numeric Processor"

    def ingest(self, data: int | float | list[int | float]) -> None:
        if not self.validate(data):
            raise ValueError("Improper numeric data")
        if isinstance(data, list):
            self.info.extend(data)
            self.tot += len(data)
        else:
            self.info.append(data)
            self.tot += 1

    def validate(self, data: Any) -> bool:
        if isinstance(data, (int, float)):
            return True
        if isinstance(data, list):
            return all(isinstance(x, (int, float)) for x in data)
        return False


class TextProcessor(DataProcessor):
    def __init__(self):
        super().__init__()
        self.name = "Text Processor"

    def ingest(self, data: str | list[str]) -> None:
        if not self.validate(data):
            raise ValueError("Improper text data")
        if isinstance(data, list):
            self.info.extend(data)
            self.tot += len(data)
        else:
            self.info.append(data)
            self.tot += 1

    def validate(self, data: Any) -> bool:
        if isinstance(data, str):
            return True
        if isinstance(data, list):
            return all(isinstance(x, str) for x in data)
        return False


class LogProcessor(DataProcessor):
    def __init__(self):
        super().__init__()
        self.name = "Log Processor"

    def ingest(self, data: dict | list[dict]) -> None:
        if not self.validate(data):
            raise ValueError("Improper log data")
        if isinstance(data, list):
            for _ in data:
                new_entry = f"{_.get('log_level')}: {_.get('log_message')}"
                self.info.append(new_entry)
                self.tot += 1
        else:
            new_entry = f"{data.get('log_level')}: {data.get('log_message')}"
            self.info.append(new_entry)
            self.tot += 1

    def validate(self, data: Any) -> bool:
        if isinstance(data, dict):
            return True
        if isinstance(data, list):
            return all(isinstance(x, dict) for x in data)
        return False


class Datastream():
    def __init__(self):
        self.processors: list[DataProcessor] = []

    def register_processor(self, proc: DataProcessor) -> None:
        if isinstance(proc, DataProcessor):
            self.processors.append(proc)
        else:
            raise Exception

    def process_stream(self, stream: list[Any]) -> None:
        errors = 0
        for x in stream:
            for y in self.processors:
                try:
                    y.validate(x)
                    y.ingest(x)
                    break
                except Exception:
                    errors += 1
                finally:
                    if errors == len(self.processors):
                        print(f"DataStream Error - "
                              f"Can't process element in stream: {x}")
                    errors = 0

    def print_processor_stats(self) -> None:
        print("=== DataStream Statistics ===")
        if len(self.processors) <= 0:
            print("No processor found, no data")
        else:
            for x in self.processors:
                print(f"{x.name}: total {x.tot} items processed,"
                      f" remaining {x.tot - x.rank} on processor")


def testing():
    print("=== Code Nexus - data Stream ===")
    print()

    print("Initialize Data Stream...")
    briefer = Datastream()
    briefer.print_processor_stats()
    print()

    print("Registering Numeric Processor...")
    num = NumericProcessor()
    briefer.register_processor(num)
    print()

    print("Send first batch of data on stream: "
          "['Hello world', [3.14, -1, 2.71], "
          "[{'log_level': 'WARNING', 'log_message': "
          "'Telnet access! Use ssh instead'}, "
          "{'log_level': 'INFO', 'log_message': 'User wil is connected'}],"
          " 42, ['Hi', 'five']]")
    test_stream = ['Hello world', [3.14, -1, 2.71],
                   [{'log_level': 'WARNING', 'log_message':
                    'Telnet access! Use ssh instead'},
                    {'log_level': 'INFO',
                     'log_message': 'User wil is connected'}],
                   42, ['Hi', 'five']]
    briefer.process_stream(test_stream)
    briefer.print_processor_stats()
    print()

    print("Registering other data processors")
    txt = TextProcessor()
    log = LogProcessor()
    briefer.register_processor(txt)
    briefer.register_processor(log)
    print("Send the same batch again")
    briefer.process_stream(test_stream)
    briefer.print_processor_stats()
    print()

    print("Consume some elements from the data processors: "
          "Numeric 3, Text 2, Log 1")
    num.output()
    num.output()
    num.output()
    txt.output()
    txt.output()
    log.output()
    briefer.print_processor_stats()
    print()


if __name__ == "__main__":
    testing()
