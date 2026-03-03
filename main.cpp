#include <iostream>
#include <string>
#include <limits.h>
#include "MetroGraph.h"

using namespace std;

// Formatting Codes for the Menu UI
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"

int main() {
    MetroGraph delhi;
    
    // Load your real data
    delhi.loadFromCSV("delhi_metro.csv");

    int choice;
    string src, dest;

    while (true) {
        cout << "\n" << BOLD << CYAN << "=== CITY METRO NAVIGATION SYSTEM ===" << RESET << "\n";
        cout << "1. Find Route (Shortest Distance)\n";
        cout << "2. Find Route (Minimum Interchanges)\n";
        cout << "3. View Metro Map\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        
        cin >> choice;
        
        // C++ Quirks: Clear the "Enter" key from the input buffer 
        // before using getline() so it doesn't skip our input.
        cin.ignore(256, '\n'); 

        if (choice == 4) {
            cout << GREEN << "Exiting system. Have a safe journey!\n" << RESET;
            break;
        }

        if (choice == 3) {
            delhi.printMap();
            continue;
        }

        if (choice != 1 && choice != 2) {
            cout << RED << "Invalid choice. Please try again.\n" << RESET;
            continue;
        }

        // Get Input
        cout << "\nEnter Source Station: ";
        getline(cin, src);
        cout << "Enter Destination Station: ";
        getline(cin, dest);

        // Run the engine
        bool optimizeForInterchange = (choice == 2);
        int totalDistance = delhi.findPath(src, dest, optimizeForInterchange);

        // Fare Calculation
        if (totalDistance > 0 && totalDistance != INT_MAX) {
            // Formula: Base fare of ₹10 + ₹2 per km.
            int fare = 10 + (totalDistance * 2);
            
            cout << BOLD << GREEN << "Total Distance: " << totalDistance << " km\n";
            cout << "Ticket Fare: Rs. " << fare << RESET << "\n";
        } else {
            cout << RED << "Could not calculate fare. Please check station names.\n" << RESET;
        }
    }

    return 0;
}