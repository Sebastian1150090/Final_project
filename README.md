# CoRe Data Analyzer

COEN 2210 Final Project - Swing State County Results

**Student:** Sebastian A. Feliciano
**Partner:** Jazer Ramos Muniz
**Due date:** December 2, 2026

## Description

CoRe Data Analyzer is a menu-driven C++ program that loads, displays, searches, edits, saves, and analyzes county election results from Pennsylvania (PA), Ohio (OH), and Florida (FL). Observations are stored in an array of up to 100 `Observation` structures.

## Files

| File | Purpose |
|---|---|
| `main.cpp` | Menu loop, option selection, and the statistics functions |
| `dataframe.cpp` | Load, save, add, delete, and input validation |
| `analysis.cpp` | Display table, search by state and county, and mean |
| `utils.cpp` / `utils.h` | Reusable helpers from the Basic Integer Calculator sample, including the Enter pause (`pressAnyKey`) |
| `observations.h` | The `Observation` structure, `CAPACITY`, and function prototypes |
| `swingStatesDF_50.csv` | The data file used by the program |

## Compiling and Running in VS Code

Open the `Final_project` folder in VS Code (**File > Open Folder**), then open the terminal (**Terminal > New Terminal**). The terminal must be open in the `Final_project` folder, and `swingStatesDF_50.csv` must be in the same folder.

### Windows

Compile:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp dataframe.cpp analysis.cpp utils.cpp -o core_data_analyzer.exe
```

Run:

```powershell
.\core_data_analyzer.exe
```

### Mac

Compile:

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp dataframe.cpp analysis.cpp utils.cpp -o core_data_analyzer
```

Run:

```bash
./core_data_analyzer
```

All four `.cpp` files must be compiled together. Compiling only `main.cpp` will fail because the functions are defined in the other files.

## Using the Program

The menu has 11 options:

1. Display Data Frame
2. Display an observation (by ID)
3. Add an observation
4. Delete an observation (by ID)
5. Find observations by state
6. Find observations by county
7. Save observation to file
8. Load observation from file
9. Create Histogram (Bonus; counts dem_share in 10-point ranges)
10. Calculate Measures of Central Tendency (mean, median, and mode for `total_votes`, `dem_votes`, `rep_votes`, or `dem_share`)
11. Exit application

Start with option 8 to load the data before using the other options. Option 7 overwrites `swingStatesDF_50.csv`, so save only when you intend to change the file.

Press Enter after each operation to return to the menu.
