# Data Description — Smart Campus Parking System

## 1. Relationships

```mermaid
erDiagram
    STUDENT ||--o{ VEHICLE : "owns (studentID)"
    STUDENT ||--o{ PARKING_ASSIGNMENT : "has (studentID); max 1 active"
    VEHICLE ||--o{ PARKING_ASSIGNMENT : "used in (plateNumber); max 1 active"
    PARKING_SPACE ||--o| PARKING_ASSIGNMENT : "occupied by (parkingID); only when Parked"
    STUDENT {
        string studentID PK "9 digits"
        bool hasAccessiblePermit
    }
    VEHICLE {
        string plateNumber PK "normalized, e.g. ABC1234"
        string vehicleType "Sedan, SUV, Pickup, Van, Other"
        string studentID FK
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
        string plateNumber FK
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

The chain is **Student → Vehicle → Parking Assignment → Parking Space → Floor → Building B01**.

Records are linked by shared key values, not by pointers, so they can be saved as plain text. For example,
`vehicle.studentID == student.studentID`.

Starting from a Student ID, the system can find:
- the student's vehicles;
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
| `studentID` | `string` | taken from the logged-in session, never typed |

No brand, model or color is stored. A student can have at most 5 vehicles.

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
| `studentID`, `plateNumber` | `string` | ✓ | ✓ | ✓ (snapshot) |
| `floorNumber`, `parkingType` | `int`, `string` | ✓ reserved | ✓ | ✓ |
| `parkingID` | `string` | `-` | ✓ actual space | ✓ or `-` if cancelled before confirmation |
| `entryDate`, `entryTime` | `string` | ✓ | ✓ | ✓ |
| `confirmationDateTime` | `string` | `-` | ✓ | ✓ or `-` |
| `releaseDateTime` | `string` | `-` | `-` | ✓ |
| `status` | `string` | `Pending` | `Parked` | `Released` |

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
| `vehicles[]` | `MAX_VEHICLES` | 500 | registration refused with a message |
| `spaces[]` | `MAX_PARKING_SPACES` | 250 (= 5 × 50) | adding refused; the 1–50 numbering cannot exceed it anyway |
| `assignments[]` | `MAX_ASSIGNMENTS` | 2000 (active + history) | new entry refused; the gate stays closed (TC-FL07) |

Each array has a counter (`studentCount`, …) holding the number of used elements. Loops always run
`for (i = 0; i < count; i++)`.

## 4. Files

| File | Written by program? | Initial content |
|---|---|---|
| `data/students.txt` | **never** | 6 artificial IDs (224000002 and 224000005 have a permit) |
| `data/vehicles.txt` | after each vehicle change | header only |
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
12|224000001|ABC1234|3|Standard|B01-F03-P07|01/09/2026|08:00|01/09/2026 08:04|-|Parked
13|224000003|XYZ999|3|Standard|-|01/09/2026|08:10|-|-|Pending
```
