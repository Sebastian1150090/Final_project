/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: [Sebastian A. Feliciano]
 * Partner: [Jazer Ramos Muniz]
 * Project: Final Project - Swing State County Results
 * Description: [A menu-driven program that loads, edits, searches, and analyzes county observations.]
 * Due Date: [12/2/2026]
 */

#include "observations.h" // Brings in the struct and the function prototypes
#include "utils.h" // Brings in the reusable pressAnyKey pause
#include <iostream> // Provides cin and cout
#include <iomanip> // Provides fixed and setprecision
#include <sstream> // Provides istringstream for checking one whole line
#include <string> // Provides string and getline
using namespace std; // Lets us write cout instead of std::cout

void selectionSort(double values[], int count); // Sorts the values from smallest to largest
double calculateMedian(const double sortedValues[], int count); // Finds the middle value of sorted values
void displayModes(const double sortedValues[], int count); // Prints the most repeated value or values
bool isWholeNumber(const string &text, int &value); // Accepts the text only when it is one whole number
void showHistogram(const Observation data[], int capacity); // Option 9: counts dem_share in 10-point ranges

int main() { // Starts the program
    Observation data[CAPACITY]; // Stores up to 100 county observations
    int count = 0; // Counts how many observations are occupied
    int choice = 0; // Stores the menu option
    int id = 0; // Stores an ID typed by the user
    bool found = false; // Tells us if an ID was found
    string line; // Stores one whole line typed by the user
    bool done = false; // Controls the menu loop

    while (!done) {
        cout << "\nCoRe Data Analyzer APPLICATION\n"; // Shows the title
        cout << "--------------------------\n";
        cout << "1. Display Data Frame\n"; // Shows option 1
        cout << "2. Display an observation\n"; // Shows option 2
        cout << "3. Add an observation\n"; // Shows option 3
        cout << "4. Delete an observation\n"; // Shows option 4
        cout << "5. Find observation by state\n"; // Shows option 5
        cout << "6. Find observation by county\n"; // Shows option 6
        cout << "7. Save observation to file\n"; // Shows option 7
        cout << "8. Load observation from file\n"; // Shows option 8
        cout << "9. Create Histogram (Bonus)\n"; // Shows option 9
        cout << "10. Calculate Measures of Central Tendency\n"; // Shows option 10
        cout << "11. Exit application\n"; // Shows option 11
        cout << "--------------------------\n";
        cout << "Enter option number: "; // Asks for a menu option

        if (!getline(cin, line)) { // Stops the program when input ends
            break;
        }
        if (!isWholeNumber(line, choice)) { // Checks that the whole line is one whole number
            choice = 0; // Sends bad input to the default case
        }

        switch (choice) {
            case 1: // Shows the table
                displayDataFrame(data, CAPACITY); // Prints every occupied observation
                pressAnyKey("");
                break; // Leaves the switch
            case 2: // Shows one observation by its ID
                cout << "\nDISPLAYING AN OBSERVATION\n";
                cout << "---------------------------------------------------\n";
                cout << "Enter the observation id: "; // Asks for the ID
                getline(cin, line); // Reads the whole ID line
                if (!isWholeNumber(line, id)) { // Checks that the whole line is one whole number
                    cout << "Invalid ID.\n"; // Reports bad input
                    pressAnyKey("");
                    break; // Leaves the switch
                }
                found = false; // Starts the search with no match
                cout << "---------------------------------------------------\n";
                for (int i = 0; i < CAPACITY; i++) { // Checks every slot
                    if (!data[i].isEmpty && data[i].id == id) { // Only occupied slots with this ID
                        cout << "ID : " << data[i].id << '\n'; // Shows the ID
                        cout << "STATE : " << data[i].state << '\n'; // Shows the state
                        cout << "COUNTY : " << data[i].county << '\n'; // Shows the county
                        cout << "TOTAL V : " << data[i].totalVotes << '\n'; // Shows total votes
                        cout << "DEM VOTES : " << data[i].demVotes << '\n'; // Shows Democratic votes
                        cout << "REP VOTES : " << data[i].repVotes << '\n'; // Shows Republican votes
                        cout << "DEM SHARE : " << fixed << setprecision(2) << data[i].demShare << '\n'; // Shows the share
                        found = true; // Remembers that we found it
                    }
                }
                if (!found) { // Checks if nothing matched
                    cout << "Did not find any observation with that id!\n"; // Reports no match
                }
                cout << "---------------------------------------------------\n";
                pressAnyKey("");
                break; // Leaves the switch
            case 3: // Adds a new observation
                addObservation(data, CAPACITY, count); // Asks for the data and stores it
                pressAnyKey("");
                break; // Leaves the switch
            case 4: // Deletes one observation
                deleteObservation(data, CAPACITY, count); // Empties the chosen slot
                pressAnyKey("");
                break; // Leaves the switch
            case 5: // Finds observations by state
                findByState(data, CAPACITY); // Prints every match
                pressAnyKey("");
                break; // Leaves the switch
            case 6: // Finds observations by county
                findByCounty(data, CAPACITY); // Prints every match
                pressAnyKey("");
                break; // Leaves the switch
            case 7: // Saves to the file
                cout << "\nSAVING TO FILE\n";
                cout << "---------------------------------------------------\n";
                if (saveToFile(data, CAPACITY, "swingStatesDF_50.csv")) { // Checks if it worked
                    cout << "Your observations were successfully saved!\n"; // Confirms the save
                } else { // Runs when the save failed
                    cout << "Could not save to file!\n"; // Reports the failure
                }
                cout << "---------------------------------------------------\n";
                pressAnyKey("");
                break; // Leaves the switch
            case 8: // Loads from the file
                cout << "\nLOADING FROM FILE\n";
                cout << "---------------------------------------------------\n";
                if (loadFromFile(data, CAPACITY, count, "swingStatesDF_50.csv")) { // Checks if it worked
                    cout << "Your observations were successfully loaded!\n"; // Confirms the load
                } else { // Runs when the load failed
                    cout << "Could not load file!\n"; // Reports the failure
                }
                cout << "---------------------------------------------------\n";
                pressAnyKey("");
                break; // Leaves the switch
            case 9: // Shows the histogram
                showHistogram(data, CAPACITY); // Draws the dem_share ranges
                break; // Leaves the switch
            case 10: { // Calculates mean, median, and mode for one column
                cout << "\nMEASURES OF CENTRAL TENDENCY BY COLUMN\n";
                cout << "---------------------------------------------------\n";
                cout << "Enter COLUMN name: "; // Asks which column to use
                string columnName; // Stores the column the user types
                getline(cin, columnName); // Reads the whole column name
                cout << "---------------------------------------------------\n";

                if (columnName != "total_votes" && columnName != "dem_votes"
                    && columnName != "rep_votes" && columnName != "dem_share") { // Checks the column name
                    cout << "The selected column name is not valid!\n"; // Reports the bad name
                } else {
                    double values[CAPACITY]; // Stores the chosen column for each observation
                    int valueCount = 0; // Counts the stored values
                    for (int i = 0; i < CAPACITY; i++) { // Checks every slot
                        if (!data[i].isEmpty) { // Only occupied slots
                            if (columnName == "total_votes") {
                                values[valueCount] = data[i].totalVotes;
                            } else if (columnName == "dem_votes") {
                                values[valueCount] = data[i].demVotes;
                            } else if (columnName == "rep_votes") {
                                values[valueCount] = data[i].repVotes;
                            } else {
                                values[valueCount] = data[i].demShare;
                            }
                            valueCount++; // Counts this value
                        }
                    }

                    if (valueCount == 0) { // Nothing to calculate
                        cout << "The Data Frame is empty!\n";
                    } else {
                        double mean = calculateMean(values, valueCount); // Averages the values before sorting
                        selectionSort(values, valueCount); // Sorts the copy from smallest to largest
                        double median = calculateMedian(values, valueCount); // Finds the middle value

                        cout << "COLUMN : " << columnName << '\n'; // Shows the column
                        cout << fixed << setprecision(2); // Two decimal places
                        cout << "MEAN : " << mean << '\n'; // Shows the mean
                        cout << "MEDIAN : " << median << '\n'; // Shows the median
                        cout << "MODE : "; // Starts the mode line
                        displayModes(values, valueCount); // Prints the mode or N/A
                    }
                }
                cout << "---------------------------------------------------\n";
                pressAnyKey("");
                break; // Leaves the switch
            }
            case 11: // Ends the program
                done = true; // Stops the menu loop
                break; // Leaves the switch
            default: // Runs for any other input
                pressAnyKey("Invalid option!"); // Pauses after an invalid menu selection
                break; // Leaves the switch
        }
    }

    cout << "Goodbye!" << endl; // Says goodbye after the menu loop ends
    return 0; // Ends the program successfully
}

