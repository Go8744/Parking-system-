# Test Results — Smart Campus Parking System

> Generated automatically by `tests/run_tests.sh` on 13/12/2026 10:26 (Linux, g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0).
> Every **Actual Output** below was produced by running the real program; nothing was written by hand.
> Full console output of each case: `tests/results/outputs/<ID>.txt`.

**Console test cases:** 90 passed, 0 failed, 3 not tested automatically (reason given).

**Unit tests (`tests/unit_tests.cpp`):** Unit tests: 49 passed, 0 failed. Exit code 0.

### 1. Student access

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-A01** Registered regular student | 224000001, logout, shut down | `Access Granted.`; `Accessible Permit : No (Standard parking only)`; `Logged out.`; students.txt has `224000001\|No`;  | [OK] Access Granted. | **PASS** |
| **TC-A02** Registered student with accessible permit (detected automatically) | 224000002 | `Accessible Permit : Yes (detected automatically)`;  | Accessible Permit : Yes (detected automatically) | **PASS** |
| **TC-A03** Unregistered Student ID | 224999999 | `Student Not Registered.`; `Access Denied.`; `Gate Closed.`; `System shut down`; NOT `Access Granted`; exit code 0;  | Student Not Registered. | **PASS** |
| **TC-A04** Empty Student ID | (Enter), then 224000001 | `Student ID cannot be empty.`; `Access Granted.`;  | Enter your Student ID: [X] Student ID cannot be empty. | **PASS** |
| **TC-A05** Letters / wrong length | abc, 22400, then 224000001 | 2 line(s) match `Invalid Student ID. It must contain exactly 9 digits.`; `Access Granted.`;  | [OK] Access Granted. | **PASS** |
| **TC-A06** Three invalid attempts | abc, 12, x!y | `Too many invalid attempts.`; `Gate Closed.`; NOT `Access Granted`;  | [X] Too many invalid attempts. | **PASS** |
| **TC-A07** Invalid menu input does not crash | 224000001, 15, hello, 0 | `Please enter a number between 0 and 9.`; `Please enter a whole number.`; `Logged out.`;  | Enter your choice: [X] Please enter a number between 0 and 9. | **PASS** |
| **TC-A08** Student menu has no building maintenance functions | 224000001, logout | NOT `Add Parking Space`; NOT `Delete Parking Space`; NOT `Update Parking Space`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-A09** Input ends unexpectedly (EOF) | 224000001 then end of input | `Input stream closed. All saved data is kept.`; exit code 0;  | [!] Input stream closed. All saved data is kept. | **PASS** |

