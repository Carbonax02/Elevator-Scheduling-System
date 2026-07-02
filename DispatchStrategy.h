#pragma once

#include <memory>
#include <vector>
#include "Elevator.h"

// Abstract interface for elevator dispatch algorithms.
// Any class that implements choose() can be plugged into ElevatorController
// without the controller needing to know which concrete strategy it's using.
class DispatchStrategy {
public:
    virtual ~DispatchStrategy() = default;

    virtual Elevator* choose(
        const std::vector<std::unique_ptr<Elevator>>& elevators,
        int floor,
        Direction direction,
        int timeRequested) = 0;
};

// Strategy 1: picks the elevator with the lowest cost, where cost is
// distance to the request floor, plus a penalty if the elevator is
// currently moving in the opposite direction to the request.
class NearestStrategy : public DispatchStrategy {
public:
    Elevator* choose(
        const std::vector<std::unique_ptr<Elevator>>& elevators,
        int floor,
        Direction direction,
        int /*timeRequested*/) override;
};

// Strategy 2: picks whichever elevator currently has the fewest
// pending stops queued up, ignoring distance entirely.
class LeastBusyStrategy : public DispatchStrategy {
public:
    Elevator* choose(
        const std::vector<std::unique_ptr<Elevator>>& elevators,
        int floor,
        Direction direction,
        int timeRequested) override;
};