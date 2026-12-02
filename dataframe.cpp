/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: [Sebastian A. Feliciano] and [Jazer Ramos Muniz] 
 * Project: Final Project - Swing State County Results
 * Description: [Adds, deletes, saves, and loads county observations.]
 * Due Date: [12/2/2026]
 */

#include "observations.h" // Brings in the struct and the prototypes
#include <iostream> 
#include <iomanip> 
#include <sstream> 
#include <fstream> 
#include <cstdlib> 
using namespace std; 

int findIndexById(const Observation data[], int capacity, int id) { // Finds an occupied slot by its ID
    for (int i = 0; i < capacity; i++) { // Checks every slot
        if (!data[i].isEmpty && data[i].id == id) { // Only occupied slots count
            return i; // Returns the slot number
        }
    }
    return -1; // No occupied slot has this ID
}

bool parseWholeInt(const string &text, int &value) { // Accepts the text only when it is one whole number
    istringstream in(text); // Reads from the text
    int number = 0; 
    if (!(in >> number)) { // Fails when the text does not start with a number
        return false;
    }
    in >> ws; // Skips spaces after the number
    if (!in.eof()) { // Rejects leftover text such as 12abc or 12.5
        return false;
    }
    value = number; // Accepts the number
    return true;
}

bool parseDecimal(const string &text, double &value) { // Accepts the text only when it is one decimal number
    istringstream in(text); // Reads from the text
    double number = 0.0; 
    if (!(in >> number)) { // Fails when the text does not start with a number
        return false;
    }
    in >> ws; // Skips spaces after the number
    if (!in.eof()) { // Rejects leftover text such as 50abc
        return false;
    }
    value = number; // Accepts the number
    return true;
}

int readWholeNumber(const string &prompt, bool mustBeZeroOrMore) { // Asks until the user types a valid whole number
    string line; // Stores the whole line typed
    int value = 0; 
    while (true) {
        cout << prompt; // Shows the prompt
        if (!getline(cin, line)) { // Stops the program if input ends
            exit(0);
        }
        if (parseWholeInt(line, value) && (!mustBeZeroOrMore || value >= 0)) { // Checks format and minimum
            return value; // Gives back the accepted number
        }
        if (mustBeZeroOrMore) {
            cout << "Invalid input. Enter a whole number of 0 or more.\n";
        } else {
            cout << "Invalid input. Enter a whole number.\n";
        }
    }
}

double readShare(const string &prompt) { // Asks until the user types a number from 0 to 100
    string line; // Stores the whole line typed
    double value = 0.0; 
    while (true) {
        cout << prompt; // Shows the prompt
        if (!getline(cin, line)) { // Stops the program if input ends
            exit(0);
        }
        if (parseDecimal(line, value) && value >= 0.0 && value <= 100.0) { // Checks format and range
            return value; // Gives back the accepted share
        }
        cout << "Invalid input. Enter a number from 0 to 100.\n";
    }
}

string readText(const string &prompt) { // Asks until the user types text that is not empty
    string line; // Stores the whole line typed
    while (true) {
        cout << prompt; // Shows the prompt
        if (!getline(cin, line)) { // Stops the program if input ends
            exit(0);
        }
        if (line.find_first_not_of(" \t") != string::npos) { // Checks that something other than spaces was typed
            return line; // Gives back the text
        }
        cout << "This field cannot be empty. Try again.\n";
    }
}

void addObservation(Observation data[], int capacity, int &count) {
    cout << "\nADDING AN OBSERVATION\n"; // Shows the section title
    cout << "---------------------------------------------------\n"; // Separates the title from the input

    int slot = -1; 
    for (int i = 0; i < capacity; i++) { // Checks every slot
        if (data[i].isEmpty) { // Found a free slot
            slot = i; // Saves its position
            break; // Stops looking
        }
    }
    if (slot == -1) { // No free slot is left
        cout << "Your Data frame is full!\n"; // Explains the problem
        cout << "---------------------------------------------------\n";
        return; 
    }

    Observation candidate; // Holds the new observation until every field is valid
    candidate.id = readWholeNumber("Enter observation id : ", false); // Reads the ID
    if (findIndexById(data, capacity, candidate.id) != -1) { // Checks for a duplicate ID
        cout << "An observation with ID " << candidate.id << " already exists. No observation was added.\n";
        cout << "---------------------------------------------------\n";
        return; 
    }
    candidate.state = readText("Enter state : "); // Reads the state
    candidate.county = readText("Enter county : "); // Reads the county, including spaces
    candidate.totalVotes = readWholeNumber("Enter total votes : ", true); // Reads total votes
    candidate.demVotes = readWholeNumber("Enter dem votes : ", true); // Reads Democratic votes
    candidate.repVotes = readWholeNumber("Enter rep votes : ", true); // Reads Republican votes
    candidate.demShare = readShare("Enter dem share : "); // Reads the Democratic share

    candidate.isEmpty = false; // Marks the observation as occupied
    data[slot] = candidate; // Stores the finished observation in the slot
    count++; // Adds one to the number of observations

    cout << "---------------------------------------------------\n";
    cout << candidate.county << " was added successfully!\n"; // Confirms the add
    cout << "Observation ID: " << candidate.id << '\n'; // Shows the ID that was stored
    cout << "---------------------------------------------------\n";
}

