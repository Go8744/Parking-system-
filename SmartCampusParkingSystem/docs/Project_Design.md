# Project Design — Smart Campus Parking System

This document follows the CS-210 design headings:
1. Problem Analysis
2. Functional Requirements
3. Program Design
4. Pseudocode (see `Pseudocode.md`)
5. Flowcharts (see `Flowcharts.md`)
6. Data Description (see `Data_Description.md`)

Everything described here matches the reference implementation in `src/`.

---

## 1. Problem Analysis

**Context.** The project simulates one closed parking building (B01) with 5 floors × 50 spaces. Each floor starts
with 40 Standard and 10 Accessible spaces. The only normal user is the student.

**Core difficulty.** Two needs pull in opposite directions:
- the system must never let more vehicles in than there are suitable spaces;
- the student should be free to choose any free space after entering.

Assigning a specific space at the gate would solve the first need but break the second.

**Solution idea — two-stage assignment.**
| Stage | When | What is recorded | Effect on capacity |
|---|---|---|---|
| 1. Capacity reservation | at the gate | floor + parking type, status **Pending** | −1 for that floor/type |
| 2. Location confirmation | after parking | actual Parking ID, status **Parked** | none (already counted) |
| Release | on exit | status **Released** | +1 (no longer counted) |

`Available = Total − Parked − Pending`, computed for each floor and each type from the records themselves.

**Inputs:** Student ID, plate number, vehicle type, menu choices, floor, parking type, parking number, Y/N answers.
**Outputs:** access decision, floor table, recommendation, entry / confirmation / release cards, vehicle location,
map, statistics, and updated data files.
**Constraints:** C++ console, standard library only, structures and arrays, text files, and no personal data beyond
the Student ID and the permit flag.

---

## 2. Functional Requirements

| ID | Requirement | Official item |
|---|---|---|
| FR-01 | Load students, vehicles, parking spaces and assignments from files at start-up. On first run, create the 250-space layout. | Store details |
| FR-02 | Grant access only to registered Student IDs. Reject empty or invalid input without crashing. Deny unregistered IDs and keep the gate closed. | — |
| FR-03 | Detect the accessible permit automatically from the student record. Students cannot change it. | — |
| FR-04 | Register a vehicle (plate, type) linked to the logged-in student. Plates are unique after normalization. | Add vehicle |
| FR-05 | Display, search, update (type, or plate when no active assignment) and delete (when no active assignment) the student's own vehicles. | Update / Delete / Search vehicle |
| FR-06 | Calculate the available capacity of each floor and type from the records. | Show available spaces |
| FR-07 | Show each floor's status for the current student: Blocked, Unavailable for you, or Available. | Show available spaces |
| FR-08 | Recommend the nearest suitable floor (searching from Floor 1). Allow accepting it, choosing another available floor, or (permit holders only) switching type. | Assign vehicle |
| FR-09 | Create a Pending assignment after re-checking all rules. Open the gate only if it is saved. | Assign vehicle |
| FR-10 | Confirm the actual space: it must exist, be on the reserved floor, match the reserved type and the student's eligibility, and be free. Then the assignment becomes Parked. | Assign vehicle |
| FR-11 | Find My Vehicle: show the Parked location, or the floor only for Pending, or the correct message otherwise. | Search vehicle; Display info |
| FR-12 | Exit: release a Parked space or cancel a Pending reservation (Released). Capacity returns. | Release space |
| FR-13 | Show a text map of each floor and statistics, including occupancy and capacity utilization. | Show available / occupied; Display info |
| FR-14 | Search a parking space by Parking ID or by floor and number. Never show owner data. | Search parking space |
| FR-15 | Maintenance Mode: list spaces (all / available / occupied), add a space, update its type, delete it, view assignments, and run a consistency check. | Add / Update / Delete parking |
| FR-16 | Save every successful change immediately and safely. A failed save cancels the operation. | Store details |

