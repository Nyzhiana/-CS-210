// Nyzhiana Hicks | CS 210 Project Three
// AI assistance: ChatGPT supported code development and testing.
#include "GroceryTracker.h"
#include <iostream>
#include <sstream>
#include <string>

int main() {
    GroceryTracker tracker;
    // Load purchase records and create the backup before showing the menu.
    if (!tracker.load("CS210_Project_Three_Input_File.txt")) {
        std::cerr << "Unable to read grocery input file.\n";
        return 1;
    }
    if (!tracker.backup("frequency.dat")) {
        std::cerr << "Unable to create frequency.dat.\n";
        return 1;
    }
    std::string line;
    while (true) {
        std::cout << "\nCorner Grocer Item Tracker\n"
                  << "1. Search for an item\n2. Display all frequencies\n"
                  << "3. Display histogram\n4. Exit\nEnter choice: ";
        if (!std::getline(std::cin, line)) break;
        std::istringstream input(line);
        int choice;
        char extra;
        // Reject nonnumeric, out-of-range, or mixed input.
        if (!(input >> choice) || (input >> extra) || choice < 1 || choice > 4) {
            std::cout << "Invalid choice. Enter 1 through 4.\n";
            continue;
        }
        switch (choice) {
        case 1: {
            std::cout << "Enter grocery item: ";
            if (!std::getline(std::cin, line)) return 0;
            std::istringstream search(line);
            std::string item;
            if (!(search >> item) || (search >> extra)) {
                std::cout << "Enter one grocery item.\n";
                break;
            }
            std::cout << item << ": " << tracker.frequency(item) << '\n';
            break;
        }
        case 2: tracker.printList(); break;
        case 3: tracker.printHistogram(); break;
        case 4: std::cout << "Goodbye!\n"; return 0;
        }
    }
    return 0;
}