### 2. Vehicles

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-V01** Register a new vehicle (saved, linked to session ID) | 224000001 > 5 > 2 > 'abc 1234' > Sedan | `Vehicle ABC1234 (Sedan) registered successfully.`; vehicles.txt has `ABC1234\|Sedan\|224000001`;  | Select vehicle type (1-5): [OK] Vehicle ABC1234 (Sedan) registered successfully. | **PASS** |
| **TC-V02** Retrieve saved vehicle after restart | 224000001 > 5 > 1 | `ABC1234`; `Parked at B01-F01-P07`;  | [i] Active parking: ABC1234 is Parked at B01-F01-P07. | **PASS** |
| **TC-V03** Duplicate plate, different format (own vehicle) | 224000001 > add 'ABC-1234' | `This vehicle is already registered under your Student ID.`; vehicles.txt: 1 line(s) match `^ABC1234`;  | Enter plate number (e.g. ABC 1234), or 0 to cancel: [X] This vehicle is already registered under your Student ID. | **PASS** |
| **TC-V04** Duplicate plate of another student (owner not revealed) | 224000005 > add 'xyz 999' | `This plate number is already registered in the system.`; NOT `224000003`;  | Enter plate number (e.g. ABC 1234), or 0 to cancel: [X] This plate number is already registered in the system. | **PASS** |
| **TC-V05** Student with several vehicles | 224000004 > 5 > 1 | `TWO111`; `TWO222`; `Total: 2 vehicle(s)`;  | 1. TWO111 Sedan Not parked | **PASS** |
| **TC-V06** Enter building choosing one of several vehicles | 224000004 > 1 > vehicle 2 > accept | `Your registered vehicles:`; `Selected vehicle: TWO222 (Pickup)`; `PARKING ACCESS GRANTED`; parking_assignments.txt has `4\|224000004\|TWO222\|1\|Standard\|-\|`;  | Your registered vehicles: | **PASS** |
| **TC-V07** Enter with saved vehicle (no re-registration) | 224000002 > 1 > vehicle 1 > accept | `Selected vehicle: ACC111 (Van)`; `Parking Type : Accessible`; NOT `Enter plate number`;  | Selected vehicle: ACC111 (Van) | **PASS** |
| **TC-V08** Update vehicle type | 224000004 > 5 > 3 > vehicle 1 > type > SUV | `Vehicle updated: TWO111 (SUV).`; vehicles.txt has `TWO111\|SUV\|224000004`;  | Select vehicle type (1-5): [OK] Vehicle updated: TWO111 (SUV). | **PASS** |
| **TC-V09** Update plate number (no active assignment) | 224000004 > update plate 'new 555' | `Vehicle updated: NEW555 (Sedan).`; vehicles.txt has `NEW555\|Sedan\|224000004`; vehicles.txt has NOT `TWO111`;  | Enter your choice: Enter the new plate number (0 to cancel): [OK] Vehicle updated: NEW555 (Sedan). | **PASS** |
| **TC-V10** Plate change blocked while vehicle is parked | 224000001 > update plate | `The plate number cannot be changed while the vehicle has an active`; vehicles.txt has `ABC1234\|Sedan\|224000001`;  | Enter your choice: [X] The plate number cannot be changed while the vehicle has an active | **PASS** |
| **TC-V11** Plate change to an existing plate | 224000004 > update plate 'TWO222' | `This plate number is already registered in the system. No changes were made.`;  | Enter your choice: Enter the new plate number (0 to cancel): [X] This plate number is already registered in the system. No changes were made. | **PASS** |
| **TC-V12** Delete vehicle without active assignment | 224000004 > 5 > 4 > vehicle 2 > Y | `Vehicle TWO222 deleted.`; vehicles.txt has NOT `TWO222`;  | Select the vehicle to delete (1-2, 0 to cancel): Delete vehicle TWO222? (Y/N): [OK] Vehicle TWO222 deleted. | **PASS** |
| **TC-V13** Delete parked vehicle is refused | 224000001 > 5 > 4 > vehicle 1 | `Vehicle ABC1234 has an active parking assignment.`; `It cannot be deleted.`; vehicles.txt has `ABC1234`;  | Select the vehicle to delete (1-1, 0 to cancel): [X] Vehicle ABC1234 has an active parking assignment. | **PASS** |
| **TC-V14** Delete vehicle that has history keeps the history | 224000006 > delete OLD777 > Y | `Vehicle OLD777 deleted.`; `Past parking records of this vehicle are kept as history.`; parking_assignments.txt has `1\|224000006\|OLD777\|2\|Standard\|B01-F02-P03\|`;  | Select the vehicle to delete (1-1, 0 to cancel): Delete vehicle OLD777? (Y/N): [OK] Vehicle OLD777 deleted. | **PASS** |
| **TC-V15** Search own vehicle (normalized input) | 224000004 > 5 > 5 > 'two-111' | `Vehicle found.`; `Plate Number : TWO111`;  | Enter plate number to search: [OK] Vehicle found. | **PASS** |
| **TC-V16** Search another student's vehicle is not revealed | 224000004 > search 'ABC1234' | `No vehicle with plate 'ABC1234' is registered under your Student ID.`; NOT `224000001`;  | Enter plate number to search: [X] No vehicle with plate 'ABC1234' is registered under your Student ID. | **PASS** |
| **TC-V17** Invalid plate characters / length | 224000005 > add 'A@#', 'AB' | 2 line(s) match `Invalid plate number`; `Vehicle registration cancelled.`;  | Enter plate number (e.g. ABC 1234), or 0 to cancel: [i] Vehicle registration cancelled. | **PASS** |
| **TC-V18** Maximum vehicles per student | 224000005 > add 5 vehicles > add 6th | `You already have the maximum of 5 registered vehicles.`; vehicles.txt: 5 line(s) match `224000005$`;  | [X] You already have the maximum of 5 registered vehicles. | **PASS** |

