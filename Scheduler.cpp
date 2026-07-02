#include "Scheduler.h"
#include <iostream>

ElevatorController::ElevatorController(std::shared_ptr<DispatchStrategy> strategy)
    : strategy_(strategy ? strategy : std::make_shared<NearestStrategy>()) {}

void ElevatorController::setStrategy(std::shared_ptr<DispatchStrategy> strategy) {
    if (strategy) {
        strategy_ = strategy;
    }
}

void ElevatorController::addElevator(std::unique_ptr<Elevator> elevator) {
    elevators.push_back(std::move(elevator));
}

void ElevatorController::submitHallRequest(int floor, Direction direction, int timestamp) {
    PendingRequest request{nextRequestId++, floor, direction, timestamp, false, false, -1, -1, -1};
    requests.push_back(request);
    metrics_.totalRequests += 1;
}

void ElevatorController::activateRequests(int timestamp) {
    for (auto& request : requests) {
        if (!request.assigned && !request.served && request.timeRequested <= timestamp) {
            assignRequest(request, timestamp);
        }
    }
}

void ElevatorController::assignRequest(PendingRequest& request, int timestamp) {
    Elevator* best = strategy_->choose(elevators, request.floor, request.direction, request.timeRequested);
    if (!best) {
        return;
    }

    best->addHallStop(request.floor);
    request.assigned = true;
    request.assignedAt = timestamp;
    request.assignedElevatorId = best->getId();
    metrics_.totalAssigned += 1;
    std::cout << "Assigned request " << request.id << " at floor " << request.floor
              << " to elevator " << best->getId() << std::endl;
}

void ElevatorController::step(int timestamp) {
    std::cout << "\n--- Time " << timestamp << " ---" << std::endl;
    activateRequests(timestamp);

    for (auto& elevator : elevators) {
        elevator->step();
    }

    for (auto& elevator : elevators) {
        serveRequestsAtFloor(elevator->getId(), elevator->getCurrentFloor(), timestamp);
    }

    metrics_.totalSteps += 1;
    printStatus();
}

void ElevatorController::serveRequestsAtFloor(int elevatorId, int floor, int timestamp) {
    for (auto& request : requests) {
        if (!request.assigned || request.served) {
            continue;
        }

        if (request.floor == floor && request.assignedElevatorId == elevatorId) {
            request.served = true;
            request.servedAt = timestamp;
            metrics_.totalStops += 1;
            metrics_.totalWaitTime += (request.servedAt - request.timeRequested);
            metrics_.totalTravelTime += (request.servedAt - request.assignedAt);
            std::cout << "Request " << request.id << " served at floor " << floor
                      << " (wait=" << request.servedAt - request.timeRequested << ", travel="
                      << request.servedAt - request.assignedAt << ")" << std::endl;
        }
    }
}

bool ElevatorController::hasPendingWork() const {
    for (auto& request : requests) {
        if (!request.served) {
            return true;
        }
    }

    for (auto& elevator : elevators) {
        if (elevator->hasPendingStops()) {
            return true;
        }
    }

    return false;
}

void ElevatorController::printStatus() const {
    std::cout << "Elevator controller status:" << std::endl;
    for (auto& elevator : elevators) {
        std::cout << "  " << elevator->status() << std::endl;
    }

    int pending = 0;
    for (auto& request : requests) {
        if (!request.served) {
            pending += 1;
        }
    }

    std::cout << "  pending requests=" << pending
              << " totalRequests=" << metrics_.totalRequests
              << " totalStops=" << metrics_.totalStops << std::endl;
}

const SchedulerMetrics& ElevatorController::metrics() const {
    return metrics_;
}