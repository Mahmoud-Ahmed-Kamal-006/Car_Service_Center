# 🚗 Car Service Center Simulation

A discrete-event simulation of a smart car service and repair center, written in C++ with data structures built from custom queues and priority queues (no STL). It was built as a **Data Structures and Algorithms (CMPS103)** course project.

Cars arrive, get diagnosed, wait for mechanical, electrical and wash services, and finish or cancel. The program prints every timestep on screen (or runs silently) and writes an output file with per-car results and statistics.

![Simulation screen](docs/screenshot.png)

## Table of contents

- [Features](#features)
- [Getting started](#getting-started)
- [How to run](#how-to-run)
- [Input file format](#input-file-format)
- [Output file format](#output-file-format)
- [How the simulation works](#how-the-simulation-works)
- [Data structures](#data-structures)
- [Architecture](#architecture)
- [Project structure](#project-structure)
- [Testing](#testing)
- [Known limitations](#known-limitations)
- [Troubleshooting](#troubleshooting)
- [Team](#team)
- [Credits](#credits)
- [License](#license)

## Features

### Core simulation
- Loads all cars from an input file into an **IDLE** list sorted by arrival time
- Classifies arrivals as **early** (ERLY), **late** (LATE) or on time (REDY)
- **Diagnosis** bays give each car 1 to 3 random services (mechanical, electrical, wash) and a random **SS** or **FS** sequence
- **SS (Strict Sequence):** services are done in the given order
- **FS (Flexible Sequence):** the car joins the waiting list with the smallest total service time
- **Cancellation:** a random late car may cancel, and a car may cancel right after diagnosis
- **Rescheduling:** an early car may move its appointment later and return to IDLE
- **Wash bays** can hold several cars at once
- Three program modes: **interactive**, **step-by-step** and **silent**
- Output file with every car's times, plus statistics (average waiting and service time, bay utilization, cancellation and rescheduling rates, FS against SS comparison)

### Bonus features
- **VIP cars:** dedicated priority lists, served before normal cars (priority from VIP level, then appointment time, then arrival time)
- **COMBO Multi-Bay Overhaul:** a car needs a mechanical bay and an electrical bay at the same timestep
- **Mobile Service Van and Rescue Unit:** remote cars wait in the **RMOT** list until a rescue bay is free; travel time is distance divided by the rescue bay speed (rounded up)

## Getting started

### Prerequisites

| Requirement | Details |
|---|---|
| Compiler | Any C++11 compiler (g++, clang++ or Visual Studio) |
| Operating system | Windows, Linux or macOS |

### Installation

```bash
git clone https://github.com/<your-username>/car-service-center-simulation.git
cd car-service-center-simulation
```

No extra libraries are required.

## How to run

### Option 1: Build with g++

```bash
g++ -std=c++11 -Wall *.cpp -o service_center
./service_center
```

The `DS/` folder must stay next to the source files, because the code includes `DS/...` headers.

### Option 2: Visual Studio

Create an empty C++ console project, add all `.cpp` and `.h` files (keeping the `DS/` folder), and press **F5**.

### Modes

**Menu (no arguments):**

```
Select program mode:
  1) Interactive mode  (print each timestep, press ENTER to continue)
  2) Step-by-step mode (print each timestep without stopping)
  3) Silent mode       (produce the output file only)
  4) Run data structure tests
  5) Exit
```

Choose a mode, then enter the input and output file names.

**Silent mode from the command line:**

```bash
./service_center input.txt output.txt
```

The output file is always created, whichever mode you use.

## Input file format

```
N_DU N_MU N_EU N_WU [N_RU RB_speed]
WB_Cap
Pcancel Presc
M
VT CID PT DD [VIP tier | COMBO time | REMOTE km]
... (M car lines, sorted by VT)
```

| Field | Meaning |
|---|---|
| `N_DU N_MU N_EU N_WU` | Number of diagnosis, mechanical, electrical and wash bays |
| `N_RU RB_speed` | *(Bonus, optional)* Number of rescue bays and their speed in km per timestep (default 10) |
| `WB_Cap` | How many cars one wash bay can hold |
| `Pcancel Presc` | Cancellation and rescheduling probabilities (0 to 100) |
| `M` | Number of cars |
| `VT CID PT DD` | Arrival time, car ID (a leading `C` is allowed), appointment time, diagnosis duration |
| `VIP tier` | *(Bonus)* VIP level; higher is served first (default 3) |
| `COMBO time` | *(Bonus)* Duration of the combined MB and EB repair (default 6) |
| `REMOTE km` | *(Bonus)* Distance of a remote car; its appointment time is set to its arrival time (default 10) |

Example with bonus cars:

```
4 1 1 1 1 10
2
0 0
8
1 C1 1 1
1 C2 1 1
2 C5 2 1
3 C7 3 4 REMOTE 35
4 C8 4 2 REMOTE 5
```

If a file is missing or has a wrong format, the program prints an error and does not run.

## Output file format

One line per car, sorted by finish time (newest first), then the statistics:

```
FT    CID     PT    VT    TW    TS    State
14    C8      4     4     8     2     F  REMOTE
11    C7      3     3     4     4     F  REMOTE
------------------------- Statistics -------------------------
Total Simulation Time = 14 | Total Cars = 2
Avg Waiting Time (TW) = 6.0 timesteps | Avg Service Time (TS) = 3.0 timesteps
...
```

| Column | Meaning |
|---|---|
| `FT` | Finish time (for a cancelled car, the cancel time) |
| `CID` | Car ID |
| `PT` / `VT` | Appointment time / arrival time |
| `TW` | Total time waiting outside a service bay |
| `TS` | Total time inside service bays |
| `State` | `F` finished, `C` cancelled (plus `VIP`, `COMBO` or `REMOTE` for bonus cars) |

**Bay utilization** = total busy time / (number of places x simulation time) x 100. A wash bay counts its capacity as its places.

## How the simulation works

```
IDLE -> ERLY / LATE -> REDY -> DIAG -> WAIT <-> SERV -> FNSH
                                (LATE cars, and cars after DIAG, may go to CNCL)

Remote car (bonus):  IDLE -> RMOT -> RESC -> FNSH
```

Each timestep runs in this order:

1. Move arrived cars out of IDLE
2. Handle rescheduling and late cancellation
3. Move early and late cars to REDY
4. Release finished diagnosis, service and rescue work
5. Assign free bays: diagnosis, VIP, COMBO, normal service, rescue
6. Print the screen (except in silent mode)

Finished work is released before bays are assigned, so a bay freed in a timestep can be reused in the same timestep.

**Special rules**
- **Early cars** enter REDY at their appointment time. If REDY is empty and no on-time car arrived, up to 3 early cars may enter early.
- **Late cars** wait until 3 on-time cars have entered REDY, and at most 2 late cars move per timestep.
- **Rescheduled cars** get a later appointment and arrival time and return to IDLE (at most 2 times per car).

## Data structures

Only queues, priority queues and classes derived from them are used. All lists hold **pointers**, so a car moves between lists without being copied.

| List | Structure | Reason |
|---|---|---|
| IDLE | `priQueue` | Sorted by arrival time |
| ERLY | `RemovablePriQueue` | Sorted by appointment; random removal for rescheduling |
| LATE | `RemovableQueue` | Arrival order; random removal for cancellation |
| REDY | `LinkedQueue` | First come, first served |
| Free bays | `LinkedQueue` | Bays are used in the order they become free |
| DIAG, SERV | `priQueue` | Sorted by finish time |
| MB, EB, WB waiting | `WaitQueue` | Queue that keeps a running total service time (used by FS cars) |
| CNCL, FNSH | `priQueue` | Printed newest first |
| VIP waiting | `VipWaitQueue` | Priority queue, highest VIP priority first |
| COMBO, RMOT | `LinkedQueue` | First come, first served |

## Architecture

```mermaid
classDiagram
    class Center {
        +Run()
        +Simulate()
        -LoadInputFile()
        -WriteOutputFile()
    }
    class Car
    class Bay
    class Service
    class Statistics
    class UI
    class LineParser
    class DSTester
    Center o-- Car : moves between lists
    Center o-- Bay : free bay lists
    Center --> Statistics
    Center --> UI
    Center --> LineParser
    Center --> DSTester
    Car o-- Service : ServiceList
    Car --> Bay : assigned bay
```

`Center` is the main class. It holds every list, runs the timestep loop and writes the output file. `Car`, `Bay` and `Service` hold the data of each entity. `UI` prints the screen and reads user input, `Statistics` collects the final numbers, and `LineParser` reads one line of the input file.

## Project structure

```
main.cpp                Entry point (menu, or silent mode with 2 arguments)
Center.*                Main class: lists, main loop, input and output files
Car.*                   Car data, state and service list
Bay.*                   Bays, including wash bay capacity
Service.*               One service (type and duration)
Statistics.*            Statistics written at the end of the output file
UI.*                    Console screen and user input
LineParser.*            Reads numbers and words from a line
DSTester.*              Self-tests for the data structures
Random.h                Random numbers
DEFS.h                  Shared enums (car states, bay types, modes)
DS/                     Queue, priority queue and derived classes
TestFiles/              Sample input files and their outputs
docs/                   README screenshot
```

## Testing

Run the built-in tests from the menu with option **4**:

```
---- Data structure tests ----
  [PASS] LinkedQueue: FIFO order and count
  [PASS] priQueue: priority order, FIFO for equal priority
  ...
12 / 12 tests passed
```

They cover the queues, `WaitQueue` totals, SS and FS reordering, wash bay capacity, `FT = VT + TW + TS`, and the bonus classes. Sample input files are in `TestFiles/`.

## Known limitations

- Services and their durations are random, so results differ between runs
- A rescue bay is free again as soon as the repair ends (the drive back is not counted)
- The sorted in-service list inserts in O(n) time
- No graphical interface (console only)

## Troubleshooting

| Problem | Fix |
|---|---|
| `Could not load "...": the file is missing or its format is wrong` | Check the file name, its location and the input format above |
| Compile error: cannot open `DS/...` | Keep the `DS/` folder next to the source files |
| Errors about `nullptr` or other C++11 features | Compile with `-std=c++11` or newer |
| Output looks different every run | Normal: services are generated randomly |

## Team

| Member | Main features |
|---|---|
| Mahmoud KamalEldin Mansour | Next waiting list (SS/FS), assigning waiting cars to bays, Rescue Unit part 1 |
| Youssef Atef Kodsy | Assigning diagnosis bays, finished diagnosis and service list, finished services |
| Salma Elhoseny Adel | Early and late cars to REDY, cancellation, rescheduling, VIP cars |
| Nawal Salah | Main loop, input file, arrivals, statistics and output file, test files, Rescue Unit part 2 |

## Credits

This project was created for educational purposes as part of the Data Structures and Algorithms course (CMPS103), Fall 2026. The queue and priority queue classes are based on the course lab code.

## License

Released under the [MIT License](LICENSE).