### 3. Floors, recommendation and capacity

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-F01** First run creates 250 spaces (200 Standard / 50 Accessible) | 0 (shut down) | `Creating the initial building layout.`; `Parking spaces : 250`; parking_spaces.txt: 200 line(s) match `\\|Standard\\|Available$`; parking_spaces.txt: 50 line(s) match `\\|Accessible\\|Available$`;  | [i] No parking space records found. Creating the initial building layout. | **PASS** |
| **TC-F02** Each floor: 40 Standard + 10 Accessible | 224000002 > 9 (statistics) | 5 line(s) match `^ F0[1-5] +Standard +40 +0 +0 +40$`; 5 line(s) match `^ +Accessible +10 +0 +0 +10$`; parking_spaces.txt: 40 line(s) match `^B01-F03-.*\\|Standard\\|`; parking_spaces.txt: 10 line(s) match `^B01-F05-P(4[1-9]\|50)\\|.*\\|Accessible\\|`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-F03** Floor 1 recommended when available | 224000001 > 6 | `Nearest suitable floor now: Floor 01 (Standard).`; matches `F01 +40 +Available << Recommended`;  | [i] Nearest suitable floor now: Floor 01 (Standard). | **PASS** |
| **TC-F04** Floor 2 recommended when Floor 1 Standard is full | 224000001 > 6 | `Nearest suitable floor now: Floor 02 (Standard).`; matches `F01 +0 +Unavailable for you`;  | [i] Nearest suitable floor now: Floor 02 (Standard). | **PASS** |
| **TC-F05** Brief example, regular student (blocked / unavailable / recommended) | 224000001 > 6 | matches `F01 +0 +Blocked \(full\)`; matches `F02 +0 +Unavailable for you`; matches `F03 +2 +Available << Recommended`; matches `F04 +4 +Available$`; matches `F05 +6 +Available$`;  | F01 0 Blocked (full) | **PASS** |
| **TC-F06** Brief example, permit holder (same floors) | 224000002 > 6 | matches `F01 +0 +0 +Blocked \(full\)`; matches `F02 +0 +1 +Available << Recommended`; `Nearest suitable floor now: Floor 02 (Accessible).`;  | F01 0 0 Blocked (full) | **PASS** |
| **TC-F07** Regular student cannot choose an Accessible-only floor | 224000001 > 1 > register > choose floor 2 > cancel | `Floor 02 has no available Standard capacity (Unavailable for you).`; `Access Gate: CLOSED`; NOT `GATE OPEN`;  | Enter your choice: Enter floor number (1-5): [X] Floor 02 has no available Standard capacity (Unavailable for you). | **PASS** |
| **TC-F08** Pending consumes capacity: 3rd student moves to next floor | 3 regular students enter one after another | parking_assignments.txt has `224000001\|R1001\|3\|Standard\|-\|`; parking_assignments.txt has `224000003\|R1003\|3\|Standard\|-\|`; parking_assignments.txt has `224000004\|R1004\|4\|Standard\|-\|`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-F09** Floor becomes available again after release | 225000001 exits; 224000001 views floors | `PARKING RELEASED`; `Nearest suitable floor now: Floor 01 (Standard).`;  | PARKING RELEASED | **PASS** |
| **TC-F10** All Standard full: regular student refused, gate closed | 224000001 > 1 | `No Suitable Parking Available.`; `Access Gate: CLOSED`; NOT `GATE OPEN`; NOT `Enter plate number`;  | No Suitable Parking Available. | **PASS** |
| **TC-F11** All Standard full: permit holder still gets Accessible | 224000002 > 6 | `Nearest suitable floor now: Floor 01 (Accessible).`;  | [i] Nearest suitable floor now: Floor 01 (Accessible). | **PASS** |
| **TC-F12** Whole building full: no entry for anyone | 224000002 > 1 | `No Suitable Parking Available.`; `Access Gate: CLOSED`; NOT `GATE OPEN`;  | No Suitable Parking Available. | **PASS** |
| **TC-F13** Permit holder switches to Standard | 224000002 > 1 > register > 3 (switch) > 1 | `Switched to Standard parking.`; `Parking Type : Standard`;  | Enter your choice: [i] Switched to Standard parking. | **PASS** |
| **TC-F14** Student chooses a different floor | 224000005 > 1 > register > 2 > floor 4 | `Selected Floor : 04`; `Parking Type : Accessible`;  | Selected Floor : 04 | **PASS** |
| **TC-F15** Statistics (brief example: 150 parked, 20 pending) | 224000002 > 9 | `Occupancy Rate : 60.00 %`; `Capacity Utilization : 68.00 %`; `Available Capacity : 80`;  | Occupancy Rate : 60.00 % | **PASS** |

