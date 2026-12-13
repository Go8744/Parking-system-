# Data Description — Smart Campus Parking System

## 1. Relationships

```mermaid
erDiagram
    STUDENT ||--o| VEHICLE : "last used by (lastStudentID, info only)"
    STUDENT ||--o{ PARKING_ASSIGNMENT : "has (studentID); max 1 active"
    VEHICLE ||--o{ PARKING_ASSIGNMENT : "used in visit (plateNumber); max 1 active"
    PARKING_SPACE ||--o| PARKING_ASSIGNMENT : "occupied by (parkingID); only when Parked"
    STUDENT {
        string studentID PK "9 digits"
        bool hasAccessiblePermit
    }
    VEHICLE {
        string plateNumber PK "normalized, e.g. ABC1234"
        string vehicleType "Sedan, SUV, Pickup, Van, Other"
        string lastStudentID "information only, not ownership"
    }
    PARKING_SPACE {
        string parkingID PK "B01-F03-P07"
        int floorNumber "1..5"
        int parkingNumber "1..50"
        string parkingType "Standard or Accessible"
        bool isAvailable "rebuilt from Parked assignments"
    }
    PARKING_ASSIGNMENT {
        int assignmentID PK
        string studentID FK
        string plateNumber FK "snapshot"
        string vehicleType "snapshot"
        int floorNumber
        string parkingType
        string parkingID FK "'-' while Pending"
        string entryDate
        string entryTime
        string confirmationDateTime
        string releaseDateTime
        string status "Pending, Parked, Released"
    }
```

The chain is **Student → Parking Assignment ← Vehicle**, and **Parking Assignment → Parking Space → Floor →
Building B01**.

