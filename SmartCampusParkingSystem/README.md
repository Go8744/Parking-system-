# Smart Campus Parking System — Project 15

**King Faisal University** · College of Computer Science and Information Technology
**CS-210 Programming Methodologies** · Academic Year 2026–2027, First Semester · Instructor: Dr. Abed Iqbal

A C++ console simulation of one closed university parking building (B01, 5 floors, 250 spaces).
Students identify themselves with their Student ID. The system:

- detects automatically whether the student may use accessible parking;
- recommends the nearest suitable floor (searching from Floor 1);
- reserves **capacity** (not a specific space) before the gate opens;
- lets the student confirm the actual space after parking;
- helps the student find the vehicle later and release the space on exit.

> ## ⚠ Academic integrity notice
> This folder is an **AI-assisted educational reference model** prepared with Claude (an AI tool) to help the
> team understand the design. It is **not** the students' own submission. The use of AI tools must be disclosed
> according to the CS-210 policy, and each member's real contribution must be documented.
> See `docs/00_Phase1_Analysis_Report_AR.md` §9 for the suggested way to use it.

---

## 1. Folder structure

```
SmartCampusParkingSystem/
├── src/                      C++ source files (one file per functional module)
│   ├── main.cpp              program start, access loop, student menu
│   ├── StudentAccess.cpp     Student ID check, permit detection, student menu
│   ├── VehicleManagement.cpp add / update / delete / search / select vehicles
│   ├── ParkingManagement.cpp Parking ID, initial layout, space search, Maintenance Mode
│   ├── ParkingAssignment.cpp capacity, floor recommendation, Pending/Parked/Released,
│   │                         gate simulation, Find My Vehicle, exit
│   ├── Reports.cpp           text parking map and statistics
│   ├── FileManagement.cpp    load / save / backup / consistency check
│   └── Utilities.cpp         safe input, strings, date/time, screen formatting
├── include/
│   ├── Constants.h           every constant (building, capacities, file names)
│   ├── Structures.h          Student, Vehicle, ParkingSpace, ParkingAssignment, CapacityInfo, SystemData
│   └── Functions.h           all function prototypes grouped by module
├── data/                     operating data (initial state)
│   ├── students.txt          6 artificial Student IDs + accessible permit (read-only for the program)
│   ├── vehicles.txt          empty at first
│   ├── parking_spaces.txt    250 spaces (F1–F5: P01–P40 Standard, P41–P50 Accessible)
│   └── parking_assignments.txt empty at first
├── tests/
│   ├── run_tests.sh          90 automated console test cases (+ 49 unit tests)
│   ├── unit_tests.cpp        unit tests of the core logic
│   ├── fixtures/             separate TEST data folders (never the operating data)
│   └── results/              Test_Results.md + full output of every test case
├── docs/                     analysis, proposal, design, pseudocode, flowcharts,
│                             traceability, Arabic learning guide, report drafts
├── build.bat                 Windows build (MinGW g++)
└── build.sh                  Linux / macOS / Git Bash build
```

The source files are UTF-8. Code and screen text are in English. **All comments are in Arabic** and explain the
reasoning behind the code.

---

## 2. Build and run on Windows

The program needs only standard C++ (C++11 or newer; C++17 recommended). It has no external libraries and no
machine-specific paths. **Always run it from the project folder**, because it reads the `data` folder relative to
the current directory.

### Option A — Command line (MinGW g++, e.g. the one installed with Code::Blocks or MSYS2)
1. Open *Command Prompt* in the `SmartCampusParkingSystem` folder.
2. Run `build.bat`.
3. Run `build\SmartParking.exe`.

### Option B — Code::Blocks
1. *File → New → Project → Console application (C++)*, save it **inside** the `SmartCampusParkingSystem` folder.
2. Remove the generated `main.cpp`. Then *Project → Add files…* and add all files from `src/` and `include/`.
3. *Project → Build options → Search directories → Compiler → Add* `include`.
4. *Project → Build options → Compiler flags*: tick `-std=c++17` (or `-std=c++11`).
5. *Project → Properties → Build targets → Execution working dir*: the `SmartCampusParkingSystem` folder.
6. Build and run (F9).

