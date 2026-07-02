#include "DispatchStrategy.h"
#include <cmath>
#include <limits>

Elevator* NearestStrategy::choose(
    const std::vector<std::unique_ptr<Elevator>>& elevators,
    int floor,
    Direction direction,
    int /*timeRequested*/)
{
    Elevator* best = nullptr;
    int bestCost = std::numeric_limits<int>::max();

    for (auto& elevator : elevators) {
        int dist = std::abs(elevator->getCurrentFloor() - floor);
        int cost = dist;

        // Penalize elevators moving in the opposite direction to the request
        if (elevator->getDirection() != Direction::IDLE &&
            elevator->getDirection() != direction) {
            cost += 5;
        }

        if (cost < bestCost) {
            bestCost = cost;
            best = elevator.get();
        }
    }

    return best;
}

Elevator* LeastBusyStrategy::choose(
    const std::vector<std::unique_ptr<Elevator>>& elevators,
    int /*floor*/,
    Direction /*direction*/,
    int /*timeRequested*/)
{
    Elevator* best = nullptr;
    size_t fewestStops = std::numeric_limits<size_t>::max();

    for (auto& elevator : elevators) {
        size_t stops = elevator->getPendingStops().size();
        if (stops < fewestStops) {
            fewestStops = stops;
            best = elevator.get();
        }
    }

    return best;
}