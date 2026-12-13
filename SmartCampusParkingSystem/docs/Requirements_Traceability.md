# Requirements Traceability — Smart Campus Parking System

How to read the columns:
- **Status:** whether the requirement is implemented in the reference model.
- **Actual Test Result:** taken from the latest real run (`tests/results/Test_Results.md`: 90/90 console cases,
  49/49 unit tests).
- **Rubric Criterion:** **provisional**. The official rubric file (`CS-210 Course Project Rubric.xlsx`) was not
  available in this session, so this column uses the concept list in the project brief. Re-map it once the rubric
  is provided.

## A. Official requirements of Project 15

| Req ID | Official Requirement | Implementation (function / module) | Test Case(s) | Status | Actual Test Result | Rubric Criterion (provisional) |
|---|---|---|---|---|---|---|
| R-01 | Store parking details (ID, location, type, availability) | `ParkingSpace`; `buildLocationText`; `load/saveParkingSpaces` | TC-F01, TC-F02, TC-M02 | Implemented | PASS | Structures, File handling |
| R-02 | Store vehicle details (plate, type, owner ID) | `Vehicle`; `addVehicle`; `load/saveVehicles` | TC-V01, TC-V02 | Implemented | PASS | Structures, File handling |
| R-03 | Store assignment details (vehicle, parking ID, date/time) | `ParkingAssignment`; `load/saveParkingAssignments` | TC-P01, TC-P04, TC-E02, TC-FL01 | Implemented | PASS | Structures, File handling |
| R-04 | Add new parking | `addParkingSpace` (Maintenance Mode) | TC-M02, TC-M03, TC-M04 | Implemented | PASS | Functionality |
| R-05 | Add new vehicle | `addVehicle`, `chooseVehicleForEntry` | TC-V01, TC-V03, TC-V04, TC-V17, TC-V18 | Implemented | PASS | Functionality, Input validation |
| R-06 | Assign a vehicle to a parking space | `enterParkingBuilding`, `createPendingAssignment` (stage 1); `confirmParkingLocation` (stage 2) | TC-P01–TC-P15, TC-F07–TC-F14 | Implemented | PASS | Functionality, Algorithms |
| R-07 | Release a parking space | `exitParkingBuilding` | TC-E01–TC-E06, TC-P11 | Implemented | PASS | Functionality |
| R-08 | Update parking details | `updateParkingSpace` (type; location is identity) | TC-M05, TC-M08 | Implemented (type only — pending team approval) | PASS | Functionality |
| R-09 | Update vehicle details | `updateVehicle` | TC-V08–TC-V11 | Implemented | PASS | Functionality |
| R-10 | Delete parking records | `deleteParkingSpace`, `canRemoveCapacity` | TC-M06, TC-M07, TC-M08 | Implemented | PASS | Functionality |
| R-11 | Delete vehicle records | `deleteVehicle` | TC-V12, TC-V13, TC-V14 | Implemented | PASS | Functionality |
| R-12 | Show available / occupied parking spaces | `displayAvailableFloors`, `displayParkingMap`, `displayParkingSpacesList` | TC-F03–TC-F06, TC-FV05, TC-M09 | Implemented | PASS | Output / UI |
| R-13 | Search for a vehicle | `searchMyVehicles`, `findMyVehicle` (own vehicles only) | TC-V15, TC-V16, TC-FV01–TC-FV04 | Implemented | PASS | Functionality, Strings |
| R-14 | Search for a parking space | `searchParkingSpace` (by ID, by floor + number) | TC-FV05 (search by ID and by floor + number; occupant hidden) | Implemented | PASS | Functionality |
| R-15 | Display parking information | `displayParkingInformation`, `displayParkingStatistics`, `displayFloorMap` | TC-F02, TC-F15, TC-FV05 | Implemented | PASS | Output / UI |

## B. Project-vision requirements (team brief)

