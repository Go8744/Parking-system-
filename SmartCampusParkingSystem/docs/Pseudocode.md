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
        ResumePendingEntry(s)          // P6b: an unfinished entry must be completed or cancelled first
        DisplayStudentMenu
        choice ← ReadInteger(0..8)
        SWITCH choice
            1: EnterParkingBuilding    2: FindMyVehicle          3: ExitParkingBuilding
            4: VehicleRecordsMenu      5: ViewAvailableFloors    6: DisplayParkingMap
            7: SearchParkingSpace      8: DisplayParkingStatistics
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

## P5. Enter Parking Building (stage 1)  [`enterParkingBuilding`, `readEntryVehicle`, `chooseFloorAndType`, `createPendingAssignment`]
Entry depends on the **Student ID** only. The vehicle is not checked for ownership and needs no pre-registration.
```
IF student has an active assignment THEN
    DISPLAY it; DISPLAY "Access Gate: CLOSED"; RETURN
IF RecommendForStudent = NONE THEN                   // quick check before asking for the vehicle
    DISPLAY floor table; DISPLAY "No Suitable Parking Available."; DISPLAY "Access Gate: CLOSED"; RETURN

// ReadEntryVehicle — reads only, saves nothing
LOOP
    plate ← ReadPlateNumber                           // normalized; "0" = cancel
    IF cancelled THEN DISPLAY "Entry cancelled. No data was changed."; DISPLAY "Access Gate: CLOSED"; RETURN
    IF plate has an active assignment THEN            // one active assignment per vehicle
        ERROR "already has an active parking assignment" (no student shown); CONTINUE
    IF plate exists in vehicle records THEN
        DISPLAY stored type; IF NOT ReadYesNo("Is the type correct?") THEN type ← choose from list
                             ELSE type ← stored type
    ELSE
        IF vehicle array is full THEN ERROR "storage is full"; gate closed; RETURN
        type ← choose from {Sedan, SUV, Pickup, Van, Other}
    EXIT LOOP
END LOOP

(floor, ptype) ← RecommendForStudent
LOOP
    DISPLAY floor table with "<< Recommended" on floor
    DISPLAY 1 Accept | 2 Choose another floor | 3 Switch type (permit only) | 0 Cancel
    SWITCH choice
        0: DISPLAY "Entry cancelled"; DISPLAY "Access Gate: CLOSED"; RETURN     // nothing was saved
        1: EXIT LOOP
        2: f ← ReadInteger(1..5)
           IF GetCapacityInfo(f, ptype).available > 0 THEN floor ← f; EXIT LOOP
           ELSE DISPLAY "Floor f has no available <ptype> capacity (<status>)"
        3: f ← RecommendNearestFloor(other type)
           IF f = −1 THEN DISPLAY "No <other type> capacity" ELSE (floor, ptype) ← (f, other type)
    END SWITCH
END LOOP

// CreatePendingAssignment — final re-check right before the gate
IF student has an active assignment OR plate has an active assignment THEN ERROR, gate closed
IF plate / vehicle type invalid                    THEN ERROR, gate closed
IF floor ∉ 1..5 OR ptype invalid OR NOT CanUseParkingType(permit, ptype) THEN ERROR, gate closed
IF GetCapacityInfo(floor, ptype).available ≤ 0     THEN ERROR, gate closed      // recheck capacity
IF (new plate AND vehicle array full) OR assignment array full THEN ERROR "storage full", gate closed
IF plate is new THEN append {plate, type, lastStudentID ← student}
ELSE keep a backup; update its type and lastStudentID        // information only, not ownership
append {nextID, student, plate, type, floor, ptype, parkingID "-", today, now, "-", "-", Pending}
IF NOT (SaveVehicles AND SaveParkingAssignments) THEN        // vehicles first: a leftover vehicle line is harmless
    undo both changes in memory; SaveVehicles again
    DISPLAY "Entry was NOT granted"; DISPLAY "Access Gate: CLOSED"; RETURN
DISPLAY entry card (no parking number) + "GATE OPEN"
DISPLAY "Simulation: driving to Floor ff ... park in any free <ptype> space"
ConfirmParkingLocation                               // P6 — mandatory, no way back to the menu
```

