#!/usr/bin/python3
from typing import Any, Protocol
from abc import ABC, abstractmethod


class ExportPlugin(Protocol):
    name: str = "Default"

    @abstractmethod
    def process_output(self, data: list[tuple[int, str]]) -> None:
        pass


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
            for x in data:
                new_entry = f"{x.get('log_level')}:{x.get('log_message')}"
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

    def output_pipeline(self, nb: int, plugin: ExportPlugin) -> None:
        for x in self.processors:
            the_outs: list[tuple[int, str]] = []
            for _ in range(nb):
                item = x.output()
                if item is not None:
                    the_outs.append(item)
                else:
                    break
            print(f"{plugin.name}:")
            plugin.process_output(the_outs)


class CSV(ExportPlugin):
    name = "CSV Output"

    def process_output(self, data: list[tuple[int, str]]) -> None:
        for x in data:
            print(str(x[1]), end="")
            if x is not data[len(data) - 1]:
                print(",", end="")
        print()


class JSON(ExportPlugin):
    name = "JSON Output"

    def process_output(self, data: list[tuple[int, str]]) -> None:
        res = {("item_" + str(x[0])): x[1] for x in data}
        print(res)


def testing():
    print("=== Code Nexus - Data Pipeline ===")
    print()
    print("Inizialize data stream...")
    jongler = Datastream()
    print()
    jongler.print_processor_stats()
    print()

    print("Registering Processors")
    num = NumericProcessor()
    txt = TextProcessor()
    log = LogProcessor()
    jongler.register_processor(num)
    jongler.register_processor(txt)
    jongler.register_processor(log)
    print()

    test_stream = ['Hello world', [3.14, -1, 2.71],
                   [{'log_level': 'WARNING',
                     'log_message': 'Telnet access! Use ssh instead'},
                    {'log_level': 'INFO',
                    'log_message': 'User wil is connected'}], 42,
                   ['Hi', 'five']]
    print(f"Send first batch of data on stream: {test_stream}")
    jongler.process_stream(test_stream)
    print()

    jongler.print_processor_stats()
    print()

    print("Send 3 processed data from each protector to a CSV plugin:")
    csv = CSV()
    jongler.output_pipeline(3, csv)
    print()

    jongler.print_processor_stats()
    print()

    new_batch = [21, ['I hate AI', 'LLMs are despicable', 'Stay healthy'],
                 [{'log_level': 'ERROR', 'log_message': '500 server crash'},
                  {'log_level': 'NOTICE', 'log_message':
                   'Certificate expires in 10 days'}],
                 [32, 42, 64, 84, 128, 168], 'World hello']
    print(f"Sending another batch of data: {new_batch}")
    jongler.process_stream(new_batch)
    print()

    jongler.print_processor_stats()
    print()

    print("Send 5 processed data from each processor to a JSON plugin:")
    json = JSON()
    jongler.output_pipeline(5, json)
    print()

    jongler.print_processor_stats()
    print()


if __name__ == "__main__":
    testing()