bool isWholeNumber(const string &text, int &value) { // Accepts the text only when it is one whole number
    istringstream in(text); // Reads from the text
    int number = 0; // Stores the number we find
    if (!(in >> number)) { // Fails when the text does not start with a number
        return false;
    }
    in >> ws; // Skips spaces after the number
    if (!in.eof()) { // Rejects leftover text such as 3abc or 12.5
        return false;
    }
    value = number; // Accepts the number
    return true;
}

void selectionSort(double values[], int count) { // Sorts the values from smallest to largest
    for (int start = 0; start < count - 1; start++) { // One pass for each position that needs a value
        int minimumIndex = start; // Assumes the first unsorted value is the smallest
        for (int index = start + 1; index < count; index++) { // Looks through the rest of the values
            if (values[index] < values[minimumIndex]) { // Found a smaller value
                minimumIndex = index; // Remembers where it is
            }
        }
        double temporary = values[start]; // Saves the value at start before it is overwritten
        values[start] = values[minimumIndex]; // Puts the smallest value in place
        values[minimumIndex] = temporary; // Moves the old value to where the smallest one was
    }
}

double calculateMedian(const double sortedValues[], int count) { // Finds the middle value of sorted values
    if (count % 2 == 1) { // An odd count has one middle value
        return sortedValues[count / 2];
    }
    return (sortedValues[count / 2 - 1] + sortedValues[count / 2]) / 2.0; // Averages the two middle values
}