void deleteObservation(Observation data[], int capacity, int &count) {
    cout << "\nDELETING AN OBSERVATION\n"; // Shows the section title
    cout << "---------------------------------------------------\n";
    int id = readWholeNumber("Enter observation id: ", false); // Reads the ID to delete
    cout << "---------------------------------------------------\n";

    int slot = findIndexById(data, capacity, id); // Finds the matching slot
    if (slot == -1) { // No occupied observation has this ID
        cout << "Did not find observation with that id!\n";
    } else {
        cout << "Deleting " << data[slot].state << ", " << data[slot].county
             << ", " << data[slot].totalVotes << "...\n"; // Shows what is being deleted
        data[slot].isEmpty = true; // Marks the slot as available again
        count--; // Removes one from the number of observations
        cout << "Done!\n";
    }
    cout << "---------------------------------------------------\n";
}

bool saveToFile(const Observation data[], int capacity, const string &filename) {
    ofstream output(filename); // Opens the file and replaces its contents
    if (!output) { // Could not open the file
        return false;
    }
    output << "id,state,county,total_votes,dem_votes,rep_votes,dem_share\n"; // Writes the header first
    for (int i = 0; i < capacity; i++) { // Checks every slot
        if (!data[i].isEmpty) { // Saves only occupied observations
            output << data[i].id << ',' << data[i].state << ',' << data[i].county << ','
                   << data[i].totalVotes << ',' << data[i].demVotes << ',' << data[i].repVotes << ','
                   << fixed << setprecision(2) << data[i].demShare << '\n'; // Keeps two decimals for the share
        }
    }
    output.close(); // Finishes the write
    return static_cast<bool>(output); // False if a write error happened
}

bool loadFromFile(Observation data[], int capacity, int &count, const string &filename) {
    ifstream input(filename); // Opens the file for reading
    if (!input) { // Could not open the file
        return false; // Keeps the current data unchanged
    }

    Observation loaded[CAPACITY] = {}; // Builds the new data separately so a bad file changes nothing
    string line; // Stores one line of the file
    getline(input, line); // Skips the header row
    int loadedCount = 0; // Counts the observations read so far

    while (getline(input, line)) { // Reads one line at a time
        if (!line.empty() && line[line.size() - 1] == '\r') { // Removes the extra character from Windows line endings
            line = line.substr(0, line.size() - 1);
        }
        if (line.empty()) { // Skips blank lines
            continue;
        }
        if (loadedCount == capacity) { // The array is full
            cout << "Only the first " << capacity << " observations were loaded. The rest were not loaded.\n";
            break; // Stops reading more rows
        }

        istringstream row(line); // Reads the fields of this line
        string idText, state, county, totalText, demText, repText, shareText; // Holds each field as text
        if (!getline(row, idText, ',') || !getline(row, state, ',') || !getline(row, county, ',')
            || !getline(row, totalText, ',') || !getline(row, demText, ',')
            || !getline(row, repText, ',') || !getline(row, shareText)) {
            return false; // A row is missing fields
        }

        Observation candidate; // Holds this row until every field is valid
        if (!parseWholeInt(idText, candidate.id) || !parseWholeInt(totalText, candidate.totalVotes)
            || !parseWholeInt(demText, candidate.demVotes) || !parseWholeInt(repText, candidate.repVotes)
            || !parseDecimal(shareText, candidate.demShare)) {
            return false; // A number is not valid
        }
        if (state.empty() || county.empty() || candidate.totalVotes < 0 || candidate.demVotes < 0
            || candidate.repVotes < 0 || candidate.demShare < 0.0 || candidate.demShare > 100.0) {
            return false; // A value is outside the allowed range
        }
        if (findIndexById(loaded, capacity, candidate.id) != -1) { // Checks for a repeated ID in the file
            return false;
        }

        candidate.state = state; // Stores the state
        candidate.county = county; // Stores the county
        candidate.isEmpty = false; // Marks the observation as occupied
        loaded[loadedCount] = candidate; // Puts it in the next free slot
        loadedCount++; // Counts this observation
    }

    if (input.bad()) { // A read error happened in the middle of the file
        return false;
    }

    for (int i = 0; i < capacity; i++) { // Copies every slot, including empty ones
        data[i] = loaded[i];
    }
    count = loadedCount; // Updates the number of observations
    return true; // Load finished
}
