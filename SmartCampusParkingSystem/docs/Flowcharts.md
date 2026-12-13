# Flowcharts — Smart Campus Parking System

The diagrams are written in **Mermaid**. GitHub renders them automatically. To get images for the report, paste
a diagram into <https://mermaid.live> and export it as PNG/SVG. Rendered copies are also in `docs/diagrams/`.

Each diagram matches the code: its function names are given in the headings, and error and failure paths are drawn.

---

## F1. System overview — `main`, `runStudentSession`
```mermaid
flowchart TD
    A([Start]) --> B[Load all data files]
    B --> C{Data loaded?}
    C -- No --> C1[/"System cannot start. Gate Closed."/] --> Z([End])
    C -- Yes --> D[Student Access screen]
    D --> E{Input}
    E -- "0" --> Y[/"System shut down"/] --> Z
    E -- "M" --> M[Maintenance Mode] --> D
    E -- Student ID --> F{Registered?}
    F -- No --> F1[/"Access Denied. Gate Closed."/] --> Z
    F -- Yes --> P{"Unfinished Pending entry?"}
    P -- Yes --> P1["resumePendingEntry: confirm number or cancel (F6)"] --> G
    P -- No --> G[Student Menu 0..8]
    G --> H{Choice}
    H -- "1..8" --> I[Run the selected service] --> P
    H -- "0 Logout" --> J[/"Logged out - assignment kept"/] --> D
```

## F2. Student access and permit detection — `studentAccessScreen`
```mermaid
flowchart TD
    A([Start]) --> B[attempt = 1]
    B --> C[/Read Student ID/]
    C --> D{"0 or M?"}
    D -- "0" --> D1([Return SHUTDOWN])
    D -- "M" --> D2([Return MAINTENANCE])
    D -- other --> E{Empty?}
    E -- Yes --> E1[/"Cannot be empty"/] --> N
    E -- No --> F{"Exactly 9 digits?"}
    F -- No --> F1[/"Invalid Student ID"/] --> N
    F -- Yes --> G[Linear search in students array]
    G --> H{Found?}
    H -- No --> H1[/"Student Not Registered. Access Denied. Gate Closed."/] --> H2([Return DENIED])
    H -- Yes --> I["Read permit from the record (not from the student)"]
    I --> J[/"Access Granted + permit + active assignment summary"/] --> K([Return student index])
    N{"attempt < 3?"} -- Yes --> N1[attempt++] --> C
    N -- No --> N2[/"Too many invalid attempts. Gate Closed."/] --> H2
```

## F3. Vehicle at entry (no ownership, no pre-registration) — `readEntryVehicle`
```mermaid
flowchart TD
    A([Start]) --> C[/"Read plate of the vehicle being driven, or 0"/]
    C --> D{"0?"}
    D -- Yes --> R0([Return false: entry cancelled])
    D -- No --> E["Normalize: upper-case, remove spaces and hyphens"]
    E --> F{Valid plate?}
    F -- No --> F1[/"Invalid plate number"/] --> C
    F -- Yes --> G{"Plate in an active assignment?"}
    G -- Yes --> G1[/"Vehicle already has an active assignment"/] --> C
    G -- No --> H{"Plate in vehicle records?"}
    H -- Yes --> H1[/"Vehicle found: show type, ask Y/N"/]
    H1 --> H2{Type correct?}
    H2 -- Yes --> OK
    H2 -- No --> T[/"Choose type: Sedan, SUV, Pickup, Van, Other"/] --> OK
    H -- No --> K{"Vehicle array full (2000)?"}
    K -- Yes --> K1[/"Vehicle record storage is full"/] --> R0
    K -- No --> K2[/"New vehicle: saved when entry succeeds"/] --> T
    OK[/"Vehicle for this visit: plate (type)"/] --> R1([Return true - nothing saved yet])
```

## F4. Capacity and floor recommendation — `getCapacityInfo`, `recommendForStudent`
```mermaid
flowchart TD
    A([Start]) --> B{Has accessible permit?}
    B -- No --> C[floor = 1]
    C --> D["available = Total - Parked - Pending (Standard, floor)"]
    D --> E{"available > 0?"}
    E -- Yes --> E1([Recommend floor, Standard])
    E -- No --> F{"floor < 5?"}
    F -- Yes --> F1[floor++] --> D
    F -- No --> G([No suitable parking])
    B -- Yes --> H[floor = 1]
    H --> I{"Accessible available on floor?"}
    I -- Yes --> I1([Recommend floor, Accessible])
    I -- No --> J{"Standard available on floor?"}
    J -- Yes --> J1([Recommend floor, Standard])
    J -- No --> K{"floor < 5?"}
    K -- Yes --> K1[floor++] --> I
    K -- No --> G
```