void displayModes(const double sortedValues[], int count) { // Prints the most repeated value or values
    int maximumFrequency = 0; // Stores the greatest number of repeats
    int index = 0; // Walks through the sorted values

    while (index < count) { // First pass: finds the greatest frequency
        double currentValue = sortedValues[index]; // The value this group is counting
        int frequency = 0; // Counts how many times it appears
        while (index < count && sortedValues[index] == currentValue) { // Equal values are next to each other
            frequency++;
            index++;
        }
        if (frequency > maximumFrequency) { // Keeps the greatest frequency
            maximumFrequency = frequency;
        }
    }

    if (maximumFrequency <= 1) { // No value repeats
        cout << "N/A\n";
        return;
    }

    bool first = true; // Tracks whether a value was printed yet
    index = 0; // Starts the second pass from the beginning
    while (index < count) { // Second pass: prints every value with the greatest frequency
        double currentValue = sortedValues[index]; // The value this group is counting
        int frequency = 0; // Counts how many times it appears
        while (index < count && sortedValues[index] == currentValue) {
            frequency++;
            index++;
        }
        if (frequency == maximumFrequency) { // Tied for the greatest frequency
            if (!first) {
                cout << ", "; // Separates tied values
            }
            cout << currentValue;
            first = false;
        }
    }
    cout << '\n'; // Ends the mode line
}

void showHistogram(const Observation data[], int capacity) { // Counts dem_share in 10-point ranges and draws stars
    int bins[10] = {0}; // Counts the observations in each range, 0-9 up to 90-100
    int total = 0; // Counts all occupied observations

    for (int i = 0; i < capacity; i++) { // Checks every slot
        if (!data[i].isEmpty) { // Only occupied slots
            int bin = static_cast<int>(data[i].demShare / 10); // Picks the range from the share
            if (bin > 9) { // A share of exactly 100 goes in the last range
                bin = 9;
            }
            bins[bin]++; // Counts this observation in its range
            total++; // Counts it in the total
        }
    }

    cout << "\nHISTOGRAM OF DEM_SHARE\n---------------------------------------------------\n";
    if (total == 0) { // Nothing to draw
        cout << "The Data Frame is empty!\n";
    } else {
        for (int b = 0; b < 10; b++) { // One line for each range
            int low = b * 10; // First value in the range
            int high = (b == 9) ? 100 : low + 9; // Last value in the range
            string label = to_string(low) + "-" + to_string(high); // Text such as 10-19
            cout << left << setw(9) << label << "| "; // Prints the label in a fixed-width column
            for (int k = 0; k < bins[b]; k++) { // One star for each observation
                cout << '*';
            }
            cout << " " << bins[b] << '\n'; // Shows the count at the end
        }
    }
    cout << "---------------------------------------------------\n";
    pressAnyKey(""); // Waits for Enter
}