**Entry permission depends on the Student ID only.** A vehicle is not owned by a student and does not need to be
registered in advance. The student types the plate and type of the vehicle being driven at every entry. Any
registered student may use any vehicle (own car, a parent's car, a rented car), as long as the vehicle has no
active assignment. The **ParkingAssignment** record is the link between a student and a vehicle for one visit.

Records are linked by shared key values, not by pointers, so they can be saved as plain text. For example,
`assignment.plateNumber == vehicle.plateNumber`.

Starting from a Student ID, the system can find:
- the vehicles the student used (from the student's own assignments);
- the permit;
- the active assignment;
- the vehicle in use;
- the floor;
- the confirmed space.

## 2. Structures

### Student
| Field | Type | Description / validation |
|---|---|---|
| `studentID` | `string` | exactly 9 digits, unique |
| `hasAccessiblePermit` | `bool` | from `students.txt` (`Yes`/`No`), read-only for the program |

No name, phone, national ID, medical data or disability type is stored.

### Vehicle
| Field | Type | Description / validation |
|---|---|---|
| `plateNumber` | `string` | stored normalized: upper-case, spaces/hyphens removed, 3–10 letters/digits, at least one digit, unique |
| `vehicleType` | `string` | chosen from a fixed list: Sedan, SUV, Pickup, Van, Other |
| `lastStudentID` | `string` | the last registered student who used or added the vehicle; taken from the session, never typed. **Information only**: it is never used to check entry or ownership. It covers the official "owner/student ID" field. |

No brand, model or color is stored. There is **no limit** on the number of vehicles a student may use. A plate is
stored once: entering with a known plate reuses the record instead of creating a duplicate.

### ParkingSpace
| Field | Type | Description / validation |
|---|---|---|
| `parkingID` | `string` | `B01-Fff-Pnn`, unique in the building; identity of the space |
| `floorNumber` | `int` | 1–5, must match `ff` in the ID |
| `parkingNumber` | `int` | 1–50, must match `nn` in the ID |
| `parkingType` | `string` | `Standard` or `Accessible`; can be changed in Maintenance Mode |
| `isAvailable` | `bool` | cached; rebuilt from Parked assignments at every start-up |

**Location** (official requirement) is derived, not stored, for example *Building B01, Floor 03, Space P07*
(`buildLocationText`). Storing it separately could contradict the floor and number.

### ParkingAssignment
| Field | Type | Pending | Parked | Released |
|---|---|---|---|---|
| `assignmentID` | `int` | ✓ | ✓ | ✓ |
| `studentID`, `plateNumber`, `vehicleType` | `string` | ✓ | ✓ | ✓ (snapshot) |
| `floorNumber`, `parkingType` | `int`, `string` | ✓ reserved | ✓ | ✓ |
| `parkingID` | `string` | `-` | ✓ actual space | ✓ or `-` if cancelled before confirmation |
| `entryDate`, `entryTime` | `string` | ✓ | ✓ | ✓ |
| `confirmationDateTime` | `string` | `-` | ✓ | ✓ or `-` |
| `releaseDateTime` | `string` | `-` | `-` | ✓ |
| `status` | `string` | `Pending` | `Parked` | `Released` |

`plateNumber` and `vehicleType` are copied into the assignment at entry. Later changes to the vehicle record, or its
deletion, therefore never change past assignments. A vehicle record with an active assignment cannot be updated or
deleted.

**Active** means Pending or Parked. No separate `isActive` field is stored, so the two can never contradict each
other.

### Helper structures
- `CapacityInfo { int total, parked, pending, available; }`: the result of the capacity calculation for one floor
  and one type.
- `SystemData`: the four arrays plus their counters and the data folder. It is passed by reference to the
  functions, so no global variables are needed.

## 3. Arrays and capacities

| Array | Size constant | Value | Behavior when full |
|---|---|---|---|
| `students[]` | `MAX_STUDENTS` | 500 | extra lines in the file are skipped with a warning |
| `vehicles[]` | `MAX_VEHICLES` | 2000 (technical array limit, not a per-student limit) | an entry with a new plate is refused with a message; known plates still work (TC-V21) |
| `spaces[]` | `MAX_PARKING_SPACES` | 250 (= 5 × 50) | adding refused; the approved per-floor limits (40 Standard, 10 Accessible) are also enforced |
| `assignments[]` | `MAX_ASSIGNMENTS` | 2000 (active + history) | new entry refused; the gate stays closed (TC-FL07) |

Each array has a counter (`studentCount`, …) holding the number of used elements. Loops always run
`for (i = 0; i < count; i++)`.

## 4. Files

| File | Written by program? | Initial content |
|---|---|---|
| `data/students.txt` | **never** | 6 artificial IDs (224000002 and 224000005 have a permit) |
| `data/vehicles.txt` | after a successful entry and each vehicle-record change | header only |
| `data/parking_spaces.txt` | after confirm / exit / maintenance | 250 lines, all `Available` |
| `data/parking_assignments.txt` | after entry / confirm / exit | header only |

Format rules:
- one record per line;
- fields separated by `|`;
- an empty field is written as `-`;
- lines starting with `#` are comments.

Saving and loading follow these rules (details in `FileManagement.cpp`):
1. **Safe write:** the program writes `<file>.tmp`, checks that the write succeeded, then replaces the original.
2. **Validation on load:** each field is checked (format, range, duplicates, state rules such as "Pending has no
   Parking ID"). Invalid lines are skipped with a warning, and the original file is copied to `<file>.bak`.
3. **Source of truth:** `parking_assignments.txt`. The availability in `parking_spaces.txt` is rebuilt from the
   Parked assignments at every start-up; any difference is reported.
4. **Consistency report:** active assignments that point to a missing student, vehicle or space, duplicates, or
   over-capacity are reported but never deleted silently. They still count against capacity, which is the safe side.

Example records:
```
224000002|Yes
ABC1234|Sedan|224000001
B01-F03-P07|3|7|Standard|Occupied
12|224000001|ABC1234|Sedan|3|Standard|B01-F03-P07|01/09/2026|08:00|01/09/2026 08:04|-|Parked
13|224000003|XYZ999|SUV|3|Standard|-|01/09/2026|08:10|-|-|Pending
```

Record formats:
- `vehicles.txt`: `PlateNumber|VehicleType|LastStudentID` (3 fields).
- `parking_assignments.txt`: `ID|StudentID|Plate|VehicleType|Floor|Type|ParkingID|EntryDate|EntryTime|ConfirmTime|ReleaseTime|Status` (12 fields).
- `parking_spaces.txt`: `ParkingID|Floor|Number|Type|Availability` (5 fields). On load, a floor may not exceed 40 Standard or 10 Accessible spaces.
