from pydantic import BaseModel, Field
from enum import Enum


class Drone(BaseModel):
    id: int
    visited: list[Zone]


class ZoneType(str, Enum):
    normal = "normal"
    blocked = "blocked"
    restricted = "restricted"
    priority = "priority"
    start = "start"
    end = "end"


class Zone(BaseModel):
    name: str
    x: int
    y: int
    zone: ZoneType = "normal"
    color: str = None
    max_drones: int = 1
    drones: list[Drone] = Field(min_length=0, max_length=max_drones)


class Link(BaseModel):
    connection: list[Zone] = Field(min_items=2, max_items=2)
    max_link_capacity: int = 1


def parse(path: str):
    with open(path) as f:
        
    pass
