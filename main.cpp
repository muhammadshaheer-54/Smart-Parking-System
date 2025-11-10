#include <iostream>
#include <string>
#include <queue>        
#include <unordered_map>  
#include <iomanip>        
#include <limits>         


class SmartParkingSystem {
private:
    int totalSlots;
    
    std::queue<int> availableSlots;

 
    std::unordered_map<std::string, int> vehicleToSlot;

  
    std::unordered_map<int, std::string> slotToVehicle;

public:
    
    SmartParkingSystem(int capacity) : totalSlots(capacity) {
      
        for (int i = 1; i <= totalSlots; ++i) {
            availableSlots.push(i);
        }
        std::cout << "--- Smart Parking System initialized with " << capacity << " slots. ---" << std::endl;
    }

   
    void parkVehicle(std::string vehicleID) {
        if (availableSlots.empty()) {
            std::cout << "-> Result: Sorry, the parking lot is full." << std::endl;
            return;
        }

        
        if (vehicleToSlot.count(vehicleID)) {
            std::cout << "-> Result: Error: Vehicle " + vehicleID + " is already parked in slot " + std::to_string(vehicleToSlot[vehicleID]) + "." << std::endl;
            return;
        }

        int assignedSlot = availableSlots.front();
        availableSlots.pop();

        vehicleToSlot[vehicleID] = assignedSlot;
        slotToVehicle[assignedSlot] = vehicleID;

        std::cout << "-> Result: Vehicle " + vehicleID + " assigned to slot " + std::to_string(assignedSlot) + "." << std::endl;
    }

 

    void unparkVehicle(std::string vehicleID) {
        
        if (vehicleToSlot.find(vehicleID) == vehicleToSlot.end()) {
            std::cout << "-> Result: Error: Vehicle " + vehicleID + " not found in the parking lot." << std::endl;
            return;
        }

        int slot = vehicleToSlot[vehicleID];

        vehicleToSlot.erase(vehicleID);
        slotToVehicle.erase(slot);

 
        availableSlots.push(slot);

        std::cout << "-> Result: Vehicle " + vehicleID + " has left slot " + std::to_string(slot) + ". Slot is now available." << std::endl;
    }

  
    void displayStatus() {
        std::cout << "\n--- Parking Lot Status ---" << std::endl;
        std::cout << "Available Slots: " << availableSlots.size() << "/" << totalSlots << std::endl;
        std::cout << "--------------------------" << std::endl;

        for (int i = 1; i <= totalSlots; ++i) {
            std::cout << "Slot " << std::setw(3) << i << ": ";
           
            if (slotToVehicle.count(i)) {
                std::cout << "Occupied by " << slotToVehicle[i] << std::endl;
            } else {
                std::cout << "Available" << std::endl;
            }
        }
        std::cout << "--------------------------\n" << std::endl;
    }
};



void clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}


void showMenu() {
    std::cout << "\n=== Smart Parking System Menu ===" << std::endl;
    std::cout << "1. Park Vehicle" << std::endl;
    std::cout << "2. Unpark Vehicle" << std::endl;
    std::cout << "3. Show Parking Status" << std::endl;
    std::cout << "4. Exit" << std::endl;
    std::cout << "Enter your choice (1-4): ";
}



int main() {
    int totalSlots = 10; 
    SmartParkingSystem parkingLot(totalSlots);
    
    int choice = 0;
    std::string vehicleID;


    while (choice != 4) {
        showMenu();
        
  
        while (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number (1-4): ";
            std::cin.clear();
            clearInputBuffer();
        }
        clearInputBuffer(); 

        switch (choice) {
            case 1: 
                std::cout << "Enter Vehicle ID (e.g., ABC-123): ";
                std::getline(std::cin, vehicleID); 
                parkingLot.parkVehicle(vehicleID);
                break;

            case 2:
                std::cout << "Enter Vehicle ID to unpark: ";
                std::getline(std::cin, vehicleID);
                parkingLot.unparkVehicle(vehicleID);
                break;

            case 3: 
                parkingLot.displayStatus();
                break;

            case 4: 
                std::cout << "Shutting down system. Goodbye!" << std::endl;
                break;

            default: 
                std::cout << "Invalid choice. Please select from 1-4." << std::endl;
                break;
        }
    }

    return 0;
}