**Non-functional requirements:**
- The program never crashes on bad input.
- It never writes outside array bounds.
- It never shows another student's vehicle data.
- It never reports success that did not happen.
- The code uses readable functions, Arabic comments and English identifiers.

---

## 3. Program Design

### 3.1 Module structure

```mermaid
flowchart TB
    main["main.cpp<br/>start-up · access loop · student menu"]
    SA["StudentAccess.cpp<br/>Student ID · permit · menu"]
    VM["VehicleManagement.cpp<br/>vehicles CRUD · selection"]
    PA["ParkingAssignment.cpp<br/>capacity · recommendation ·<br/>Pending / Parked / Released · gate ·<br/>Find My Vehicle · exit"]
    PM["ParkingManagement.cpp<br/>Parking ID · layout · search ·<br/>Maintenance Mode"]
    RP["Reports.cpp<br/>map · statistics"]
    FM["FileManagement.cpp<br/>load · save · backup · consistency"]
    UT["Utilities.cpp<br/>safe input · strings · date/time · printing"]
    H["Constants.h · Structures.h · Functions.h"]

    main --> SA
    main --> VM
    main --> PA
    main --> PM
    main --> RP
    main --> FM
    PA --> VM
    PA --> PM
    PA --> RP
    PM --> PA
    VM --> PA
    FM --> PM
    FM --> PA
    SA --> PA
    SA & VM & PA & PM & RP & FM --> UT
    H -.included by every file.- main
```

### 3.2 Menu structure

```
Student Access (Student ID | 0 = shut down | M = maintenance)
├── Student Menu
│   ├── 1 Enter Parking Building ── vehicle → floor table → recommendation → Pending → gate
│   ├── 2 Confirm Parking Location ── Pending → Parked
│   ├── 3 Find My Vehicle
│   ├── 4 Exit Parking Building ── Parked/Pending → Released
│   ├── 5 Manage My Vehicles ── 1 Display · 2 Add · 3 Update · 4 Delete · 5 Search
│   ├── 6 View Available Floors
│   ├── 7 View Parking Map
│   ├── 8 Search Parking Space ── by ID · by floor + number
│   ├── 9 View Parking Statistics
│   └── 0 Logout (assignment kept) → back to Student Access
└── Maintenance Mode (key)
    ├── 1 Display Parking Spaces (all / available / occupied)
    ├── 2 Add Parking Space
    ├── 3 Update Parking Space Type
    ├── 4 Delete Parking Space
    ├── 5 View Assignment Records
    ├── 6 Check Data Consistency
    └── 0 Exit Maintenance Mode
```

### 3.3 Main functions per module

| Module | Key functions |
|---|---|
| Student Access | `isValidStudentIDFormat`, `findStudent`, `hasAccessiblePermission`, `studentAccessScreen`, `displayStudentMenu`, `runStudentSession` |
| Vehicle Management | `normalizePlate`, `isValidPlate`, `findVehicleByPlate`, `getStudentVehicles`, `addVehicle`, `chooseVehicleForEntry`, `updateVehicle`, `deleteVehicle`, `searchMyVehicles`, `manageVehiclesMenu` |
| Parking Management | `buildParkingID`, `parseParkingID`, `findParkingSpace`, `buildLocationText`, `initializeDefaultSpaces`, `displayParkingInformation`, `searchParkingSpace` |
| Smart Recommendation | `calculateAvailableCapacity`, `countSpacesByFloorAndType`, `countAssignments`, `getCapacityInfo`, `canUseParkingType`, `getFloorStatusForStudent`, `recommendNearestFloor`, `recommendForStudent`, `displayAvailableFloors` |
| Parking Assignment | `findActiveAssignmentByStudent/ByPlate`, `findParkedAssignmentBySpace`, `chooseFloorAndType`, `createPendingAssignment`, `enterParkingBuilding`, `validateParkingConfirmation`, `confirmParkingLocation`, `exitParkingBuilding` |
| Gate Simulation | `displayEntryConfirmation`, `openGate`, `closeGate` |
| Vehicle Finder | `findMyVehicle` |
| Map & Statistics | `displayFloorMap`, `displayParkingMap`, `displayParkingStatistics`, `calculateOccupancyRate`, `calculateCapacityUtilization` |
| Maintenance | `runMaintenanceMode`, `displayParkingSpacesList`, `addParkingSpace`, `updateParkingSpace`, `deleteParkingSpace`, `displayAssignmentRecords`, `runConsistencyCheck` |
| File Management | `loadAllData`, `loadStudents/Vehicles/ParkingSpaces/ParkingAssignments`, `saveVehicles/ParkingSpaces/ParkingAssignments`, `synchronizeAvailability`, `checkDataConsistency`, `backupFile`, `replaceFile` |
| Input Validation | `readLine`, `readInteger`, `readYesNo`, `parseInteger`, `trim`, `toUpperCase`, `isAllDigits` |