### 4. Two-stage assignment (Pending / Parked)

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-P01** Create Pending assignment; no parking number shown | 224000001 > 1 > register > accept | `PARKING ACCESS GRANTED`; `Status : Pending`; `GATE OPEN`; NOT `Parking Number`; parking_assignments.txt has `1\|224000001\|ABC1234\|1\|Standard\|-\|`;  | PARKING ACCESS GRANTED | **PASS** |
| **TC-P02** Pending deducts exactly one capacity | enter, then 6 (floors) | matches `F01 +39 +Available << Recommended`;  | F01 39 Available << Recommended | **PASS** |
| **TC-P03** Choosing a full floor is refused | 224000001 > 1 > register > choose floor 1 | `Floor 01 has no available Standard capacity (Blocked (full)).`;  | Enter your choice: Enter floor number (1-5): [X] Floor 01 has no available Standard capacity (Blocked (full)). | **PASS** |
| **TC-P04** Confirm a valid parking number | 224000003 > 2 > 8 | `Parking Location Confirmed.`; `Location : B01-F01-P08`; parking_assignments.txt has `3\|224000003\|XYZ999\|1\|Standard\|B01-F01-P08\|`; parking_spaces.txt has `B01-F01-P08\|1\|8\|Standard\|Occupied`;  | [OK] Parking Location Confirmed. | **PASS** |
| **TC-P05** Pending -> Parked does not deduct capacity twice | 6, confirm 8, 6 | 2 line(s) match `F01 +38 +Available`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-P06** Occupied space refused; Pending kept | 224000003 > 2 > 7 | `B01-F01-P07 is already occupied.`; `Your entry is still Pending.`; parking_assignments.txt has `3\|224000003\|XYZ999\|1\|Standard\|-\|`;  | Enter your actual parking number (1-50), full Parking ID, or 0 to go back: [X] B01-F01-P07 is already occupied. Please check the number on your space. | **PASS** |
| **TC-P07** Non-existent space / out of range | enter F1, confirm 10, then 55 | `Parking space B01-F01-P10 does not exist.`; `Parking number must be between 1 and 50.`;  | Enter your actual parking number (1-50), full Parking ID, or 0 to go back: [X] Parking space B01-F01-P10 does not exist. | **PASS** |
| **TC-P08** Space on a different floor refused | 224000003 > 2 > B01-F02-P08 | `Parking B01-F02-P08 is on Floor 02, but your entry is for Floor 01.`;  | Enter your actual parking number (1-50), full Parking ID, or 0 to go back: [X] Parking B01-F02-P08 is on Floor 02, but your entry is for Floor 01. | **PASS** |
| **TC-P09** Space of a different type refused (permit holder reserved Standard) | 224000002 > 1 > switch to Standard > confirm 45 | `B01-F01-P45 is an Accessible space, but your entry reserved Standard parking.`;  | Enter your actual parking number (1-50), full Parking ID, or 0 to go back: [X] B01-F01-P45 is an Accessible space, but your entry reserved Standard parking. | **PASS** |
| **TC-P10** Regular student cannot confirm an Accessible space | 224000003 > 2 > 45 | `B01-F01-P45 is an Accessible space. Your Student ID has no accessible parking permit.`;  | Enter your actual parking number (1-50), full Parking ID, or 0 to go back: [X] B01-F01-P45 is an Accessible space. Your Student ID has no accessible parking permit. | **PASS** |
| **TC-P11** Cancel Pending returns capacity | 224000003 > 4 > Y > 6 | `ENTRY CANCELLED`; `Not confirmed (reserved capacity returned)`; matches `F01 +39 +Available`; parking_assignments.txt: 1 line(s) match `^3\\|224000003\\|XYZ999\\|1\\|Standard\\|-\\|01/09/2026\\|08:10\\|-\\|[0-9/]{10} [0-9:]{5}\\|Released$`;  | ENTRY CANCELLED | **PASS** |
| **TC-P12** Invalid Parking ID format | 224000003 > 2 > hello | `Invalid Parking ID. Use the format B01-Fxx-Pxx`;  | Enter your actual parking number (1-50), full Parking ID, or 0 to go back: [X] Invalid Parking ID. Use the format B01-Fxx-Pxx (floor 01-05, space 01-50). | **PASS** |
| **TC-P13** Second entry while active is refused | 224000001 > 1 | `You already have an active parking assignment:`; `Access Gate: CLOSED`; NOT `GATE OPEN`;  | [X] You already have an active parking assignment: | **PASS** |
| **TC-P14** Confirm when already Parked | 224000001 > 2 | `Your parking location is already confirmed.`;  | [i] Your parking location is already confirmed. | **PASS** |
| **TC-P15** Confirm without an entry | 224000001 > 2 | `You have no active parking entry.`;  | [X] You have no active parking entry. | **PASS** |

