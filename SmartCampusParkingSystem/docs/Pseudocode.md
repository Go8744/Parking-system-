# Pseudocode — Smart Campus Parking System

Each algorithm below matches a real function in `src/`. The function name is given in brackets.
Error and failure paths are included.

---

## P1. Program start and access loop  [`main`, `runStudentSession`]
```
START
    data.dataFolder ← "data" (or the folder given on the command line)
    IF NOT LoadAllData(data) THEN
        DISPLAY "System cannot start. Gate Closed."
        END PROGRAM (exit code 1)
    END IF
    running ← TRUE
    WHILE running
        result ← StudentAccessScreen(data)
        IF result ≥ 0 THEN                       // index of a registered student
            RunStudentSession(data, result)
        ELSE IF result = LOGIN_MAINTENANCE THEN
            RunMaintenanceMode(data)
        ELSE                                     // shut down (0) or access denied
            running ← FALSE
        END IF
    END WHILE
    DISPLAY "System shut down. All changes were already saved."
END

RunStudentSession(data, s)
    REPEAT
        DisplayStudentMenu
        choice ← ReadInteger(0..9)
        SWITCH choice
            1: EnterParkingBuilding    2: ConfirmParkingLocation    3: FindMyVehicle
            4: ExitParkingBuilding     5: ManageVehiclesMenu        6: ViewAvailableFloors
            7: DisplayParkingMap       8: SearchParkingSpace        9: DisplayParkingStatistics
            0: DISPLAY "Logged out; any active assignment is kept"; leave the loop
        END SWITCH
    UNTIL choice = 0
```

## P2. Student access  [`studentAccessScreen`]
```
FOR attempt ← 1 TO 3
    input ← ReadLine("Enter your Student ID")
    IF input = "0" THEN RETURN LOGIN_SHUTDOWN
    IF upper(input) = "M" THEN RETURN LOGIN_MAINTENANCE
    IF input is empty THEN DISPLAY "cannot be empty"; CONTINUE
    IF input is not exactly 9 digits THEN DISPLAY "must contain exactly 9 digits"; CONTINUE
    index ← FindStudent(students, input)            // linear search
    IF index = −1 THEN
        DISPLAY "Student Not Registered. Access Denied. Gate Closed."
        RETURN LOGIN_DENIED
    END IF
    DISPLAY "Access Granted", Student ID, permit (detected from the record)
    DISPLAY active assignment summary (if any)
    RETURN index
END FOR
DISPLAY "Too many invalid attempts. Access Denied. Gate Closed."
RETURN LOGIN_DENIED
```

## P3. Capacity  [`getCapacityInfo`, `calculateAvailableCapacity`]
```
GetCapacityInfo(floor, type)
    total   ← number of spaces with (floorNumber = floor AND parkingType = type)
    parked  ← number of assignments with (floor, type, status = Parked)
    pending ← number of assignments with (floor, type, status = Pending)
    available ← total − parked − pending
    IF available < 0 THEN available ← 0              // inconsistent data: allow nothing
    RETURN {total, parked, pending, available}
```
A transition Pending → Parked moves one record from `pending` to `parked`. The sum, and therefore `available`, does
not change: capacity is never deducted twice.

## P4. Floor status and recommendation  [`getFloorStatusForStudent`, `recommendNearestFloor`, `recommendForStudent`]
```
FloorStatus(floor, hasPermit)
    std ← GetCapacityInfo(floor, Standard).available
    acc ← GetCapacityInfo(floor, Accessible).available
    IF std = 0 AND acc = 0 THEN RETURN "Blocked (full)"
    IF std > 0 OR hasPermit THEN RETURN "Available"
    RETURN "Unavailable for you"                     // only Accessible left, no permit

RecommendNearestFloor(type)
    FOR floor ← 1 TO 5
        IF GetCapacityInfo(floor, type).available > 0 THEN RETURN floor
    RETURN −1

RecommendForStudent(hasPermit) → (floor, type) or NONE
    IF NOT hasPermit THEN
        floor ← RecommendNearestFloor(Standard)
        IF floor = −1 THEN RETURN NONE ELSE RETURN (floor, Standard)
    FOR floor ← 1 TO 5
        IF Accessible available on floor THEN RETURN (floor, Accessible)
        IF Standard available on floor THEN RETURN (floor, Standard)
    RETURN NONE
```

