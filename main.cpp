#include <iostream>
#include <memory>
#include "Scheduler.h"
#include "DispatchStrategy.h"

int main() {
    ElevatorController controller(std::make_shared<NearestStrategy>());

    controller.addElevator(std::make_unique<Elevator>(1, 0));
    controller.addElevator(std::make_unique<Elevator>(2, 5));
    controller.addElevator(std::make_unique<Elevator>(3, 10));

    controller.submitHallRequest(3, Direction::UP, 0);
    controller.submitHallRequest(7, Direction::DOWN, 2);
    controller.submitHallRequest(1, Direction::UP, 4);
    controller.submitHallRequest(9, Direction::DOWN, 6);

    int timestamp = 0;
    while (controller.hasPendingWork() && timestamp < 50) {
        controller.step(timestamp);
        timestamp++;
    }

    std::cout << "\nSimulation finished in " << timestamp << " steps.\n";

    const SchedulerMetrics& metrics = controller.metrics();
    std::cout << "Total requests: " << metrics.totalRequests << "\n"
              << "Total assigned: " << metrics.totalAssigned << "\n"
              << "Total stops: " << metrics.totalStops << "\n"
              << "Total wait time: " << metrics.totalWaitTime << "\n"
              << "Total travel time: " << metrics.totalTravelTime << "\n"
              << "Total steps: " << metrics.totalSteps << "\n";

    return 0;
}