## F5. Enter Parking Building — `enterParkingBuilding`
```mermaid
flowchart TD
    A([Start]) --> B{Active assignment exists?}
    B -- Yes --> B1[/"Show it. Access Gate: CLOSED"/] --> Z([End])
    B -- No --> C{Any suitable capacity?}
    C -- No --> C1[/"No Suitable Parking Available. Access Gate: CLOSED"/] --> Z
    C -- Yes --> D["Read plate and type (F3)"]
    D --> E{Vehicle given?}
    E -- No --> E1[/"Entry cancelled. No data was changed."/] --> Z
    E -- Yes --> F["Recommend floor + type (F4)"]
    F --> G[/"Floor table + recommendation"/]
    G --> H{Choice}
    H -- "0 Cancel" --> E1
    H -- "2 Other floor" --> H2{"Chosen floor has capacity for this type?"}
    H2 -- No --> H3[/"No available capacity (Blocked / Unavailable)"/] --> G
    H2 -- Yes --> I
    H -- "3 Switch type (permit only)" --> H4["Nearest floor of the other type"] --> G
    H -- "1 Accept" --> I["Re-check: no active (student, vehicle), eligibility, capacity, array space"]
    I --> J{All valid?}
    J -- No --> J1[/"Error. Access Gate: CLOSED"/] --> Z
    J -- Yes --> K["Add or update vehicle record; append Pending (plate + type snapshot, floor, type, no parking ID)"]
    K --> L{"Save vehicles and assignments OK?"}
    L -- No --> L1["Roll back both"] --> L2[/"Entry NOT granted. Gate CLOSED"/] --> Z
    L -- Yes --> M[/"Entry card - no parking number - GATE OPEN"/]
    M --> N[/"Simulation: driving to the selected floor"/]
    N --> O["Mandatory Confirm Parking Location (F6)"] --> Z
```

## F6. Confirm Parking Location (mandatory) — `confirmParkingLocation`, `resumePendingEntry`
Called directly after entry, and again at every login while a Pending assignment exists. There is no menu item; `0` is not an exit.
```mermaid
flowchart TD
    A([Start: Pending assignment]) --> C[/"Show building, floor, type"/]
    C --> D[/"Read number, full Parking ID, or C"/]
    D --> E{"C?"}
    E -- Yes --> E2{"Cancel entry? Y/N"}
    E2 -- No --> E3[/"Entry still Pending. Please enter your number."/] --> D
    E2 -- Yes --> X["cancelPendingAssignment: Released, capacity returned"]
    X --> X1{Save OK?}
    X1 -- No --> X2[/"Rollback - still Pending"/] --> D
    X1 -- Yes --> X3[/"ENTRY CANCELLED - GATE OPEN"/] --> Z([End])
    E -- No --> F["Build Parking ID (number + reserved floor)"]
    F --> G{"Format OK? Same floor? Exists? Eligible? Same type? Free?"}
    G -- "Any No" --> G1[/"Specific error - still Pending"/] --> D
    G -- "All Yes" --> H["Keep backup; set parkingID, Parked, time; space occupied"]
    H --> I{Save assignments OK?}
    I -- No --> I1["Restore backup and space"] --> I2[/"Location NOT confirmed; still Pending"/] --> D
    I -- Yes --> J{Save spaces OK?}
    J -- No --> J1[/"Warning: rebuilt at next start"/] --> K
    J -- Yes --> K[/"Parking Location Confirmed. Entry complete."/] --> Z
```
If the program is closed during this loop, the Pending record stays in the file. At the next login `resumePendingEntry` shows the unfinished entry and starts this loop again. Pending is never cancelled by time.