## P5. Enter Parking Building (stage 1)  [`enterParkingBuilding`, `chooseFloorAndType`, `createPendingAssignment`]
```
IF student has an active assignment THEN
    DISPLAY it; DISPLAY "Access Gate: CLOSED"; RETURN
IF RecommendForStudent = NONE THEN                   // quick check before asking for a vehicle
    DISPLAY floor table; DISPLAY "No Suitable Parking Available."; DISPLAY "Access Gate: CLOSED"; RETURN

vehicle ← ChooseVehicleForEntry                      // P7: select a saved vehicle or register a new one
IF vehicle = NONE THEN DISPLAY "Entry cancelled"; DISPLAY "Access Gate: CLOSED"; RETURN

(floor, type) ← RecommendForStudent
LOOP
    DISPLAY floor table with "<< Recommended" on floor
    DISPLAY 1 Accept | 2 Choose another floor | 3 Switch type (permit only) | 0 Cancel
    SWITCH choice
        0: DISPLAY "Entry cancelled"; DISPLAY "Access Gate: CLOSED"; RETURN
        1: EXIT LOOP
        2: f ← ReadInteger(1..5)
           IF GetCapacityInfo(f, type).available > 0 THEN floor ← f; EXIT LOOP
           ELSE DISPLAY "Floor f has no available <type> capacity (<status>)"
        3: f ← RecommendNearestFloor(other type)
           IF f = −1 THEN DISPLAY "No <other type> capacity" ELSE (floor, type) ← (f, other type)
    END SWITCH
END LOOP

// CreatePendingAssignment — final re-check right before the gate
IF vehicle owner ≠ student                        THEN ERROR, gate closed
IF student or vehicle already has an active assignment THEN ERROR, gate closed
IF floor ∉ 1..5 OR type invalid OR NOT CanUseParkingType(permit, type) THEN ERROR, gate closed
IF GetCapacityInfo(floor, type).available ≤ 0 THEN ERROR, gate closed      // recheck capacity
IF assignmentCount = MAX_ASSIGNMENTS THEN ERROR "storage full", gate closed
append {nextID, student, plate, floor, type, parkingID "-", today, now, "-", "-", Pending}
IF NOT SaveParkingAssignments THEN
    remove the appended record; DISPLAY "Entry was NOT granted"; DISPLAY "Access Gate: CLOSED"; RETURN
DISPLAY entry card (no parking number) + "GATE OPEN"
```

## P6. Confirm Parking Location (stage 2)  [`confirmParkingLocation`, `validateParkingConfirmation`]
```
a ← FindActiveAssignmentByStudent
IF a = NONE THEN DISPLAY "No active parking entry"; RETURN
IF a.status = Parked THEN DISPLAY "already confirmed", a.parkingID; RETURN
DISPLAY building, a.floor, a.type
LOOP
    input ← ReadLine("parking number, full Parking ID, or 0")
    IF input = "0" THEN DISPLAY "Entry still Pending"; RETURN
    IF input is digits THEN
        IF number ∉ 1..50 THEN ERROR; CONTINUE
        id ← BuildParkingID(a.floor, number)
    ELSE id ← upper(input)
    error ← Validate(a, id):
        status must be Pending
        id must have the format B01-Fff-Pnn with ff ∈ 1..5 and nn ∈ 1..50
        floor of id must equal a.floor
        space id must exist
        IF space is Accessible AND student has no permit → error
        space type must equal a.type
        space must be available AND no Parked assignment may use it
    IF error ≠ "" THEN DISPLAY error; DISPLAY "Your entry is still Pending"; CONTINUE
    backup ← a
    a.parkingID ← id; a.status ← Parked; a.confirmationDateTime ← now; space.isAvailable ← FALSE
    IF NOT SaveParkingAssignments THEN
        a ← backup; space.isAvailable ← TRUE; DISPLAY "Location NOT confirmed"; RETURN
    IF NOT SaveParkingSpaces THEN DISPLAY warning "rebuilt at next start"
    DISPLAY "Parking Location Confirmed" card; RETURN
END LOOP
```

## P7. Vehicle registration and selection  [`chooseVehicleForEntry`, `addVehicle`]
```
ChooseVehicleForEntry
    list ← GetStudentVehicles(student)               // array of indexes
    IF list is empty THEN RETURN AddVehicle
    DISPLAY list; IF count < 5 THEN offer "count+1 Register a new vehicle"; offer "0 Cancel"
    choice ← ReadInteger
    IF choice = 0 THEN RETURN NONE
    IF choice = count+1 THEN RETURN AddVehicle
    RETURN list[choice−1]

AddVehicle(studentID)
    IF the student already has 5 vehicles OR the vehicle array is full THEN ERROR; RETURN NONE
    LOOP
        input ← ReadLine("plate or 0")
        IF input = "0" THEN RETURN NONE
        plate ← Normalize(input)                      // upper-case, remove spaces and hyphens
        IF NOT IsValidPlate(plate) THEN ERROR; CONTINUE
        IF plate exists THEN ERROR ("yours" / "already registered", owner never shown); CONTINUE
        EXIT LOOP
    type ← choose from {Sedan, SUV, Pickup, Van, Other}
    append {plate, type, studentID of the session}
    IF NOT SaveVehicles THEN remove it; ERROR; RETURN NONE
    RETURN new index
```
Update and delete follow the same pattern:
- plate change or delete is refused while the vehicle has an active assignment;
- a new plate must be unique;
- a failed save restores the copy;
- history records keep the old plate.