## P6. Confirm Parking Location (stage 2, mandatory)  [`confirmParkingLocation`, `validateParkingConfirmation`, `cancelPendingAssignment`]
```
a ← FindActiveAssignmentByStudent
IF a = NONE OR a.status ≠ Pending THEN RETURN
DISPLAY plate, building, a.floor, a.type; DISPLAY "Confirming your parking number is required"
LOOP                                                  // ends only when Parked or Released
    input ← ReadLine("parking number, full Parking ID, or C to cancel this entry")
    IF upper(input) = "C" THEN
        IF ReadYesNo("Cancel your entry and leave? Capacity will be returned.") THEN
            IF CancelPendingAssignment(a) THEN RETURN          // Released, "ENTRY CANCELLED", "GATE OPEN"
        ELSE DISPLAY "Your entry is still Pending"
        CONTINUE
    IF input is digits THEN
        IF number ∉ 1..50 THEN ERROR; CONTINUE                  // "0" is NOT a way back to the menu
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
        a ← backup; space.isAvailable ← TRUE; DISPLAY "Location NOT confirmed; still Pending"; CONTINUE
    IF NOT SaveParkingSpaces THEN DISPLAY warning "rebuilt at next start"
    DISPLAY "Parking Location Confirmed" card; RETURN
END LOOP

CancelPendingAssignment(a)
    backup ← a; a.status ← Released; a.releaseDateTime ← now    // capacity returns automatically
    IF NOT SaveParkingAssignments THEN a ← backup; ERROR "still Pending"; RETURN FALSE
    DISPLAY "ENTRY CANCELLED", "reserved capacity returned", "GATE OPEN"; RETURN TRUE
```
If the program is closed at this screen, the entry stays **Pending** in the file (it still reserves capacity).

### P6b. Resume an unfinished entry  [`resumePendingEntry`]
```
a ← FindActiveAssignmentByStudent
IF a ≠ NONE AND a.status = Pending THEN
    DISPLAY "You have an unfinished parking entry from <date time>."
    DISPLAY "Actual parking number has not been confirmed yet."
    ConfirmParkingLocation                            // the menu is shown only afterwards
```
A Pending entry is never cancelled automatically by time.

## P7. Vehicle records  [`addVehicle`, `updateVehicle`, `deleteVehicle`, `searchVehicle`, `displayMyVehicleHistory`]
A vehicle record is (plate, type, lastStudentID). It is not ownership. Any registered student may enter with any
vehicle that has no active assignment, and there is no per-student limit.
```
AddVehicle(studentID)                                  // optional; entry never requires it
    IF vehicle array is full THEN ERROR; RETURN
    plate ← ReadPlateNumber; IF cancelled THEN RETURN
    IF plate exists THEN DISPLAY "already in the vehicle records. No duplicate"; RETURN
    type ← choose from list; append {plate, type, studentID}
    IF NOT SaveVehicles THEN remove it; ERROR

UpdateVehicle
    index ← ReadVehicleRecord (plate); IF none THEN RETURN
    IF plate has an active assignment THEN ERROR "cannot be changed until the vehicle exits"; RETURN
    1: type ← choose  |  2: newPlate ← ReadPlateNumber; IF same or already exists THEN ERROR; RETURN
    IF NOT SaveVehicles THEN restore the copy; ERROR

DeleteVehicle
    index ← ReadVehicleRecord; IF plate has an active assignment THEN ERROR; RETURN
    IF confirmed THEN remove (shift left); IF NOT SaveVehicles THEN re-insert; ERROR

SearchVehicle(studentID)
    show plate and type only; IF it is the vehicle of MY active assignment THEN show where it is parked

DisplayMyVehicleHistory(studentID)
    FOR each assignment with studentID = me: show plate, type, floor, parking, entry date, status
```
Assignments keep their own copy of the plate and vehicle type, so updating or deleting a vehicle record never changes
past or active assignments. While an assignment is active, its vehicle record is locked.