## F7. Find My Vehicle — `findMyVehicle`
```mermaid
flowchart TD
    A([Start]) --> D{"Active assignment of the current student?"}
    D -- No --> D1[/"No vehicle is currently parked under your Student ID."/] --> Z([End])
    D -- Pending --> E[/"Building + floor + type. Actual parking number not confirmed yet."/] --> Z
    D -- Parked --> F[/"VEHICLE FOUND: plate, type, building, floor, parking, location"/]
    F --> G{Show map?}
    G -- Yes --> G1[/"Floor map with ** on the student's space"/] --> Z
    G -- No --> Z
```
The plate and type come from the assignment record, not from vehicle ownership.

## F8. Exit Parking Building — `exitParkingBuilding`
```mermaid
flowchart TD
    A([Start]) --> B{Active assignment?}
    B -- No --> B1[/"No active assignment. No space changed."/] --> Z([End])
    B -- Pending --> B2[/"Entry not confirmed yet. Confirm or cancel it first."/] --> Z
    B -- Parked --> C[/Show assignment/]
    C --> D{"Confirm departure?"}
    D -- No --> D1[/"No changes made"/] --> Z
    D -- Yes --> E["Keep backup; mark space available; Released, release time = now"]
    E --> H{Save assignments OK?}
    H -- No --> H1["Restore backup and space"] --> H2[/"Parking NOT released"/] --> Z
    H -- Yes --> I[/"PARKING RELEASED - GATE OPEN"/] --> Z
```

## F9. File handling — `loadAllData` and every `save…` function
```mermaid
flowchart TD
    A([Start-up]) --> B{students.txt opened and has valid students?}
    B -- No --> B1[/"Cannot start. Gate Closed."/] --> Z([Stop])
    B -- Yes --> C{parking_spaces.txt has valid spaces?}
    C -- No --> C1["Create 250 default spaces and save"] --> D
    C -- Yes --> D["Load vehicles and assignments (missing file = empty)"]
    D --> E["Each line: skip # and empty lines; split by '|'; validate"]
    E --> F{Invalid lines found?}
    F -- Yes --> F1["Warn + copy original to .bak"] --> G
    F -- No --> G["Rebuild availability from Parked assignments"]
    G --> H["Consistency check: report only, never delete"]
    H --> I([Ready])

    S([Save request]) --> S1["Write all records to file.tmp"]
    S1 --> S2{Write OK?}
    S2 -- No --> S3["Delete .tmp"] --> S4([Return false: caller rolls back])
    S2 -- Yes --> S5["Replace the original with .tmp"] --> S6{OK?}
    S6 -- No --> S4
    S6 -- Yes --> S7([Return true])
```

## F10. Assignment states (UML state diagram)
```mermaid
stateDiagram-v2
    [*] --> Pending: Enter Parking Building (capacity -1, gate opens after save)
    Pending --> Parked: Mandatory confirmation (capacity unchanged)
    Pending --> Released: Cancel entry with C (capacity +1)
    Parked --> Released: Exit Parking Building (capacity +1, space available)
    Released --> [*]
    note right of Pending: Reserves capacity on a floor and type, no specific space
    note right of Parked: Occupies exactly one real space
```

## F11. Maintenance — add / update (type or location) / delete — `hasTypeQuota`, `canRemoveCapacity`
```mermaid
flowchart TD
    A([Start]) --> OP{Operation}
    OP -- Add --> AD{"Floor 1-5, number 1-50, ID unique?"}
    AD -- No --> ER[/Error - nothing changed/] --> Z([End])
    AD -- Yes --> AQ{"Type below approved limit on floor (40 Std / 10 Acc)?"}
    AQ -- No --> ER
    AQ -- Yes --> SV
    OP -- "Update / Delete" --> B[/"Read Parking ID"/]
    B --> C{Valid and exists?}
    C -- No --> ER
    C -- Yes --> D{Occupied?}
    D -- Yes --> ER
    D -- No --> T{"New type or new floor within approved limit? (update only)"}
    T -- No --> ER
    T -- Yes --> E{"Available capacity of the old floor/type >= 1?"}
    E -- No --> E1[/"Capacity fully reserved (Parked + Pending)"/] --> Z
    E -- Yes --> F{Confirmed Y?}
    F -- No --> Z
    F -- Yes --> SV[Apply change]
    SV --> H{Save spaces OK?}
    H -- No --> H1["Restore (rollback)"] --> Z
    H -- Yes --> H2[/Success/] --> Z
```