### 5. Find My Vehicle

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-FV01** Parked vehicle: building, floor, parking, map highlight | 224000001 > 3 > Y | `VEHICLE FOUND`; `Location : B01-F01-P07`; `Parking : P07`; `07:**`;  | VEHICLE FOUND | **PASS** |
| **TC-FV02** Pending vehicle: location not invented | 224000003 > 3 | `Actual parking number has not`; `been confirmed yet.`; `Floor : 01`; NOT `VEHICLE FOUND`;  | [!] Actual parking number has not | **PASS** |
| **TC-FV03** Registered vehicle not parked | 224000004 > 3 | `Vehicle registered, but not`; `currently parked.`;  | [i] Vehicle registered, but not | **PASS** |
| **TC-FV04** No registered vehicle | 224000005 > 3 | `No Registered Vehicle Found.`;  | [X] No Registered Vehicle Found. | **PASS** |
| **TC-FV05** Map and search never reveal other students' vehicles | 224000004 > map F1 > search P07 | `07:SO`; `Availability : Occupied`; NOT `ABC1234`; NOT `224000001`;  | 01:SA 02:SA 03:SA 04:SA 05:SA 06:SA 07:SO 08:SA 09:SA 10:SA  | **PASS** |

### 6. Exit and release

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-E01** Release a Parked assignment | 224000001 > 4 > Y | `PARKING RELEASED`; `Status : Released`; `GATE OPEN`; parking_spaces.txt has `B01-F01-P07\|1\|7\|Standard\|Available`; matches `Thank you.`;  | PARKING RELEASED | **PASS** |
| **TC-E02** Released record stored with release time | 224000001 > 4 > Y | parking_assignments.txt: 1 line(s) match `^2\\|224000001\\|ABC1234\\|1\\|Standard\\|B01-F01-P07\\|01/09/2026\\|08:00\\|01/09/2026 08:04\\|[0-9]{2}/[0-9]{2}/[0-9]{4} [0-9]{2}:[0-9]{2}\\|Released$`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-E03** Release cannot happen twice | 4 > Y, then 4 again | `You have no active parking assignment.`; `No parking space was changed.`;  | [i] You have no active parking assignment. | **PASS** |
| **TC-E04** Released space can be used by another student | 224000001 exits; 224000003 confirms 7 | `Location : B01-F01-P07`; `Parking Location Confirmed.`;  | Location : B01-F01-P07 | **PASS** |
| **TC-E05** Logout does not release parking (also after restart) | logout, restart, 224000001 > 3 | `Logged out.`; `VEHICLE FOUND`; parking_assignments.txt has `2\|224000001\|ABC1234\|1\|Standard\|B01-F01-P07\|`;  | Enter your choice: [OK] Logged out. Logout ends this session only; | **PASS** |
| **TC-E06** Departure not confirmed: nothing changes | 224000001 > 4 > N | `No changes made. Your assignment is still Parked.`; parking_spaces.txt has `B01-F01-P07\|1\|7\|Standard\|Occupied`;  | Confirm departure and release this parking space? (Y/N): [i] No changes made. Your assignment is still Parked. | **PASS** |