## P8. Find My Vehicle  [`findMyVehicle`]
```
IF the student has no vehicles THEN DISPLAY "No Registered Vehicle Found."; RETURN
a ← FindActiveAssignmentByStudent
IF a = NONE THEN DISPLAY "Vehicle registered, but not currently parked." + vehicle list; RETURN
IF a.status = Pending THEN
    DISPLAY student, plate, building, floor, type, status
    DISPLAY "Actual parking number has not been confirmed yet."   // no invented location
    RETURN
DISPLAY "VEHICLE FOUND": student, plate, building, floor, parking number, location, status
DISPLAY "Location = the number you confirmed; no physical tracking"
IF ReadYesNo("Show on map?") THEN DisplayFloorMap(a.floor, highlight a.parkingID)
```

## P9. Exit Parking Building  [`exitParkingBuilding`]
```
a ← FindActiveAssignmentByStudent
IF a = NONE THEN DISPLAY "No active parking assignment. No parking space was changed."; RETURN
DISPLAY a
IF NOT ReadYesNo(a is Parked ? "Confirm departure?" : "Cancel your entry?") THEN
    DISPLAY "No changes made"; RETURN
backup ← a
IF a.status = Parked THEN space(a.parkingID).isAvailable ← TRUE
a.status ← Released; a.releaseDateTime ← now                  // capacity returns automatically
IF NOT SaveParkingAssignments THEN restore backup and the space; DISPLAY "NOT released"; RETURN
IF it was Parked AND NOT SaveParkingSpaces THEN DISPLAY warning
DISPLAY "PARKING RELEASED" (or "ENTRY CANCELLED"), "GATE OPEN", "Thank you."
```

## P10. Maintenance: add / update type / delete a space  [`addParkingSpace`, `updateParkingSpace`, `deleteParkingSpace`]
```
AddParkingSpace
    floor ← ReadInteger(1..5); number ← ReadInteger(1..50)     // out-of-range input is re-asked
    id ← BuildParkingID(floor, number)
    IF id exists THEN ERROR "duplicate"; RETURN
    type ← choose Standard / Accessible
    insert sorted by (floor, number); IF NOT SaveParkingSpaces THEN remove it; ERROR

CanRemoveCapacity(space)      // used by update type AND delete
    IF space is occupied THEN ERROR; RETURN FALSE
    IF GetCapacityInfo(space.floor, space.type).available < 1 THEN
        ERROR "capacity fully reserved (parked + pending of total)"; RETURN FALSE
    RETURN TRUE

UpdateParkingSpace:  read id → show → IF CanRemoveCapacity AND confirmed THEN switch type → save or restore
DeleteParkingSpace:  read id → show → IF CanRemoveCapacity AND confirmed THEN remove → save or re-insert
```

## P11. Load and save  [`loadAllData`, `save…`]
```
LoadAllData
    reset all counters
    IF students.txt cannot be opened OR has no valid student THEN RETURN FALSE
    IF parking_spaces.txt is missing OR has no valid line THEN
        InitializeDefaultSpaces (5 × 50: P01–P40 Standard, P41–P50 Accessible); SaveParkingSpaces
    LoadVehicles; LoadParkingAssignments       // missing file = first run = empty
    FOR each loader: FOR each line
        skip empty lines and lines starting with '#'
        split by '|'; validate the field count, formats, ranges, duplicates, state rules, array capacity
        IF invalid THEN warn and count; ELSE append
    IF a file had invalid lines THEN copy it to <file>.bak and warn
    changed ← SynchronizeAvailability          // spaces ← Parked assignments
    IF changed > 0 THEN warn and SaveParkingSpaces
    CheckDataConsistency (report only; nothing deleted)
    RETURN TRUE

Save<File>
    open <file>.tmp; IF that fails THEN RETURN FALSE
    write the header lines and every record joined by '|'
    close; IF the stream failed THEN delete .tmp; RETURN FALSE
    replace <file> with <file>.tmp (rename; on Windows remove then rename)
    RETURN result
```