### 3.4 Recommendation algorithm
- **Regular student:** the first floor in 1 → 5 with Standard capacity > 0.
- **Permit holder:** the first floor in 1 → 5 with any capacity. On that floor, recommend Accessible if available,
  otherwise Standard. This never skips a closer floor just to find Accessible space.
- **Switching type** (permit holders): the first floor with capacity of the other type.
- **Choosing another floor:** accepted only if that floor has capacity for the selected type.

### 3.5 Save-and-rollback pattern
Every change follows the same five steps:
1. Validate.
2. Keep a copy of the record.
3. Change it in memory.
4. Save to a temporary file and replace the original.
5. If the save fails, restore the copy and show an error. The gate stays closed.

---

## 4. Business Rules — where each is enforced

| # | Rule | Enforced in |
|---|---|---|
| 1–3 | One building, floors 1–5, two types only | `Constants.h`, `parseParkingID`, `isValidParkingType`, loaders |
| 4 | Unregistered student denied | `studentAccessScreen` |
| 5 | Permit not changeable by student | no write path to `students.txt` |
| 6, 7 | Unique plate / Parking ID | `addVehicle`, `updateVehicle`, `addParkingSpace`, loaders |
| 8, 9 | Vehicle registered and owned by the current student | `createPendingAssignment`, `chooseVehicleForEntry` |
| 10, 11 | One active assignment per student / per vehicle | `enterParkingBuilding`, `createPendingAssignment`, `checkDataConsistency` |
| 12 | No Accessible without a permit | `canUseParkingType`, `chooseFloorAndType`, `validateParkingConfirmation` |
| 13, 14 | Capacity never exceeded; Pending consumes capacity | `getCapacityInfo`, `createPendingAssignment` |
| 15, 16 | Parked = one real space; one vehicle per space | `validateParkingConfirmation`, `findParkedAssignmentBySpace` |
| 17, 18 | Confirmed space on the reserved floor and of the reserved type | `validateParkingConfirmation` |
| 19 | No second release | `exitParkingBuilding` (works on active assignments only) |
| 20, 21 | No delete of an active vehicle / an occupied space | `deleteVehicle`, `canRemoveCapacity` |
| 22 | No conflicting edits | `updateVehicle`, `canRemoveCapacity` (capacity ≥ Parked + Pending) |
| 23, 24 | Gate closed without capacity or without a successful save | `enterParkingBuilding`, `createPendingAssignment` |
| 25 | Recalculate after every change | capacity is always computed on demand |
| 26, 27 | Assignments kept after Logout and after restart | `runStudentSession`, `loadParkingAssignments` |
| 28 | No array overflow | capacity checks before each insertion, `splitLine` |
| 29 | Invalid input handled | `Utilities.cpp` |
| 30 | No false success | every `save…` result is checked |
| 31 | No location for unconfirmed vehicles | `findMyVehicle` |
| 32 | No other student's vehicle data | search / map / info functions show no owner data |
