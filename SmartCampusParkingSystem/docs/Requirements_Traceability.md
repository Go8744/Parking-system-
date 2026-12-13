# Requirements Traceability — Smart Campus Parking System

How to read the columns:
- **Status:** whether the requirement is implemented in the reference model.
- **Actual Test Result:** taken from the latest real run (`tests/results/Test_Results.md`: 100/100 console cases,
  56/56 unit tests, 3 cases not tested). Linux only.
- **Rubric Criterion:** **provisional**. The official rubric file (`CS-210 Course Project Rubric.xlsx`) was not
  available in this session, so this column uses the concept list in the project brief. Re-map i## A. Official requirements of Project 15

| Req ID | Official Requirement | Implementation (function / module) | Test Case(s) | Status | Actual Test Result | Rubric Criterion (provisional) |
|---|---|---|---|---|---|---|
| R-01 | Store parking details (ID, location, type, availability) | `ParkingSpace`; `buildLocationText`; `load/saveParkingSpaces` | TC-F01, TC-F02, TC-M02 | Implemented | PASS | Structures, File handling |
| R-02 | Store vehicle details (plate, type, owner/student ID) | `Vehicle` (`lastStudentID`, information only); plate and type snapshot in `ParkingAssignment`; `load/saveVehicles` | TC-V01, TC-V04, TC-V07 | Implemented | PASS | Structures, File handling |
| R-03 | Store assignment details (vehicle, parking ID, date/time) | `ParkingAssignment` (12 fields); `load/saveParkingAssignments` | TC-P01, TC-P07, TC-E02, TC-FL01 | Implemented | PASS | Structures, File handling |
| R-04 | Add new parking | `addParkingSpace`, `hasTypeQuota` (Maintenance Mode) | TC-M02–TC-M05 | Implemented | PASS | Functionality |
| R-05 | Add new vehicle | `readEntryVehicle` + `createPendingAssignment` (at entry, no pre-registration); `addVehicle` (Vehicle Records) | TC-V01–TC-V03, TC-V06–TC-V08, TC-V19–TC-V21 | Implemented | PASS | Functionality, Input validation |
| R-06 | Assign a vehicle to a parking space | `enterParkingBuilding`, `createPendingAssignment` (stage 1); mandatory `confirmParkingLocation`, `resumePendingEntry` (stage 2) | TC-P01–TC-P16, TC-F07–TC-F14, TC-V04, TC-V05 | Implemented | PASS | Functionality, Algorithms |
| R-07 | Release a parking space | `exitParkingBuilding`; `cancelPendingAssignment` | TC-E01–TC-E06, TC-P14 | Implemented | PASS | Functionality |
| R-08 | Update parking details | `updateParkingSpace` (type or location, within the 40/10 layout) | TC-M06–TC-M09, TC-M11 | Implemented | PASS | Functionality |
| R-09 | Update vehicle details | `updateVehicle` | TC-V09–TC-V12 | Implemented | PASS | Functionality |
| R-10 | Delete parking records | `deleteParkingSpace`, `canRemoveCapacity` | TC-M05, TC-M10–TC-M12 | Implemented | PASS | Functionality |
| R-11 | Delete vehicle records | `deleteVehicle` | TC-V13–TC-V15, TC-FL12 | Implemented | PASS | Functionality |
| R-12 | Show available / occupied parking spaces | `displayAvailableFloors`, `displayParkingMap`, `displayParkingSpacesList` | TC-F03–TC-F06, TC-FV05, TC-M13 | Implemented | PASS | Output / UI |
| R-13 | Search for a vehicle | `searchVehicle` (plate and type only), `findMyVehicle` (current student's active assignment) | TC-V16, TC-V17, TC-FV01–TC-FV04 | Implemented | PASS | Functionality, Strings |
| R-14 | Search for a parking space | `searchParkingSpace` (by ID, by floor + number) | TC-FV05 (search by ID and by floor + number; occupant hidden) | Implemented | PASS | Functionality |
| R-15 | Display parking information | `displayParkingInformation`, `displayParkingStatistics`, `displayFloorMap` | TC-F02, TC-F15, TC-FV05 | Implemented | PASS | Output / UI |

## B. Project-vision requirements (team brief and approved decisions)

| Req ID | Requirement | Implementation | Test Case(s) | Status | Actual Result |
|---|---|---|---|---|---|
| V-01 | Student ID access; unregistered → denied, gate closed, program ends | `studentAccessScreen` | TC-A01, TC-A03–TC-A06, TC-A09 | Implemented | PASS |
| V-02 | Automatic accessible-permit detection; not editable by the student | `hasAccessiblePermit` field; no write path | TC-A02, TC-A08, TC-NT01 | Implemented | PASS (TC-NT01: no UI path exists, so not testable — by design) |
| V-03 | Accessible spaces protected (recommendation, floor choice, confirmation, map) | `canUseParkingType`, `validateParkingConfirmation`, `getMapCode` | TC-F07, TC-F10, TC-F11, TC-P11, TC-P12, TC-FV05 | Implemented | PASS |
| V-04 | Nearest suitable floor from Floor 1; free choice of floor | `recommendForStudent`, `chooseFloorAndType` | TC-F03–TC-F06, TC-F13, TC-F14 | Implemented | PASS |
| V-05 | Blocked vs "unavailable for this student" floors | `getFloorStatusForStudent` | TC-F05, TC-F06, unit tests | Implemented | PASS |
| V-06 | Capacity per floor and type = Total − Parked − Pending; never exceeded | `getCapacityInfo` | TC-F08, TC-P02, TC-P03, unit tests | Implemented | PASS |
| V-07 | Pending → Parked without double deduction | `confirmParkingLocation` | TC-P07, unit test | Implemented | PASS |
| V-08 | Gate opens only after capacity + successful save | `createPendingAssignment` | TC-F10, TC-F12, TC-FL07, TC-FL09 | Implemented | PASS |
| V-09 | Find My Vehicle (Parked / unconfirmed / none), from the active assignment | `findMyVehicle` | TC-FV01–TC-FV04 | Implemented | PASS |
| V-10 | Logout does not release parking | `runStudentSession` | TC-E05 | Implemented | PASS |
| V-11 | Data survives restart (Pending, Parked, history) | `loadAllData` | TC-FL01, TC-P06, TC-E05 | Implemented | PASS |
| V-12 | File errors: missing, empty, corrupt, duplicates, write failure | `FileManagement.cpp` | TC-FL02–TC-FL12 | Implemented | PASS |
| V-13 | No array overflow | capacity checks, `splitLine` | TC-FL07, TC-V21, unit test | Implemented | PASS |
| V-14 | Privacy: no other student's vehicle data | search / map / info functions | TC-V05, TC-V08, TC-V16, TC-V18, TC-FV05 | Implemented | PASS |
| V-15 | Statistics: occupancy vs capacity utilization; no division by zero | `displayParkingStatistics`, `calculatePercentage` | TC-F15, unit test, TC-NT02 | Implemented | PASS (0-space case: unit test only) |
| V-16 | Arabic teaching comments in every file | all `src/*.cpp`, `include/*.h` | review | Implemented | — |
| V-17 | Builds and runs on Windows | `build.bat`, `run.bat`, README §2, `Windows_Trial_Guide_AR.md` | TC-NT03 | Compiles for Windows (MinGW-w64 cross-compile, no warnings) | **Run on Windows not tested** |
| V-18 | Entry depends on Student ID only: no vehicle ownership, no pre-registration, no per-student vehicle limit | `readEntryVehicle`, `createPendingAssignment` | TC-V01, TC-V04, TC-V06 | Implemented | PASS |
| V-19 | One active assignment per student and per vehicle | `findActiveAssignmentByStudent/ByPlate`, `createPendingAssignment` | TC-V05, TC-P16 | Implemented | PASS |
| V-20 | Mandatory confirmation of the parking number (no return to the menu; explicit cancel only) | `enterParkingBuilding`, `confirmParkingLocation`, `cancelPendingAssignment` | TC-P01, TC-P04, TC-P05, TC-P14, TC-P15 | Implemented | PASS |
| V-21 | Unfinished Pending restored after closing the program, never auto-cancelled | `resumePendingEntry`, `loadParkingAssignments` | TC-P06, TC-P08, TC-FV02 | Implemented | PASS |
| V-22 | Approved layout kept (B01, 5 × 50, 40 Standard + 10 Accessible per floor) | `Constants.h`, `hasTypeQuota`, `loadParkingSpaces` | TC-F01, TC-F02, TC-M05–TC-M07, TC-M09, TC-M16, unit tests | Implemented | PASS |
| V-23 | Vehicle edits/deletes never corrupt past or active assignments | snapshot of plate and type in `ParkingAssignment`; lock while active | TC-V10, TC-V11, TC-V14, TC-V15 | Implemented | PASS |

tions written | **Not tested** |

## C. CS-210 concepts → evidence (provisional rubric mapping)

| Concept | Where to show it in the discussion |
|---|---|
| Structures | `Structures.h` (6 structures) |
| Arrays | `SystemData` arrays; shift insert/delete in `removeVehicleAt` / `insertVehicleAt` / `insertParkingSpaceSorted` |
| Functions, parameters, return values | `recommendForStudent(…, int& floor, string& type)`; `validateParkingConfirmation` returns an error string; `getCapacityInfo` returns a structure |
| Selection | `getFloorStatusForStudent` (if / else); all menus (switch) |
| Loops | nested `for` in `initializeDefaultSpaces` and `displayFloorMap`; `while (getline…)` in the loaders |
| Strings | `normalizePlate`, `parseParkingID`, `splitLine`, `trim` |
| File handling | `FileManagement.cpp` (`ifstream`, `ofstream`, temporary file, backup) |
| Input validation | `Utilities.cpp` (`readInteger`, `readYesNo`) and per-field checks in the loaders |
| Testing and debugging | `tests/run_tests.sh`, `tests/unit_tests.cpp`, `tests/results/Test_Results.md` |
