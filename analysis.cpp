/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: [Sebastian A. Feliciano] and [Jazer Ramos Muniz]
 * Project: Final Project - Swing State County Results
 * Description: [Shows, searches, and averages the county observations.]
 * Due Date: [12/2/2026]
 */

#include "observations.h" 
#include <iostream> 
#include <iomanip> 
#include <string> 
using namespace std; 

void printHeader() { // Prints the column names of the table
    cout << left << setw(5) << "ID" << setw(7) << "STATE" << setw(22) << "COUNTY"
         << setw(13) << "TOTAL VOTES" << setw(11) << "DEM VOTES" << setw(11) << "REP VOTES"
         << "DEM SHARE\n"; // Column titles
    cout << left << setw(5) << "---" << setw(7) << "-----" << setw(22) << "---------------"
         << setw(13) << "-----------" << setw(11) << "---------" << setw(11) << "---------"
         << "---------\n"; // Line under the titles
}

void printRow(const Observation &item) { // Prints one observation as one row of the table
    cout << left << setw(5) << item.id // ID column
         << left << setw(7) << item.state // State column
         << left << setw(22) << item.county // County column
         << left << setw(13) << item.totalVotes // Total votes column
         << left << setw(11) << item.demVotes // Democratic votes column
         << left << setw(11) << item.repVotes // Republican votes column
         << fixed << setprecision(2) << item.demShare << '\n'; // Share with two decimals
}

void printFooter() { // Prints the line that closes the table
    cout << "------------------------------------------------------------------------------\n";
}

void displayDataFrame(const Observation data[], int capacity) {
    int occupied = 0; 
    for (int i = 0; i < capacity; i++) { // Checks every slot
        if (!data[i].isEmpty) {
            occupied++;
        }
    }
    if (occupied == 0) { // Nothing to show
        cout << "The Data Frame is empty!\n";
        return;
    }

    printHeader(); // Prints the column names
    for (int i = 0; i < capacity; i++) { // Checks every slot
        if (!data[i].isEmpty) { // Skips empty slots
            printRow(data[i]); // Prints this observation
        }
    }
    printFooter(); // Closes the table
}

void findByState(const Observation data[], int capacity) {
    string state; // Stores the state typed by the user
    cout << "\nFINDING OBSERVATIONS BY STATE\n";
    cout << "---------------------------------------------------\n";
    cout << "Enter STATE name: ";
    getline(cin, state); // Reads the whole line
    cout << "---------------------------------------------------\n";

    int matches = 0; // Counts the observations that match
    for (int i = 0; i < capacity; i++) { // Checks every slot
        if (!data[i].isEmpty && data[i].state == state) { // Occupied slot with the same state
            if (matches == 0) { // Prints the header before the first match
                printHeader();
            }
            printRow(data[i]); // Prints this match
            matches++; // Counts it
        }
    }

    if (matches == 0) { // No observation matched
        cout << "Did not find any Observation with that state!\n";
    } else {
        printFooter(); // Closes the table
    }
}

void findByCounty(const Observation data[], int capacity) {
    string county; // Stores the county name typed by the user
    cout << "\nFINDING OBSERVATION BY COUNTY NAME\n";
    cout << "---------------------------------------------------\n";
    cout << "Enter the county name: ";
    getline(cin, county); // Reads the whole county name, including spaces
    cout << "---------------------------------------------------\n";

    int matches = 0;
    for (int i = 0; i < capacity; i++) { // Checks every slot
        if (!data[i].isEmpty && data[i].county == county) { // Occupied slot with the same county
            if (matches == 0) { // Prints the header before the first match
                printHeader();
            }
            printRow(data[i]); // Prints this match
            matches++; // Counts it
        }
    }

    if (matches == 0) { // No observation matched
        cout << "Did not find any observation associated with that county name!\n";
    } else {
        printFooter(); // Closes the table
    }
}

double calculateMean(const double values[], int count) {
    if (count == 0) { // Avoids dividing by zero
        return 0.0;
    }
    double total = 0.0; // Adds up every value
    for (int i = 0; i < count; i++) {
        total += values[i];
    }
    return total / count; // Sum divided by how many values there are
}
