#pragma once

#include <set>
#include <string>
#include <vector>

enum class Direction { UP, DOWN, IDLE };
enum class DoorState { OPEN, CLOSED };

std::string toString(Direction direction);

class Elevator {
public:
    Elevator(int id, int startFloor = 0);

    int getId() const;
    int getCurrentFloor() const;
    Direction getDirection() const;
    bool hasPendingStops() const;
    void addHallStop(int floor);
    void step();
    std::vector<int> getPendingStops() const;
    std::string status() const;

private:
    int id;
    int currentFloor;
    Direction direction;
    DoorState doorState;
    std::set<int> upStops;
    std::set<int, std::greater<>> downStops;

    void openDoors();
    void chooseDirection();
    bool hasUpStops() const;
    bool hasDownStops() const;
    bool isStopAtCurrentFloor() const;
};