### Option C — Dev-C++
1. *File → New → Project → Console Application (C++)*, save it in the project folder, and delete the generated `main.cpp`.
2. *Project → Add to project…* and add all `src/*.cpp` and `include/*.h`.
3. *Project → Project Options → Directories → Include Directories*: add `include`.
4. *Project Options → Parameters → C++ compiler*: `-std=c++11` (or newer).
5. Compile & Run. The executable must run with the project folder as the working directory, so put the `.dev` project file in that folder.

### Option D — Visual Studio
1. Create an *Empty Project (C++)*. Add the existing files from `src/` and `include/`.
2. *Project Properties → C/C++ → General → Additional Include Directories*: `$(ProjectDir)include` (adjust the path to the folder).
3. *C/C++ → Command Line → Additional Options*: `/utf-8` (reads the Arabic comments correctly).
4. *Debugging → Working Directory*: the `SmartCampusParkingSystem` folder.

### Linux / macOS / Git Bash
```bash
bash build.sh
./build/SmartParking
```

> Status: the build and all tests were run on **Linux** (g++ 13 and clang++ 18). The Windows steps above have
> **not yet been tested** by us. Please try one option and report any problem.

---

## 3. Using the program

### Start screen
```
Enter your Student ID:
  Simulation controls: [0] Shut down system   [M] Maintenance mode
```
- Registered IDs (artificial): `224000001` … `224000006`. `224000002` and `224000005` have an accessible permit.
- An **unregistered** ID → *Student Not Registered. Access Denied. Gate Closed.* → the program ends.
- Empty or wrongly formatted input (not 9 digits) is rejected; after 3 attempts access is denied.

### Student menu
| # | Service | What it does |
|---|---|---|
| 1 | Enter Parking Building | Select or register a vehicle → floor table → recommended floor (accept / other floor / switch type for permit holders) → **Pending** assignment saved → entry card, **GATE OPEN** |
| 2 | Confirm Parking Location | Enter the number of the space you parked in (e.g. `7`) or the full ID (`B01-F03-P07`) → **Parked** |
| 3 | Find My Vehicle | Shows building / floor / space; Pending shows only the floor; optional map with your space marked `**` |
| 4 | Exit Parking Building | Releases a Parked space or cancels a Pending entry → **Released**, capacity returns |
| 5 | Manage My Vehicles | Display, Add, Update (type or plate), Delete, Search — **own vehicles only** |
| 6 | View Available Floors | Available capacity per floor for *this* student (Blocked / Unavailable for you / Available) |
| 7 | View Parking Map | 5 × 10 map per floor: `SA` `SO` `DA` `DO` `DX` `**` `--` |
| 8 | Search Parking Space | By Parking ID or by floor + number; never shows the owner of a parked vehicle |
| 9 | View Parking Statistics | Totals, Pending, available capacity, occupancy rate, capacity utilization, per-floor table |
| 0 | Logout | Ends the session **only**; the parking assignment is kept |

### Maintenance Mode (technical tool, not a student service)
At the start screen type `M`, then the key **`CS210-B01`** (defined in `include/Constants.h`; this is a teaching
safeguard only, not real security). It provides:
- display spaces (all / available / occupied);
- add, update the type of, and delete a parking space;
- view assignment records;
- data consistency check with a controlled availability rebuild.

Safety rules applied in Maintenance Mode:
- an occupied space cannot be deleted or changed;
- a type's capacity can never drop below its Parked + Pending count;
- Parking IDs are unique;
- floors are limited to 1–5 and space numbers to 1–50.