### 7. Parking records (Maintenance Mode)

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-M01** Wrong maintenance key | M > wrong | `Invalid maintenance key. Access denied.`; NOT `MAINTENANCE MODE\n`;  | Enter maintenance key: [X] Invalid maintenance key. Access denied. | **PASS** |
| **TC-M02** Add a parking space | M > key > 2 > floor 1 > number 10 > Standard | `Parking space B01-F01-P10 (Standard) added.`; parking_spaces.txt has `B01-F01-P10\|1\|10\|Standard\|Available`; `Floor 01 now has 40 Standard and 10 Accessible spaces.`;  | Parking type: [OK] Parking space B01-F01-P10 (Standard) added. | **PASS** |
| **TC-M03** Add duplicate Parking ID refused | M > key > 2 > 1 > 7 | `Parking space B01-F01-P07 already exists. Duplicate IDs are not allowed.`;  | Floor number (1-5): Parking number (1-50): [X] Parking space B01-F01-P07 already exists. Duplicate IDs are not allowed. | **PASS** |
| **TC-M04** Floor outside 1-5 refused | M > key > 2 > floor 6, 0, then 1 > 7 | 2 line(s) match `Please enter a number between 1 and 5.`; `already exists`;  | Floor number (1-5): Parking number (1-50): [X] Parking space B01-F01-P07 already exists. Duplicate IDs are not allowed. | **PASS** |
| **TC-M05** Update parking type; statistics follow the records | M > key > 3 > B01-F05-P40 > Y; then student stats | `Parking space B01-F05-P40 is now Accessible.`; parking_spaces.txt has `B01-F05-P40\|5\|40\|Accessible\|Available`; matches `F05 +Standard +39 `; matches `^ +Accessible +11 `;  | Change B01-F05-P40 from Standard to Accessible? (Y/N): [OK] Parking space B01-F05-P40 is now Accessible. | **PASS** |
| **TC-M06** Delete an available parking space | M > key > 4 > B01-F05-P50 > Y | `Parking space B01-F05-P50 deleted.`; parking_spaces.txt has NOT `B01-F05-P50`;  | Delete parking space B01-F05-P50? (Y/N): [OK] Parking space B01-F05-P50 deleted. | **PASS** |
| **TC-M07** Delete an occupied space refused | M > key > 4 > B01-F01-P07 | `is occupied by a parked vehicle.`; parking_spaces.txt has `B01-F01-P07`;  | [X] Parking space B01-F01-P07 is occupied by a parked vehicle. | **PASS** |
| **TC-M08** Delete/update refused when capacity < Parked + Pending | 2 students fill F3; M > delete P40; update P39 | 2 line(s) match `Floor 03 Standard capacity is fully reserved \(30 parked \+ 10 pending of 40 spaces\)`; parking_spaces.txt has `B01-F03-P40\|3\|40\|Standard`; parking_spaces.txt has `B01-F03-P39\|3\|39\|Standard`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-M09** Show occupied / available spaces | M > key > 1 > F1 occupied; 1 > F1 available | `Spaces shown: 1`; `Spaces shown: 49`; matches `B01-F01-P07 +01 +P07 +Standard +Occupied`;  | Spaces shown: 1 | **PASS** |
| **TC-M10** Assignment records (active + history) | M > key > 5 > all | `Records shown: 3 of 3`; matches `Released$`;  | Records shown: 3 of 3 | **PASS** |
| **TC-M11** Consistency check reports problems without deleting data | start; M > key > 6 | `parking availability value(s) did not match the assignments and were rebuilt.`; `Assignment #2: vehicle GHOST1 is not registered.`; `Records were not changed automatically.`; parking_assignments.txt has `2\|224000004\|GHOST1\|`;  | [!] 2 parking availability value(s) did not match the assignments and were rebuilt. | **PASS** |

