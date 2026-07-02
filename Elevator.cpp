#include "Elevator.h"
#include <iostream>
#include <sstream>

std::string toString(Direction direction) {
    switch (direction) {
        case Direction::UP: return "UP";
        case Direction::DOWN: return "DOWN";
        case Direction::IDLE: return "IDLE";
    }
    return "UNKNOWN";
}

Elevator::Elevator(int id, int startFloor)
    : id(id), currentFloor(startFloor), direction(Direction::IDLE), doorState(DoorState::CLOSED) {}

int Elevator::getId() const {
    return id;
}

int Elevator::getCurrentFloor() const {
    return currentFloor;
}

Direction Elevator::getDirection() const {
    return direction;
}

bool Elevator::hasPendingStops() const {
    return !upStops.empty() || !downStops.empty();
}

bool Elevator::hasUpStops() const {
    return !upStops.empty();
}

bool Elevator::hasDownStops() const {
    return !downStops.empty();
}

bool Elevator::isStopAtCurrentFloor() const {
    return upStops.count(currentFloor) || downStops.count(currentFloor);
}

void Elevator::addHallStop(int floor) {
    if (floor == currentFloor) {
        upStops.insert(floor);
        return;
    }

    if (floor > currentFloor) {
        upStops.insert(floor);
    } else {
        downStops.insert(floor);
    }

    if (direction == Direction::IDLE) {
        chooseDirection();
    }
}

void Elevator::chooseDirection() {
    if (direction == Direction::IDLE) {
        if (hasUpStops()) {
            direction = Direction::UP;
        } else if (hasDownStops()) {
            direction = Direction::DOWN;
        }
        return;
    }

    if (direction == Direction::UP && !hasUpStops() && hasDownStops()) {
        direction = Direction::DOWN;
    } else if (direction == Direction::DOWN && !hasDownStops() && hasUpStops()) {
        direction = Direction::UP;
    } else if (!hasPendingStops()) {
        direction = Direction::IDLE;
    }
}

void Elevator::step() {
    if (isStopAtCurrentFloor()) {
        openDoors();
        return;
    }

    if (!hasPendingStops()) {
        direction = Direction::IDLE;
        return;
    }

    if (direction == Direction::IDLE) {
        chooseDirection();
    }

    if (direction == Direction::UP) {
        currentFloor++;
    } else if (direction == Direction::DOWN) {
        currentFloor--;
    }

    if (isStopAtCurrentFloor()) {
        openDoors();
    }
}

void Elevator::openDoors() {
    doorState = DoorState::OPEN;
    std::cout << "Elevator " << id << " arrived at floor " << currentFloor
              << " and doors OPEN" << std::endl;

    upStops.erase(currentFloor);
    downStops.erase(currentFloor);
    doorState = DoorState::CLOSED;

    if (!hasPendingStops()) {
        direction = Direction::IDLE;
    } else {
        chooseDirection();
    }
}

std::vector<int> Elevator::getPendingStops() const {
    std::vector<int> stops;
    stops.insert(stops.end(), upStops.begin(), upStops.end());
    stops.insert(stops.end(), downStops.begin(), downStops.end());
    return stops;
}

std::string Elevator::status() const {
    std::ostringstream output;
    output << "Elevator " << id << " [floor=" << currentFloor
           << " direction=" << toString(direction) << " stops=";

    bool first = true;
    for (int stop : upStops) {
        if (!first) output << ",";
        output << stop;
        first = false;
    }
    for (int stop : downStops) {
        if (!first) output << ",";
        output << stop;
        first = false;
    }

    if (first) {
        output << "none";
    }

    output << "]";
    return output.str();
}