### Suggested 5-minute demonstration
1. `224000001` → **1** → register `ABC 1234` → accept Floor 01 → see *GATE OPEN*, status Pending.
2. **6**: Floor 01 now shows 39 available (Pending consumed one capacity).
3. **2** → `7` → Parked. **6** again: still 39 (no double deduction).
4. **3** → *VEHICLE FOUND* → `Y` → map with `07:**`.
5. **0** (logout) → `224000002` (permit) → **6**: sees the Accessible column; **7**: sees `DA` instead of `DX`.
6. `0` → `M` → `CS210-B01` → **4** → `B01-F01-P07` → refused (occupied).
7. Restart the program → `224000001` → **3**: the location survived the restart.
8. **4** → `Y` → *PARKING RELEASED*.

---

## 4. Data files

Each file uses one record per line, fields separated by `|`, `-` for an empty field, and `#` for comment lines.

| File | Format |
|---|---|
| `students.txt` | `StudentID|AccessiblePermit(Yes/No)` |
| `vehicles.txt` | `PlateNumber|VehicleType|StudentID` |
| `parking_spaces.txt` | `ParkingID|FloorNumber|ParkingNumber|ParkingType|Availability` |
| `parking_assignments.txt` | `AssignmentID|StudentID|PlateNumber|FloorNumber|ParkingType|ParkingID|EntryDate|EntryTime|ConfirmationDateTime|ReleaseDateTime|Status` |

- Data is saved after every successful change. Each save writes a `.tmp` file first and then replaces the
  original file.
- Corrupt lines are ignored with a warning, and the original file is copied to `<file>.bak`.
- **`parking_assignments.txt` is the source of truth** for occupancy. The availability column in
  `parking_spaces.txt` is rebuilt from the Parked assignments at every start.
- To reset the operating data: restore the four files from Git (`git checkout -- data`).

---

## 5. Tests

```bash
bash tests/run_tests.sh      # Linux / macOS / Git Bash; Windows: use Git Bash
```
- The script builds the program and the unit tests.
- It runs every test case on a **copy** of a fixture folder in `tests/fixtures` and checks both the screen output
  and the saved files.
- It writes `tests/results/Test_Results.md` in the university table format
  (Test Case | Input | Expected Output | Actual Output | Result).

Latest run: **90/90 console cases passed, 49/49 unit tests passed, 3 cases documented as not tested** (with
reasons). The save-failure tests need Linux (they run the program as a normal user on a read-only folder).

To regenerate the fixtures: `python3 tests/fixtures/make_fixtures.py`.

---

## 6. Known limitations (by design, within the agreed scope)

- **Not secure authentication.** Checking a Student ID against a local file is a teaching simulation of access
  control. There is no password, and there is no connection to KFU systems.
- **No real tracking.** The gate is text only, and the location shown is the number the student typed. There are
  no sensors, cameras or GPS.
- **Pending has no timeout.** An unconfirmed Pending keeps its capacity until the student cancels it from
  *Exit Parking Building*.
- **Fixed array sizes.** The limits are 500 students, 500 vehicles, 250 spaces and 2000 assignment records.
  When the assignment log is full, new entries are refused.
- **One program instance at a time.** The program does not lock the data files.

## 7. Documentation index

| File | Content |
|---|---|
| `docs/00_Phase1_Analysis_Report_AR.md` | (Arabic) study report, conflicts, decisions, approvals needed, contribution proposal |
| `docs/Project_Proposal.md` | Proposal with the 8 official headings |
| `docs/Project_Design.md` | Problem analysis, functional requirements, program design, business rules |
| `docs/Data_Description.md` | Structures, arrays, files, relationships |
| `docs/Pseudocode.md` | Pseudocode that matches the implementation |
| `docs/Flowcharts.md` | Mermaid flowcharts (render on GitHub / mermaid.live) |
| `docs/Requirements_Traceability.md` | Requirement → function → test → actual result |
| `docs/Arabic_Code_Guide.md` | (Arabic) step-by-step learning guide, possible instructor questions, exercises |
| `docs/Report_Draft_Sections.md` | Draft text for the report sections + references to verify |