### 8. Files and robustness

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-FL01** Restart restores Pending, Parked and history | run 1: park, pending, history; restart; run 2: find + records | `Assignment records : 3 (2 active)`; `Location : B01-F01-P07`; `Actual parking number has not`; `Records shown: 3 of 3`;  | Assignment records : 3 (2 active) | **PASS** |
| **TC-FL02** Missing data files (first run) | 0 | `vehicles.txt not found.`; `parking_assignments.txt not found.`; `Parking spaces : 250`; file `parking_spaces.txt` exists;  | [i] vehicles.txt not found. Starting with no registered vehicles. | **PASS** |
| **TC-FL03** Empty data files | 0 | `Creating the initial building layout.`; `Registered vehicles : 0`; `Parking spaces : 250`;  | [i] No parking space records found. Creating the initial building layout. | **PASS** |
| **TC-FL04** Students file missing: system does not start | (none) | `Cannot open`; `System cannot start. Gate Closed.`; exit code 1;  | [X] Cannot open tests/results/work/TC-FL04/students.txt. | **PASS** |
| **TC-FL05** Corrupted lines skipped and original backed up | 0 | `vehicles.txt line 5 skipped: expected 3 fields.`; `skipped: duplicate plate number.`; `skipped: invalid plate number.`; `skipped: unknown vehicle type.`; `skipped: floor out of range.`; `skipped: duplicate Parking ID.`; `invalid line(s) ignored. Original kept in`; file `vehicles.txt.bak` exists; file `parking_assignments.txt.bak` exists; vehicles.txt.bak has `THIS LINE IS BROKEN`;  | [!] vehicles.txt line 5 skipped: expected 3 fields. | **PASS** |
| **TC-FL06** Windows line endings (CR LF) in students file | 224000002 | `Accessible Permit : Yes (detected automatically)`;  | Accessible Permit : Yes (detected automatically) | **PASS** |
| **TC-FL07** Assignment array full: overflow line skipped, entry refused | start; 224000001 > 1 > vehicle 1 > accept | `skipped: assignment storage is full.`; `Assignment storage is full. Entry cannot be recorded.`; `Access Gate: CLOSED`; NOT `GATE OPEN`;  | [!] parking_assignments.txt line 2003 skipped: assignment storage is full. | **PASS** |
| **TC-FL08** Save failure: vehicle not registered | read-only data folder; add vehicle | `Could not save vehicle data. The vehicle was NOT registered.`; NOT `registered successfully`; vehicles.txt has NOT `ABC1234`;  | Select vehicle type (1-5): [X] Could not save vehicle data. The vehicle was NOT registered. | **PASS** |
| **TC-FL09** Save failure: gate stays closed | read-only data folder; 224000004 enters | `Could not save the parking assignment. Entry was NOT granted.`; `Access Gate: CLOSED`; NOT `GATE OPEN`; NOT `PARKING ACCESS GRANTED`;  | Enter your choice: [X] Could not save the parking assignment. Entry was NOT granted. | **PASS** |
| **TC-FL10** Save failure: confirmation not recorded | read-only data folder; 224000003 confirms 8 | `Location NOT confirmed; entry is still Pending.`; NOT `Parking Location Confirmed.`;  | Enter your actual parking number (1-50), full Parking ID, or 0 to go back: [X] Could not save the assignment. Location NOT confirmed; entry is still Pending. | **PASS** |
| **TC-FL11** Save failure: release not recorded | read-only data folder; 224000001 exits | `Could not save the assignment. Parking was NOT released.`; NOT `PARKING RELEASED`;  | Confirm departure and release this parking space? (Y/N): [X] Could not save the assignment. Parking was NOT released. | **PASS** |
| **TC-NT01** Student changes own permit | - | - | Not tested automatically: There is no menu path or input that edits students.txt (by design). TC-A01 checks the file is unchanged after a session. | **NOT TESTED** |
| **TC-NT02** Statistics with 0 parking spaces (UI) | - | - | Not tested automatically: Reaching 0 spaces needs 250 manual deletions; division by zero is covered by unit test 'Percentage with total 0 returns 0'. | **NOT TESTED** |
| **TC-NT03** Windows build and console | - | - | Not tested automatically: Tests ran on Linux (g++). The program uses only standard C++; build steps for Windows are in README.md and must be run by the team. | **NOT TESTED** |


