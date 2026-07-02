# Elevator System Simulation

A small C++ project demonstrating a multi-elevator scheduling simulation.

## Features

- Multi-elevator control
- Direction-aware hall request assignment
- Timestamped request activation
- Simulation metrics for wait time, travel time, and stops
- Clean class-based structure for `Elevator` and `ElevatorController`

## Files

- `main.cpp`: simulation runner and metrics report
- `Elevator.h` / `Elevator.cpp`: elevator behavior and stop scheduling
- `Scheduler.h` / `Scheduler.cpp`: request assignment and simulation control
- `CMakeLists.txt`: simple CMake build file

## Build and run

### Using g++
```powershell
cd "e:\Projects\Project6 - ElevatorSytem"
g++ -std=c++17 -O2 -o elevator.exe Elevator.cpp Scheduler.cpp main.cpp
./elevator.exe
```

