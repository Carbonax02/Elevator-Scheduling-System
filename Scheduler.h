#pragma once

#include <memory>
#include <vector>
#include "Elevator.h"
#include "DispatchStrategy.h"

struct SchedulerMetrics {
    int totalRequests = 0;
    int totalAssigned = 0;
    int totalWaitTime = 0;
    int totalTravelTime = 0;
    int totalStops = 0;
    int totalSteps = 0;
};

class ElevatorController {
public:
    // Defaults to NearestStrategy if none is provided
    explicit ElevatorController(std::shared_ptr<DispatchStrategy> strategy = nullptr);

    void addElevator(std::unique_ptr<Elevator> elevator);
    void submitHallRequest(int floor, Direction direction, int timestamp);
    void step(int timestamp);
    bool hasPendingWork() const;
    void printStatus() const;
    const SchedulerMetrics& metrics() const;

    // Allows swapping the dispatch algorithm at runtime
    void setStrategy(std::shared_ptr<DispatchStrategy> strategy);

private:
    struct PendingRequest {
        int id;
        int floor;
        Direction direction;
        int timeRequested;
        bool assigned;
        bool served;
        int assignedAt;
        int servedAt;
        int assignedElevatorId; // which elevator was assigned (avoids other elevators falsely completing it)
    };

    std::vector<std::unique_ptr<Elevator>> elevators;
    std::vector<PendingRequest> requests;
    SchedulerMetrics metrics_;
    int nextRequestId = 1;
    std::shared_ptr<DispatchStrategy> strategy_;

    void activateRequests(int timestamp);
    void assignRequest(PendingRequest& request, int timestamp);
    void serveRequestsAtFloor(int elevatorId, int floor, int timestamp);
};