### Unit test output

```
=== Capacity formula ===
PASS  Standard example: 40 - 30 - 8 = 2
PASS  Accessible example: 10 - 7 - 2 = 1
PASS  Inconsistent data never gives negative capacity
=== Rates (division by zero) ===
PASS  Occupancy 150/250 = 60%
PASS  Utilization (150+20)/250 = 68%
PASS  Percentage with total 0 returns 0 (no division by zero)
=== Parking ID ===
PASS  buildParkingID(3,7) = B01-F03-P07
PASS  parse B01-F05-P50
PASS  floor 6 rejected
PASS  space 51 rejected
PASS  other building rejected
PASS  wrong length rejected
=== Input helpers ===
PASS  trim removes spaces and Windows CR
PASS  9-digit Student ID accepted
PASS  letters in Student ID rejected
PASS  10 digits rejected
PASS  empty Student ID rejected
PASS  parseInteger rejects 12a
PASS  parseInteger accepts ' 42 '
=== Plate normalization ===
PASS  normalizePlate('abc 12-34') = ABC1234
PASS  ABC1234 valid
PASS  too short plate rejected
PASS  plate without digits rejected
PASS  plate with | rejected (protects file format)
=== File line splitting ===
PASS  splitLine A|B|C -> 3 fields
PASS  empty middle field kept
PASS  too many fields are counted without writing outside the array
=== Eligibility ===
PASS  regular student may use Standard
PASS  regular student may NOT use Accessible
PASS  permit holder may use Accessible
PASS  permit holder may use Standard
=== Initial building ===
PASS  250 spaces created
PASS  every floor has 40 Standard + 10 Accessible
PASS  empty building: regular student -> Floor 1 Standard
PASS  empty building: permit holder -> Floor 1 Accessible
=== Brief example (section 19) ===
PASS  F3 Standard: 40 - 30 parked - 8 pending = 2
PASS  F4 Accessible: 10 - 7 - 2 = 1
PASS  F1 Blocked for regular student
PASS  F2 unavailable for regular student
PASS  F2 available for permit holder
PASS  regular student -> Floor 3
PASS  permit holder -> Floor 2 Accessible
=== Pending -> Parked does not deduct capacity twice ===
PASS  free F3 space can be confirmed
PASS  occupied space rejected
PASS  Accessible space rejected for regular student
PASS  space on another floor rejected
PASS  available capacity unchanged after confirm
=== Release returns capacity ===
PASS  capacity +1 after release
PASS  released space is available again

Unit tests: 49 passed, 0 failed.
```