| Req ID | Requirement | Implementation | Test Case(s) | Status | Actual Result |
|---|---|---|---|---|---|
| V-01 | Student ID access; unregistered → denied, gate closed, program ends | `studentAccessScreen` | TC-A01, TC-A03–TC-A06, TC-A09 | Implemented | PASS |
| V-02 | Automatic accessible-permit detection; not editable by the student | `hasAccessiblePermit` field; no write path | TC-A02, TC-A08, TC-NT01 | Implemented | PASS (TC-NT01: no UI path exists, so not testable — by design) |
| V-03 | Accessible spaces protected (recommendation, floor choice, confirmation, map) | `canUseParkingType`, `validateParkingConfirmation`, `getMapCode` | TC-F07, TC-F10, TC-F11, TC-P09, TC-P10, TC-FV05 | Implemented | PASS |
| V-04 | Nearest suitable floor from Floor 1; free choice of floor | `recommendForStudent`, `chooseFloorAndType` | TC-F03–TC-F06, TC-F13, TC-F14 | Implemented | PASS |
| V-05 | Blocked vs "unavailable for this student" floors | `getFloorStatusForStudent` | TC-F05, TC-F06, unit tests | Implemented | PASS |
| V-06 | Capacity per floor and type = Total − Parked − Pending; never exceeded | `getCapacityInfo` | TC-F08, TC-P02, TC-P03, unit tests | Implemented | PASS |
| V-07 | Pending → Parked without double deduction | `confirmParkingLocation` | TC-P05, TC-P14, unit test | Implemented | PASS |
| V-08 | Gate opens only after capacity + successful save | `createPendingAssignment` | TC-F10, TC-F12, TC-FL07, TC-FL09 | Implemented | PASS |
| V-09 | Find My Vehicle (Parked / Pending / not parked / none) | `findMyVehicle` | TC-FV01–TC-FV04 | Implemented | PASS |
| V-10 | Logout does not release parking | `runStudentSession` | TC-E05 | Implemented | PASS |
| V-11 | Data survives restart (Pending, Parked, history) | `loadAllData` | TC-FL01, TC-E05 | Implemented | PASS |
| V-12 | File errors: missing, empty, corrupt, duplicates, write failure | `FileManagement.cpp` | TC-FL02–TC-FL11 | Implemented | PASS |
| V-13 | No array overflow | capacity checks, `splitLine` | TC-FL07, TC-V18, unit test | Implemented | PASS |
| V-14 | Privacy: no other student's vehicle data | search / map / info functions | TC-V04, TC-V16, TC-FV05 | Implemented | PASS |
| V-15 | Statistics: occupancy vs capacity utilization; no division by zero | `displayParkingStatistics`, `calculatePercentage` | TC-F15, unit test, TC-NT02 | Implemented | PASS (0-space case: unit test only) |
| V-16 | Arabic teaching comments in every file | all `src/*.cpp`, `include/*.h` | review | Implemented | — |
| V-17 | Builds and runs on Windows | `build.bat`, README §2 | TC-NT03 | Instructions written | **Not tested** |

## C. CS-210 concepts → evidence (provisional rubric mapping)

| Concept | Where to show it in the discussion |
|---|---|
| Structures | `Structures.h` (6 structures) |
| Arrays | `SystemData` arrays; index array in `getStudentVehicles`; shift insert/delete in `removeVehicleAt` / `insertParkingSpaceSorted` |
| Functions, parameters, return values | `recommendForStudent(…, int& floor, string& type)`; `validateParkingConfirmation` returns an error string; `getCapacityInfo` returns a structure |
| Selection | `getFloorStatusForStudent` (if / else); all menus (switch) |
| Loops | nested `for` in `initializeDefaultSpaces` and `displayFloorMap`; `while (getline…)` in the loaders |
| Strings | `normalizePlate`, `parseParkingID`, `splitLine`, `trim` |
| File handling | `FileManagement.cpp` (`ifstream`, `ofstream`, temporary file, backup) |
| Input validation | `Utilities.cpp` (`readInteger`, `readYesNo`) and per-field checks in the loaders |
| Testing and debugging | `tests/run_tests.sh`, `tests/unit_tests.cpp`, `tests/results/Test_Results.md` |
