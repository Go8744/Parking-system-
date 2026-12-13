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
│   ├── VehicleManagement.cpp vehicle of each visit + vehicle records (add / update / delete / search)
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
│   ├── run_tests.sh          100 automated console test cases (+ 56 unit tests)
│   ├── unit_tests.cpp        unit tests of the core logic
│   ├── fixtures/             separate TEST data folders (never the operating data)
│   └── results/              Test_Results.md + full output of every test case
├── docs/                     analysis, proposal, design, pseudocode, flowcharts,
│                             traceability, Arabic learning guide, report drafts
├── build.bat                 Windows build (MinGW g++)
├── run.bat                   Windows start (switches to the project folder)
└── build.sh                  Linux / macOS / Git Bash build
```

The source files are UTF-8. Code and screen text are in English. **All comments are in Arabic** and explain the
reasoning behind the code.

---

## 2. Build and run on Windows

The program needs only standard C++ (C++11 or newer; C++17 recommended). It has no external libraries and no
machine-specific paths. **Always run it from the project folder**, because it reads the `data` folder relative to
the current directory.

> A step-by-step Arabic guide for getting the files, building, running a trial scenario and evaluating the user
> experience is in `docs/Windows_Trial_Guide_AR.md`.

### Option A — Double-click (MinGW g++, e.g. the one installed with Code::Blocks or MSYS2)
1. Double-click `build.bat` in the `SmartCampusParkingSystem` folder (or run it from *Command Prompt*).
2. Double-click `run.bat`. It switches to the project folder (so the program finds `data`) and keeps the window
   open at the end. Do not double-click `build\SmartParking.exe` directly: it would look for `data` inside `build`.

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

> Status: the build and all tests were run on **Linux** (g++ 13 and clang++ 18). The code was also compiled as a
> Windows program with MinGW-w64 g++ 13 (C++11 and C++17, no errors, no warnings), but the `.exe` was **not run on
> Windows**. Please try one option and report any problem.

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
Entry depends on the **Student ID only**. There is no vehicle ownership, no pre-registration and no limit on the
number of vehicles: at every entry the student types the plate and type of the vehicle being driven (own car,
a parent's car, a rented car). A vehicle cannot have two active assignments, and a student cannot either.

| # | Service | What it does |
|---|---|---|
| 1 | Enter Parking Building | Plate + type of today's vehicle → floor table → recommended floor (accept / other floor / switch type for permit holders) → **Pending** saved → entry card, **GATE OPEN** → simulated parking → **mandatory** Confirm Parking Location: type the space number (e.g. `7`) or full ID (`B01-F03-P07`) → **Parked**. The only other way out is `C` + `Y` (cancel; capacity returns). |
| 2 | Find My Vehicle | From your active assignment: plate, type, building, floor, space; optional map with your space marked `**`. An unconfirmed number is never invented. |
| 3 | Exit Parking Building | Releases a Parked space → **Released**, capacity returns |
| 4 | Vehicle Records | My Vehicles and Visits (from your own assignments), Add, Update, Delete, Search. Records with an active visit are locked; past visits keep their own plate/type copy. Not required for entry. |
| 5 | View Available Floors | Available capacity per floor for *this* student (Blocked / Unavailable for you / Available) |
| 6 | View Parking Map | 5 × 10 map per floor: `SA` `SO` `DA` `DO` `DX` `**` `--` |
| 7 | Search Parking Space | By Parking ID or by floor + number; never shows who parked there |
| 8 | View Parking Statistics | Totals, Pending, available capacity, occupancy rate, capacity utilization, per-floor table |
| 0 | Logout | Ends the session **only**; the parking assignment is kept |

If the program is closed before the space number is confirmed, the entry stays **Pending**. At the next login the
student is taken straight back to the confirmation screen (confirm or cancel). Pending is never cancelled by time.

### Maintenance Mode (technical tool, not a student service)
At the start screen type `M`, then the key **`CS210-B01`** (defined in `include/Constants.h`; this is a teaching
safeguard only, not real security). It provides:
- display spaces (all / available / occupied);
- add, update (type or location), and delete a parking space;
- view assignment records;
- data consistency check with a controlled availability rebuild.

Safety rules applied in Maintenance Mode:
- an occupied space cannot be deleted or changed;
- a type's capacity can never drop below its Parked + Pending count;
- Parking IDs are unique;
- floors are limited to 1–5 and space numbers to 1–50;
- the approved layout is a maximum: at most 40 Standard and 10 Accessible spaces per floor (a space can be deleted
  and re-added, never exceeded).

### Suggested 5-minute demonstration
1. `224000001` → **1** → plate `ABC 1234`, type Sedan → accept Floor 01 → *GATE OPEN*, Pending → confirmation
   screen appears at once → `7` → Parked.
2. **5**: Floor 01 shows 39 available (one capacity used, no double deduction after confirmation).
3. **2** → *VEHICLE FOUND* → `Y` → map with `07:**`.
4. **0** (logout) → `224000002` (permit) → **5**: sees the Accessible column; **6**: sees `DA` instead of `DX`.
5. Still as `224000002`: **1** → plate `ABC1234` → refused (the vehicle already has an active assignment) → `0`
   cancels the entry; nothing is saved.
6. `0` (logout) → `M` → `CS210-B01` → **4** → `B01-F01-P07` → refused (occupied).
7. Restart the program → `224000001` → **2**: the location survived the restart.
8. **3** → `Y` → *PARKING RELEASED*. Then log in as `224000003` and enter with `ABC1234`: allowed, the record is
   reused (no duplicate).

---

## 4. Data files

Each file uses one record per line, fields separated by `|`, `-` for an empty field, and `#` for comment lines.

| File | Format |
|---|---|
| `students.txt` | `StudentID|AccessiblePermit(Yes/No)` |
| `vehicles.txt` | `PlateNumber|VehicleType|LastStudentID` (last user, information only — not ownership) |
| `parking_spaces.txt` | `ParkingID|FloorNumber|ParkingNumber|ParkingType|Availability` |
| `parking_assignments.txt` | `AssignmentID|StudentID|PlateNumber|VehicleType|FloorNumber|ParkingType|ParkingID|EntryDate|EntryTime|ConfirmationDateTime|ReleaseDateTime|Status` |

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

Latest run: **100/100 console cases passed, 56/56 unit tests passed, 3 cases documented as not tested** (with
reasons). The save-failure tests need Linux (they run the program as a normal user on a read-only folder).

To regenerate the fixtures: `python3 tests/fixtures/make_fixtures.py`.

---

## 6. Known limitations (by design, within the agreed scope)

- **Not secure authentication.** Checking a Student ID against a local file is a teaching simulation of access
  control. There is no password, and there is no connection to KFU systems.
- **No real tracking.** The gate is text only, and the location shown is the number the student typed. There are
  no sensors, cameras or GPS.
- **Pending has no timeout** (approved decision). If the program is closed before confirmation, the Pending entry
  keeps its capacity and the student must confirm or cancel it at the next login.
- **Fixed array sizes.** The limits are 500 students, 2000 vehicle records, 250 spaces and 2000 assignment
  records. These are technical array limits, not per-student limits. When an array is full, the operation is
  refused with a message.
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
| `docs/Windows_Trial_Guide_AR.md` | (Arabic) getting the files, Windows build and run, trial scenario, usability sheet, untested cases |
| `docs/Requirements_Traceability.md` | Requirement → function → test → actual result |
| `docs/Arabic_Code_Guide.md` | (Arabic) step-by-step learning guide, possible instructor questions, exercises |
| `docs/Report_Draft_Sections.md` | Draft text for the report sections + references to verify |