## P8. Find My Vehicle  [`findMyVehicle`]
```
a ← FindActiveAssignmentByStudent                     // only the current student's assignment
IF a = NONE THEN DISPLAY "No vehicle is currently parked under your Student ID."; RETURN
IF a.status = Pending THEN                            // safety branch; the menu is not shown while Pending
    DISPLAY plate, building, floor; DISPLAY "Actual parking number has not been confirmed yet."; RETURN
DISPLAY "VEHICLE FOUND": student, plate, vehicle type, building, floor, parking number, location, status
DISPLAY "Location = the number you confirmed; no physical tracking"
IF ReadYesNo("Show on map?") THEN DisplayFloorMap(a.floor, highlight a.parkingID)
```

## P9. Exit Parking Building  [`exitParkingBuilding`]
```
a ← FindActiveAssignmentByStudent
IF a = NONE THEN DISPLAY "No active parking assignment. No parking space was changed."; RETURN
IF a.status ≠ Parked THEN ERROR "confirm or cancel it first"; RETURN      // safety branch
DISPLAY a
IF NOT ReadYesNo("Confirm departure?") THEN DISPLAY "No changes made"; RETURN
backup ← a
space(a.parkingID).isAvailable ← TRUE
a.status ← Released; a.releaseDateTime ← now                  // capacity returns automatically
IF NOT SaveParkingAssignments THEN restore backup and the space; DISPLAY "NOT released"; RETURN
IF NOT SaveParkingSpaces THEN DISPLAY warning
DISPLAY "PARKING RELEASED", "GATE OPEN", "Thank you."
```
Cancelling a Pending entry is done from the confirmation screen (P6), not from this service.

## P10. Maintenance: add / update / delete a space  [`addParkingSpace`, `updateParkingSpace`, `deleteParkingSpace`]
The approved layout is fixed: at most **40 Standard + 10 Accessible** spaces per floor (250 in total). Maintenance can
delete a space and re-add it within these limits, but can never exceed them.
```
HasTypeQuota(floor, type) = (number of spaces of type on floor) < (40 if Standard, 10 if Accessible)

AddParkingSpace
    floor ← ReadInteger(1..5); number ← ReadInteger(1..50)     // out-of-range input is re-asked
    id ← BuildParkingID(floor, number)
    IF id exists THEN ERROR "duplicate"; RETURN
    type ← choose Standard / Accessible
    IF NOT HasTypeQuota(floor, type) THEN ERROR "already has 40/10 (approved maximum)"; RETURN
    insert sorted by (floor, number); IF NOT SaveParkingSpaces THEN remove it; ERROR

CanRemoveCapacity(space)      // used by type change, move to another floor, and delete
    IF space is occupied THEN ERROR; RETURN FALSE
    IF GetCapacityInfo(space.floor, space.type).available < 1 THEN
        ERROR "capacity fully reserved (parked + pending of total)"; RETURN FALSE
    RETURN TRUE

UpdateParkingSpace: read id → show →
    1 type:     IF NOT HasTypeQuota(floor, other type) THEN ERROR; RETURN
                IF CanRemoveCapacity AND confirmed THEN switch type → save or restore
    2 location: IF occupied THEN ERROR; RETURN
                read new floor and number; IF same or new id exists THEN ERROR; RETURN
                IF floor changes THEN require HasTypeQuota(new floor, type) AND CanRemoveCapacity
                IF confirmed THEN remove old, insert new sorted → save or undo both
DeleteParkingSpace: read id → show → IF CanRemoveCapacity AND confirmed THEN remove → save or re-insert
```
Released assignments keep the Parking ID they used (historical snapshot).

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
        (spaces: also the approved 40/10 limit per floor; assignments: 12 fields incl. vehicle type)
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
