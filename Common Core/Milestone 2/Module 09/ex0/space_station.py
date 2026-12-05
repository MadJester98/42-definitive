from pydantic import BaseModel, Field, ValidationError
from datetime import datetime


# e.errors() has a dict like this:
# {
#     'type': 'less_than_equal',
#     'loc': ('crew_size',),
#     'msg': 'Input should be less than or equal to 20',
#     'input': 21,
#     'url': 'https://errors.pydantic.dev/2.12/v/less_than_equal'
# }


SPACE_STATIONS = [
    {
        'station_id': 'LGW125',
        'name': 'Titan Mining Outpost',
        'crew_size': 20,
        'power_level': 76.4,
        'oxygen_level': 95.5,
        'last_maintenance': '2023-07-11T00:00:00',
        'is_operational': True,
        'notes': None
    },
    {
        'station_id': 'QCH189',
        'name': 'Deep Space Observatory',
        'crew_size': 3,
        'power_level': -70.8,
        'oxygen_level': 88.1,
        'last_maintenance': '2023-08-24T00:00:00',
        'is_operational': False,
        'notes': 3
    },
    {
        'station_id': 'ISS674',
        'name': 'Europa Research Station',
        'crew_size': 11,
        'power_level': 82.0,
        'oxygen_level': 91.4,
        'last_maintenance': '2023-10-21T00:00:00',
        'is_operational': True,
        'notes': None
    },
    {
        'station_id': 'ISS877',
        'name': 'Mars Orbital Platform',
        'crew_size': 9,
        'power_level': 79.7,
        'oxygen_level': 87.2,
        'last_maintenance': '2023-10-06T00:00:00',
        'is_operational': False,
        'notes': 'System diagnostics required'
    },
    {
        'station_id': 'LGW194',
        'name': 'Deep Space Observatory',
        'crew_size': 4,
        'power_level': 80.2,
        'oxygen_level': 89.9,
        'last_maintenance': '2023-10-25T00:00:00',
        'is_operational': False,
        'notes': 'System diagnostics required'
    },
    {
        'station_id': 'ISS847',
        'name': 'Solar Wind Monitor',
        'crew_size': 11,
        'power_level': 73.6,
        'oxygen_level': 98.1,
        'last_maintenance': '2023-12-11T00:00:00',
        'is_operational': False,
        'notes': 'System diagnostics required'
    },
    {
        'station_id': 'QCH400',
        'name': 'Asteroid Belt Relay',
        'crew_size': 12,
        'power_level': 75.5,
        'oxygen_level': 86.0,
        'last_maintenance': '2023-07-15T00:00:00',
        'is_operational': False,
        'notes': 'System diagnostics required'
    },
    {
        'station_id': 'ERS891',
        'name': 9,
        'crew_size': 4,
        'power_level': 94.4,
        'oxygen_level': 97.3,
        'last_maintenance': '2023-09-25T00:00:00',
        'is_operational': True,
        'notes': 'All systems nominal'
    },
    {
        'station_id': 'ABR266',
        'name': 'Asteroid Belt Relay',
        'crew_size': 8,
        'power_level': 76.0,
        'oxygen_level': 88.8,
        'last_maintenance': '2023-010T00:00:00',
        'is_operational': False,
        'notes': 'System diagnostics required'
    },
    {
        'station_id': 'LGW723',
        'name': 'Mars Orbital Platform',
        'crew_size': 11,
        'power_level': 90.8,
        'oxygen_level': 87.3,
        'last_maintenance': '2023-09-25T00:00:00',
        'is_operational': None,
        'notes': 'System diagnostics required'
    }
]


class SpaceStation(BaseModel):
    station_id: str = Field(min_length=3, max_length=10)
    name: str = Field(min_length=1, max_length=50)
    crew_size: int = Field(ge=1, le=20)
    power_level: float = Field(ge=0.0, le=100.0)
    oxygen_level: float = Field(ge=0.0, le=100.0)
    last_maintenance: datetime
    is_operational: bool = Field(default=True)
    notes: str | None = Field(default=None, max_length=200)


if __name__ == "__main__":
    count = 0
    for station in SPACE_STATIONS:
        count += 1
        print(f"\nStation {count}")
        try:
            validated = SpaceStation.model_validate(station)
            validated.model_dump()
            for x, y in validated:
                print(f"{x.capitalize()}: {y}%" if isinstance(y, float)
                      else f"{x.capitalize()}: {y}")
            print("This station is valid!")
        except ValidationError as e:
            print("Station not valid:")
            for err in e.errors():
                print(f"{err['loc'][0]}: {err['msg']}")
