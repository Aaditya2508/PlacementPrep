/*
Requirements
    The traffic signal system should control the flow of traffic at an intersection with multiple roads.
    The system should support different types of signals, such as red, yellow, and green.
    The duration of each signal should be configurable and adjustable based on traffic conditions.
    The system should handle the transition between signals smoothly, ensuring safe and efficient traffic flow.
    The system should be able to detect and handle emergency situations, such as an ambulance or fire truck approaching the intersection.
    The system should be scalable and extensible to support additional features and functionality.
*/

/*
Classes, Interfaces and Enumerations
    The Signal enum represents the different states of a traffic light: red, yellow, and green.
    The Road class represents a road in the traffic signal system, with properties such as ID, name, and an associated traffic light.
    The TrafficLight class represents a traffic light, with properties such as ID, current signal, and durations for each signal state. It provides methods to change the signal and notify observers (e.g., roads) about signal changes.
    The TrafficController class serves as the central controller for the traffic signal system. It follows the Singleton pattern to ensure a single instance of the controller. It manages the roads and their associated traffic lights, starts the traffic control process, and handles emergency situations.
    The TrafficSignalSystemDemo class is the main entry point of the application. It demonstrates the usage of the traffic signal system by creating roads, traffic lights, assigning traffic lights to roads, and starting the traffic control process.
*/

// to run : g++ -std=c++11 -pthread -o traffic_signal traffic_signal.cpp

#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <map>

using namespace std;

// Enumeration for Traffic Signals
enum class Signal {
    RED,
    YELLOW,
    GREEN
};

// Forward declaration
class TrafficLight;

// Road class
class Road {
private:
    int id;
    string name;
    TrafficLight* trafficLight;

public:
    Road(int id, string name, TrafficLight* trafficLight) : id(id), name(name), trafficLight(trafficLight) {}

    TrafficLight* getTrafficLight() {
        return trafficLight;
    }
};

// Traffic Light class
class TrafficLight {
private:
    int redDuration;
    int yellowDuration;
    int greenDuration;
    Signal currentSignal;

public:
    TrafficLight(int red, int yellow, int green)
        : redDuration(red), yellowDuration(yellow), greenDuration(green), currentSignal(Signal::RED) {}

    void changeSignal(Signal signal) {
        currentSignal = signal;
        string signalStr = (signal == Signal::RED) ? "RED" : (signal == Signal::YELLOW) ? "YELLOW" : "GREEN";
        cout << "Traffic light changed to: " << signalStr << endl;
    }

    int getRedDuration() { return redDuration; }
    int getYellowDuration() { return yellowDuration; }
    int getGreenDuration() { return greenDuration; }
};

// Traffic Controller class
class TrafficController {
private:
    map<int, Road*> roads; // Map of roads with their IDs
public:
    void addRoad(int id, Road* road) {
        roads[id] = road;
    }

    void startTrafficCycle() {
        for (auto& entry : roads) {
            Road* road = entry.second;
            TrafficLight* trafficLight = road->getTrafficLight();

            // Start a new thread for each traffic light
            thread([trafficLight]() {
                while (true) {
                    try {
                        // Red signal
                        trafficLight->changeSignal(Signal::RED);
                        this_thread::sleep_for(chrono::seconds(trafficLight->getRedDuration()));

                        // Green signal
                        trafficLight->changeSignal(Signal::GREEN);
                        this_thread::sleep_for(chrono::seconds(trafficLight->getGreenDuration()));

                        // Yellow signal
                        trafficLight->changeSignal(Signal::YELLOW);
                        this_thread::sleep_for(chrono::seconds(trafficLight->getYellowDuration()));
                    } catch (const std::exception& e) {
                        cerr << "Exception: " << e.what() << endl;
                    }
                }
            }).detach(); // Detach the thread so it runs independently
        }
    }
};

int main() {
    // Create traffic lights with durations for each signal
    TrafficLight* light1 = new TrafficLight(5, 2, 5); // Red: 5s, Yellow: 2s, Green: 5s

    // Create roads and assign traffic lights
    Road* road1 = new Road(1, "Road 1", light1);
    // Road* road2 = new Road(2, "Road 2", light1);

    // Create the traffic controller and add roads
    TrafficController controller;
    controller.addRoad(1, road1);
    // controller.addRoad(2, road2);

    // Start the traffic control process
    controller.startTrafficCycle();

    // Keep the main thread running to observe the traffic cycle
    this_thread::sleep_for(chrono::seconds(30)); // Simulate running for 30 seconds
    return 0;
}
