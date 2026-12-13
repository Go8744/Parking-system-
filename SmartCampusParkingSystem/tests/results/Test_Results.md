# Test Results — Smart Campus Parking System

> Generated automatically by `tests/run_tests.sh` on 13/12/2026 11:35 (Linux, g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0).
> Every **Actual Output** below was produced by running the real program; nothing was written by hand.
> Full console output of each case: `tests/results/outputs/<ID>.txt`.

**Console test cases:** 100 passed, 0 failed, 3 not tested automatically (reason given).

**Unit tests (`tests/unit_tests.cpp`):** Unit tests: 56 passed, 0 failed. Exit code 0.

### 1. Student access

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-A01** Registered regular student | 224000001, logout, shut down | `Access Granted.`; `Accessible Permit : No (Standard parking only)`; `Logged out.`; students.txt has `224000001\|No`;  | [OK] Access Granted. | **PASS** |
| **TC-A02** Registered student with accessible permit (detected automatically) | 224000002 | `Accessible Permit : Yes (detected automatically)`;  | Accessible Permit : Yes (detected automatically) | **PASS** |
| **TC-A03** Unregistered Student ID | 224999999 | `Student Not Registered.`; `Access Denied.`; `Gate Closed.`; `System shut down`; NOT `Access Granted`; exit code 0;  | Student Not Registered. | **PASS** |
| **TC-A04** Empty Student ID | (Enter), then 224000001 | `Student ID cannot be empty.`; `Access Granted.`;  | Enter your Student ID: [X] Student ID cannot be empty. | **PASS** |
| **TC-A05** Letters / wrong length | abc, 22400, then 224000001 | 2 line(s) match `Invalid Student ID. It must contain exactly 9 digits.`; `Access Granted.`;  | [OK] Access Granted. | **PASS** |
| **TC-A06** Three invalid attempts | abc, 12, x!y | `Too many invalid attempts.`; `Gate Closed.`; NOT `Access Granted`;  | [X] Too many invalid attempts. | **PASS** |
| **TC-A07** Invalid menu input does not crash | 224000001, 15, hello, 0 | `Please enter a number between 0 and 8.`; `Please enter a whole number.`; `Logged out.`;  | Enter your choice: [X] Please enter a number between 0 and 8. | **PASS** |
| **TC-A08** Student menu has no building maintenance functions | 224000001, logout | NOT `Add Parking Space`; NOT `Delete Parking Space`; NOT `Update Parking Space`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-A09** Input ends unexpectedly (EOF) | 224000001 then end of input | `Input stream closed. All saved data is kept.`; exit code 0;  | [!] Input stream closed. All saved data is kept. | **PASS** |

### 2. Vehicles (entry by Student ID; no ownership, no pre-registration)

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-V01** Enter with a vehicle that was never registered | 224000001 > 1 > 'abc 1234' > Sedan > accept > 7 | `New vehicle. Its details will be saved when your entry succeeds.`; `PARKING ACCESS GRANTED`; vehicles.txt has `ABC1234\|Sedan\|224000001`; parking_assignments.txt has `\|224000001\|ABC1234\|Sedan\|1\|Standard\|B01-F01-P07\|`;  | Enter plate number (e.g. ABC 1234), or 0 to cancel: [i] New vehicle. Its details will be saved when your entry succeeds. | **PASS** |
| **TC-V02** Vehicle already in records: details retrieved and confirmed (no duplicate) | 224000004 > 1 > 'two-111' > Y > accept > 8 | `Vehicle found in records: TWO111 (Sedan).`; vehicles.txt: 1 line(s) match `^TWO111\\|`; parking_assignments.txt has `4\|224000004\|TWO111\|Sedan\|1\|Standard\|B01-F01-P08\|`;  | Enter plate number (e.g. ABC 1234), or 0 to cancel: [i] Vehicle found in records: TWO111 (Sedan). | **PASS** |
| **TC-V03** Vehicle in records with corrected type | 224000004 > 1 > TWO222 > N > SUV > accept > 8 | `Vehicle for this visit: TWO222 (SUV)`; vehicles.txt has `TWO222\|SUV\|224000004`; parking_assignments.txt has `4\|224000004\|TWO222\|SUV\|1\|`;  | Vehicle for this visit: TWO222 (SUV) | **PASS** |
| **TC-V04** Same vehicle used by two students in two different visits | 224000001 parks CAR100 and exits; 224000003 enters with CAR100 | parking_assignments.txt: 1 line(s) match `^1\\|224000001\\|CAR100\\|Sedan\\|.*\\|Released$`; parking_assignments.txt: 1 line(s) match `^2\\|224000003\\|CAR100\\|Sedan\\|1\\|Standard\\|B01-F01-P08\\|.*\\|Parked$`; vehicles.txt: 1 line(s) match `^CAR100\\|Sedan\\|224000003$`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-V05** Vehicle with an active assignment cannot enter again (other student not revealed) | 224000005 > 1 > 'abc1234' > 0 | `Vehicle ABC1234 already has an active parking assignment.`; `A vehicle cannot have two active assignments.`; `Entry cancelled. No data was changed.`; `Access Gate: CLOSED`; NOT `224000001`; parking_assignments.txt: 1 line(s) match `\\|ABC1234\\|`;  | Enter plate number (e.g. ABC 1234), or 0 to cancel: [X] Vehicle ABC1234 already has an active parking assignment. | **PASS** |
| **TC-V06** No per-student vehicle limit: 6 different vehicles in 6 visits | 224000005: 6 x (enter P100x > accept > 41 > exit) | parking_assignments.txt: 6 line(s) match `\\|224000005\\|P100[1-6]\\|Sedan\\|.*Released$`; vehicles.txt: 6 line(s) match `\\|224000005$`; NOT `maximum`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-V07** Add vehicle record (optional service) | 224000001 > 4 > 2 > 'abc 1234' > Sedan | `Vehicle record ABC1234 (Sedan) added.`; vehicles.txt has `ABC1234\|Sedan\|224000001`;  | Select vehicle type (1-5): [OK] Vehicle record ABC1234 (Sedan) added. | **PASS** |
| **TC-V08** Add a plate already in records: no duplicate, nobody revealed | 224000005 > add 'ABC-1234' | `Vehicle ABC1234 is already in the vehicle records. No duplicate was created.`; vehicles.txt: 1 line(s) match `^ABC1234`; NOT `224000001`;  | Enter plate number (e.g. ABC 1234), or 0 to cancel: [i] Vehicle ABC1234 is already in the vehicle records. No duplicate was created. | **PASS** |
| **TC-V09** Update vehicle type (no active assignment) | 224000005 > 4 > 3 > TWO111 > type > SUV | `Vehicle record updated: TWO111 (SUV).`; vehicles.txt has `TWO111\|SUV\|`;  | Select vehicle type (1-5): [OK] Vehicle record updated: TWO111 (SUV). | **PASS** |
| **TC-V10** Correct a plate that has history: history unchanged | 224000005 > update OLD777 plate > 'new 777' | `Vehicle record updated: NEW777 (Sedan).`; vehicles.txt has `NEW777\|Sedan\|`; vehicles.txt has NOT `OLD777\|`; parking_assignments.txt has `1\|224000006\|OLD777\|Sedan\|2\|Standard\|B01-F02-P03\|`;  | Enter your choice: Enter the new plate number (0 to cancel): [OK] Vehicle record updated: NEW777 (Sedan). | **PASS** |
| **TC-V11** Update refused while the vehicle has an active assignment | 224000004 > update ABC1234 | `Vehicle ABC1234 has an active parking assignment.`; `Its record cannot be changed until the vehicle exits the building.`; vehicles.txt has `ABC1234\|Sedan\|224000001`;  | Enter the plate number of the vehicle record to update (0 to cancel): [X] Vehicle ABC1234 has an active parking assignment. | **PASS** |
| **TC-V12** Plate correction to an existing plate refused | 224000004 > update TWO111 plate > TWO222 | `Plate TWO222 is already in the vehicle records. No changes were made.`;  | Enter your choice: Enter the new plate number (0 to cancel): [X] Plate TWO222 is already in the vehicle records. No changes were made. | **PASS** |
| **TC-V13** Delete vehicle record without active assignment | 224000004 > 4 > 4 > TWO222 > Y | `Vehicle record TWO222 deleted.`; vehicles.txt has NOT `TWO222`;  | Enter the plate number of the vehicle record to delete (0 to cancel): Delete vehicle record TWO222? (Y/N): [OK] Vehicle record TWO222 deleted. | **PASS** |
| **TC-V14** Delete refused while the vehicle has an active (Pending) assignment | 224000004 > delete XYZ999 | `Vehicle XYZ999 has an active parking assignment.`; `It cannot be deleted until the vehicle exits the building.`; vehicles.txt has `XYZ999`;  | Enter the plate number of the vehicle record to delete (0 to cancel): [X] Vehicle XYZ999 has an active parking assignment. | **PASS** |
| **TC-V15** Delete record with history: history kept, vehicle can enter again | 224000006 > delete OLD777 > Y; then enter with OLD777 > 9 | `Vehicle record OLD777 deleted.`; `Past parking records of this vehicle are kept as history.`; `New vehicle.`; parking_assignments.txt has `1\|224000006\|OLD777\|Sedan\|2\|Standard\|B01-F02-P03\|`; vehicles.txt has `OLD777\|Sedan\|224000006`;  | Enter the plate number of the vehicle record to delete (0 to cancel): Delete vehicle record OLD777? (Y/N): [OK] Vehicle record OLD777 deleted. | **PASS** |
| **TC-V16** Search vehicle record (normalized); no student or location of others shown | 224000004 > 4 > 5 > 'abc-1234' | `Vehicle record found.`; `Plate Number : ABC1234`; `Vehicle Type : Sedan`; NOT `224000001`; NOT `B01-F01-P07`;  | Enter plate number to search (0 to cancel): [OK] Vehicle record found. | **PASS** |
| **TC-V17** Search the vehicle of my own current visit shows its location | 224000001 > 4 > 5 > ABC1234 | `Your current visit : Parked at B01-F01-P07`;  | Your current visit : Parked at B01-F01-P07 | **PASS** |
| **TC-V18** My Vehicles and Visits lists only my own visits | 224000006 > 4 > 1 | matches `OLD777 +Sedan +02 +B01-F02-P03 +30/08/2026 Released`; `Visits: 1`; NOT `ABC1234`; NOT `XYZ999`;  | OLD777 Sedan 02 B01-F02-P03 30/08/2026 Released | **PASS** |
| **TC-V19** Invalid plate characters / length at entry | 224000005 > 1 > 'A@#', 'AB', 0 | 2 line(s) match `Invalid plate number`; `Entry cancelled. No data was changed.`; `Access Gate: CLOSED`; NOT `GATE OPEN`;  | Enter plate number (e.g. ABC 1234), or 0 to cancel: [i] Entry cancelled. No data was changed. | **PASS** |
| **TC-V20** Entry cancelled at floor choice: no vehicle record is created | 224000001 > 1 > NEW500 > Sedan > 0 | `Entry cancelled.`; `Access Gate: CLOSED`; vehicles.txt has NOT `NEW500`; parking_assignments.txt: 0 line(s) match `^[0-9]`;  | Enter your choice: [i] Entry cancelled. | **PASS** |
| **TC-V21** Vehicle records array full: new plate refused, known plate still enters | start; 224000001 > 1 > NEW1 (refused); 1 > VEH0001 > Y > accept > 7 | `skipped: vehicle storage is full.`; `Vehicle record storage is full. Entry cannot be recorded.`; `Parking Location Confirmed.`; parking_assignments.txt has `\|224000001\|VEH0001\|Sedan\|1\|Standard\|B01-F01-P07\|`;  | [!] vehicles.txt line 2003 skipped: vehicle storage is full. | **PASS** |

### 3. Floors, recommendation and capacity

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-F01** First run creates 250 spaces (200 Standard / 50 Accessible) | 0 (shut down) | `Creating the initial building layout.`; `Parking spaces : 250`; parking_spaces.txt: 200 line(s) match `\\|Standard\\|Available$`; parking_spaces.txt: 50 line(s) match `\\|Accessible\\|Available$`;  | [i] No parking space records found. Creating the initial building layout. | **PASS** |
| **TC-F02** Each floor: 40 Standard + 10 Accessible | 224000002 > 8 (statistics) | 5 line(s) match `^ F0[1-5] +Standard +40 +0 +0 +40$`; 5 line(s) match `^ +Accessible +10 +0 +0 +10$`; parking_spaces.txt: 40 line(s) match `^B01-F03-.*\\|Standard\\|`; parking_spaces.txt: 10 line(s) match `^B01-F05-P(4[1-9]\|50)\\|.*\\|Accessible\\|`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-F03** Floor 1 recommended when available | 224000001 > 5 | `Nearest suitable floor now: Floor 01 (Standard).`; matches `F01 +40 +Available << Recommended`;  | [i] Nearest suitable floor now: Floor 01 (Standard). | **PASS** |
| **TC-F04** Floor 2 recommended when Floor 1 Standard is full | 224000001 > 5 | `Nearest suitable floor now: Floor 02 (Standard).`; matches `F01 +0 +Unavailable for you`;  | [i] Nearest suitable floor now: Floor 02 (Standard). | **PASS** |
| **TC-F05** Brief example, regular student (blocked / unavailable / recommended) | 224000001 > 5 | matches `F01 +0 +Blocked \(full\)`; matches `F02 +0 +Unavailable for you`; matches `F03 +2 +Available << Recommended`; matches `F04 +4 +Available$`; matches `F05 +6 +Available$`;  | F01 0 Blocked (full) | **PASS** |
| **TC-F06** Brief example, permit holder (same floors) | 224000002 > 5 | matches `F01 +0 +0 +Blocked \(full\)`; matches `F02 +0 +1 +Available << Recommended`; `Nearest suitable floor now: Floor 02 (Accessible).`;  | F01 0 0 Blocked (full) | **PASS** |
| **TC-F07** Regular student cannot choose an Accessible-only floor | 224000001 > 1 > REG100 > choose floor 2 > cancel | `Floor 02 has no available Standard capacity (Unavailable for you).`; `Access Gate: CLOSED`; NOT `GATE OPEN`; vehicles.txt has NOT `REG100`;  | Enter your choice: Enter floor number (1-5): [X] Floor 02 has no available Standard capacity (Unavailable for you). | **PASS** |
| **TC-F08** Pending consumes capacity: 3rd student moves to next floor | 3 regular students enter; each closes the program before confirming | parking_assignments.txt has `\|224000001\|R1001\|Sedan\|3\|Standard\|-\|`; parking_assignments.txt has `\|224000003\|R1003\|Sedan\|3\|Standard\|-\|`; parking_assignments.txt has `\|224000004\|R1004\|Sedan\|4\|Standard\|-\|`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-F09** Floor becomes available again after release | 225000001 exits; 224000001 views floors | `PARKING RELEASED`; `Nearest suitable floor now: Floor 01 (Standard).`;  | PARKING RELEASED | **PASS** |
| **TC-F10** All Standard full: regular student refused, gate closed | 224000001 > 1 | `No Suitable Parking Available.`; `Access Gate: CLOSED`; NOT `GATE OPEN`; NOT `Enter plate number`;  | No Suitable Parking Available. | **PASS** |
| **TC-F11** All Standard full: permit holder still gets Accessible | 224000002 > 5 | `Nearest suitable floor now: Floor 01 (Accessible).`;  | [i] Nearest suitable floor now: Floor 01 (Accessible). | **PASS** |
| **TC-F12** Whole building full: no entry for anyone | 224000002 > 1 | `No Suitable Parking Available.`; `Access Gate: CLOSED`; NOT `GATE OPEN`;  | No Suitable Parking Available. | **PASS** |
| **TC-F13** Permit holder switches to Standard | 224000002 > 1 > ACC500 > 3 (switch) > 1 > confirm 1 | `Switched to Standard parking.`; `Parking Type : Standard`; parking_assignments.txt has `\|224000002\|ACC500\|Sedan\|1\|Standard\|B01-F01-P01\|`;  | Enter your choice: [i] Switched to Standard parking. | **PASS** |
| **TC-F14** Student chooses a different floor | 224000005 > 1 > PRM100 > 2 > floor 4 > confirm 41 | `Selected Floor : 04`; `Parking Type : Accessible`; `Location : B01-F04-P41`;  | Selected Floor : 04 | **PASS** |
| **TC-F15** Statistics (brief example: 150 parked, 20 pending) | 224000002 > 8 | `Occupancy Rate : 60.00 %`; `Capacity Utilization : 68.00 %`; `Available Capacity : 80`;  | Occupancy Rate : 60.00 % | **PASS** |

### 4. Two-stage assignment (Pending / Parked) and mandatory confirmation

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-P01** Entry card without parking number, then confirmation screen at once | 224000001 > 1 > ABC1234 > Sedan > accept > 7 | `PARKING ACCESS GRANTED`; `Status : Pending`; `GATE OPEN`; NOT `Parking Number`; `Simulation: driving to Floor 01`; `CONFIRM PARKING LOCATION`; `Confirming your parking number is required to complete your entry.`; `Location saved successfully.`;  | PARKING ACCESS GRANTED | **PASS** |
| **TC-P02** Pending deducts exactly one capacity | 224000001 enters and closes the program; 224000003 views floors | matches `F01 +39 +Available << Recommended`;  | F01 39 Available << Recommended | **PASS** |
| **TC-P03** Choosing a full floor is refused | 224000001 > 1 > REG100 > choose floor 1 | `Floor 01 has no available Standard capacity (Blocked (full)).`;  | Enter your choice: Enter floor number (1-5): [X] Floor 01 has no available Standard capacity (Blocked (full)). | **PASS** |
| **TC-P04** Confirmation is mandatory: menu not shown until a valid number | enter > 0, hello (refused) > 7 | `Parking number must be between 1 and 50.`; `Invalid Parking ID.`; `Parking Location Confirmed.`; 2 line(s) match `^ 1. Enter Parking Building$`;  | Enter your actual parking number (1-50) or full Parking ID, or C to cancel this entry: [X] Parking number must be between 1 and 50. | **PASS** |
| **TC-P05** Logout is not possible before confirming | 224000003 (Pending) > 0 > 8 | `Parking number must be between 1 and 50.`; `Parking Location Confirmed.`; 1 line(s) match `Logged out.`;  | Enter your actual parking number (1-50) or full Parking ID, or C to cancel this entry: [X] Parking number must be between 1 and 50. | **PASS** |
| **TC-P06** Pending restored after the program was closed; must be completed at login | 224000003 logs in (Pending from earlier) > 8 | `You have an unfinished parking entry from 01/09/2026 08:10.`; `Actual parking number has not been confirmed yet.`; `Parking Location Confirmed.`; `Location : B01-F01-P08`; parking_assignments.txt has `3\|224000003\|XYZ999\|SUV\|1\|Standard\|B01-F01-P08\|`; parking_spaces.txt has `B01-F01-P08\|1\|8\|Standard\|Occupied`; 1 line(s) match `^ 1. Enter Parking Building$`;  | [!] You have an unfinished parking entry from 01/09/2026 08:10. | **PASS** |
| **TC-P07** Pending -> Parked does not deduct capacity twice | 224000004 views floors; 224000003 confirms 8 and views floors | 2 line(s) match `F01 +38 +Available`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-P08** Occupied space refused; Pending kept (program closed) | 224000003 > 7 > end of input | `B01-F01-P07 is already occupied.`; `Your entry is still Pending.`; parking_assignments.txt has `3\|224000003\|XYZ999\|SUV\|1\|Standard\|-\|`;  | Enter your actual parking number (1-50) or full Parking ID, or C to cancel this entry: [X] B01-F01-P07 is already occupied. Please check the number on your space. | **PASS** |
| **TC-P09** Non-existent space / out of range | enter F1, confirm 10, 55, then 11 | `Parking space B01-F01-P10 does not exist.`; `Parking number must be between 1 and 50.`; `Location : B01-F01-P11`;  | Enter your actual parking number (1-50) or full Parking ID, or C to cancel this entry: [X] Parking space B01-F01-P10 does not exist. | **PASS** |
| **TC-P10** Space on a different floor refused | 224000003 > B01-F02-P08 > 8 | `Parking B01-F02-P08 is on Floor 02, but your entry is for Floor 01.`;  | Enter your actual parking number (1-50) or full Parking ID, or C to cancel this entry: [X] Parking B01-F02-P08 is on Floor 02, but your entry is for Floor 01. | **PASS** |
| **TC-P11** Space of a different type refused (permit holder reserved Standard) | 224000002 > 1 > switch to Standard > 45 > 1 | `B01-F01-P45 is an Accessible space, but your entry reserved Standard parking.`;  | Enter your actual parking number (1-50) or full Parking ID, or C to cancel this entry: [X] B01-F01-P45 is an Accessible space, but your entry reserved Standard parking. | **PASS** |
| **TC-P12** Regular student cannot confirm an Accessible space | 224000003 > 45 > 8 | `B01-F01-P45 is an Accessible space. Your Student ID has no accessible parking permit.`;  | Enter your actual parking number (1-50) or full Parking ID, or C to cancel this entry: [X] B01-F01-P45 is an Accessible space. Your Student ID has no accessible parking permit. | **PASS** |
| **TC-P13** Invalid Parking ID format | 224000003 > hello > 8 | `Invalid Parking ID. Use the format B01-Fxx-Pxx`;  | Enter your actual parking number (1-50) or full Parking ID, or C to cancel this entry: [X] Invalid Parking ID. Use the format B01-Fxx-Pxx (floor 01-05, space 01-50). | **PASS** |
| **TC-P14** Explicit cancellation returns capacity | 224000003 > C > Y > 5 | `ENTRY CANCELLED`; `Not confirmed (reserved capacity returned)`; matches `F01 +39 +Available`; parking_assignments.txt: 1 line(s) match `^3\\|224000003\\|XYZ999\\|SUV\\|1\\|Standard\\|-\\|01/09/2026\\|08:10\\|-\\|[0-9/]{10} [0-9:]{5}\\|Released$`;  | ENTRY CANCELLED | **PASS** |
| **TC-P15** Cancellation must be confirmed (N keeps Pending) | 224000003 > C > N > 8 | `Your entry is still Pending. Please enter your parking number.`; `Parking Location Confirmed.`;  | Enter your actual parking number (1-50) or full Parking ID, or C to cancel this entry: Cancel your entry and leave the building? The reserved capacity will be returned. (Y/N): [i] Your entry is still Pending. Please enter your parking number. | **PASS** |
| **TC-P16** Second entry while the student has an active assignment is refused | 224000001 > 1 | `You already have an active parking assignment:`; `Access Gate: CLOSED`; NOT `GATE OPEN`;  | [X] You already have an active parking assignment: | **PASS** |

### 5. Find My Vehicle

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-FV01** Parked vehicle: plate, building, floor, parking, map highlight | 224000001 > 2 > Y | `VEHICLE FOUND`; `Plate Number : ABC1234`; `Location : B01-F01-P07`; `Parking : P07`; `07:**`;  | VEHICLE FOUND | **PASS** |
| **TC-FV02** Unconfirmed entry (program closed): location never invented | enter, close program; login > C > Y > 2 | `Actual parking number has not been confirmed yet.`; NOT `VEHICLE FOUND`; `No vehicle is currently parked under your Student ID.`;  | [!] Actual parking number has not been confirmed yet. | **PASS** |
| **TC-FV03** No active assignment | 224000004 > 2 | `No vehicle is currently parked under your Student ID.`;  | [i] No vehicle is currently parked under your Student ID. | **PASS** |
| **TC-FV04** Find My Vehicle follows the vehicle of the current visit (borrowed car) | 224000006 > 1 > TWO111 > Y > accept > 9 > 2 | `Plate Number : TWO111`; `Location : B01-F01-P09`;  | Plate Number : TWO111 | **PASS** |
| **TC-FV05** Map and search never reveal other students' vehicles | 224000004 > map F1 > search P07 | `07:SO`; `Availability : Occupied`; NOT `ABC1234`; NOT `224000001`;  | 01:SA 02:SA 03:SA 04:SA 05:SA 06:SA 07:SO 08:SA 09:SA 10:SA  | **PASS** |

### 6. Exit and release

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-E01** Release a Parked assignment | 224000001 > 3 > Y | `PARKING RELEASED`; `Status : Released`; `GATE OPEN`; parking_spaces.txt has `B01-F01-P07\|1\|7\|Standard\|Available`; matches `Thank you.`;  | PARKING RELEASED | **PASS** |
| **TC-E02** Released record stored with release time | 224000001 > 3 > Y | parking_assignments.txt: 1 line(s) match `^2\\|224000001\\|ABC1234\\|Sedan\\|1\\|Standard\\|B01-F01-P07\\|01/09/2026\\|08:00\\|01/09/2026 08:04\\|[0-9]{2}/[0-9]{2}/[0-9]{4} [0-9]{2}:[0-9]{2}\\|Released$`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-E03** Release cannot happen twice | 3 > Y, then 3 again | `You have no active parking assignment.`; `No parking space was changed.`;  | [i] You have no active parking assignment. | **PASS** |
| **TC-E04** Released space can be used by another student | 224000001 exits; 224000003 confirms 7 | `Location : B01-F01-P07`; `Parking Location Confirmed.`;  | Location : B01-F01-P07 | **PASS** |
| **TC-E05** Logout does not release parking (also after restart) | logout, restart, 224000001 > 2 | `Logged out.`; `VEHICLE FOUND`; parking_assignments.txt has `2\|224000001\|ABC1234\|Sedan\|1\|Standard\|B01-F01-P07\|`;  | Enter your choice: [OK] Logged out. Logout ends this session only; | **PASS** |
| **TC-E06** Departure not confirmed: nothing changes | 224000001 > 3 > N | `No changes made. Your assignment is still Parked.`; parking_spaces.txt has `B01-F01-P07\|1\|7\|Standard\|Occupied`;  | Confirm departure and release this parking space? (Y/N): [i] No changes made. Your assignment is still Parked. | **PASS** |

### 7. Parking records (Maintenance Mode) - approved layout 40 Standard + 10 Accessible per floor

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-M01** Wrong maintenance key | M > wrong | `Invalid maintenance key. Access denied.`; NOT `MAINTENANCE MODE\n`;  | Enter maintenance key: [X] Invalid maintenance key. Access denied. | **PASS** |
| **TC-M02** Re-add a deleted parking space | M > key > 2 > floor 1 > number 10 > Standard | `Parking space B01-F01-P10 (Standard) added.`; parking_spaces.txt has `B01-F01-P10\|1\|10\|Standard\|Available`; `Floor 01 now has 40 Standard and 10 Accessible spaces.`;  | Parking type: [OK] Parking space B01-F01-P10 (Standard) added. | **PASS** |
| **TC-M03** Add duplicate Parking ID refused | M > key > 2 > 1 > 7 | `Parking space B01-F01-P07 already exists. Duplicate IDs are not allowed.`;  | Floor number (1-5): Parking number (1-50): [X] Parking space B01-F01-P07 already exists. Duplicate IDs are not allowed. | **PASS** |
| **TC-M04** Floor outside 1-5 refused | M > key > 2 > floor 6, 0, then 1 > 7 | 2 line(s) match `Please enter a number between 1 and 5.`; `already exists`;  | Floor number (1-5): Parking number (1-50): [X] Parking space B01-F01-P07 already exists. Duplicate IDs are not allowed. | **PASS** |
| **TC-M05** Delete then re-add within the approved count per type | M > delete F02-P45 > add F02-P45 Standard (refused) > add as Accessible | `Parking space B01-F02-P45 deleted.`; `Floor 02 already has 40 Standard spaces (approved maximum). The space was NOT added.`; `Parking space B01-F02-P45 (Accessible) added.`; parking_spaces.txt: 10 line(s) match `^B01-F02-.*\\|Accessible\\|`; parking_spaces.txt: 250 line(s) match `^B01-`;  | Delete parking space B01-F02-P45? (Y/N): [OK] Parking space B01-F02-P45 deleted. | **PASS** |
| **TC-M06** Type change refused when it would exceed the approved layout | M > key > 3 > B01-F05-P40 > type | `Floor 05 already has 10 Accessible spaces (approved maximum).`; parking_spaces.txt has `B01-F05-P40\|5\|40\|Standard\|Available`;  | Enter your choice: [X] Floor 05 already has 10 Accessible spaces (approved maximum). | **PASS** |
| **TC-M07** Type change allowed within the approved layout (after a deletion) | M > delete F05-P50 > update F05-P40 type > Y; student statistics | `Parking space B01-F05-P40 is now Accessible.`; parking_spaces.txt has `B01-F05-P40\|5\|40\|Accessible\|Available`; parking_spaces.txt: 10 line(s) match `^B01-F05-.*\\|Accessible\\|`; matches `F05 +Standard +39 `;  | Enter your choice: Change B01-F05-P40 from Standard to Accessible? (Y/N): [OK] Parking space B01-F05-P40 is now Accessible. | **PASS** |
| **TC-M08** Change location within the floor | M > key > 3 > B01-F01-P11 > location > 1 / 10 > Y | `Parking space B01-F01-P11 moved to B01-F01-P10 (Standard).`; parking_spaces.txt has `B01-F01-P10\|1\|10\|Standard\|Available`; parking_spaces.txt has NOT `B01-F01-P11\|`;  | Enter your choice: New floor number (1-5): New parking number (1-50): Move B01-F01-P11 to B01-F01-P10? (Y/N): [OK] Parking space B01-F01-P11 moved to B01-F01-P10 (Standard). | **PASS** |
| **TC-M09** Location change refused when the target floor is at its approved count | M > key > 3 > B01-F02-P45 > location > 1 / 10 | `Floor 01 already has 10 Accessible spaces (approved maximum). No changes were made.`; parking_spaces.txt has `B01-F02-P45\|2\|45\|Accessible`;  | Enter your choice: New floor number (1-5): New parking number (1-50): [X] Floor 01 already has 10 Accessible spaces (approved maximum). No changes were made. | **PASS** |
| **TC-M10** Delete an available parking space | M > key > 4 > B01-F05-P50 > Y | `Parking space B01-F05-P50 deleted.`; parking_spaces.txt has NOT `B01-F05-P50`;  | Delete parking space B01-F05-P50? (Y/N): [OK] Parking space B01-F05-P50 deleted. | **PASS** |
| **TC-M11** Delete / move of an occupied space refused | M > delete B01-F01-P07; update location | 2 line(s) match `is occupied by a parked vehicle.`; parking_spaces.txt has `B01-F01-P07`;  | All checks satisfied (exit code 0) | **PASS** |
| **TC-M12** Delete refused when capacity < Parked + Pending | 2 students take Pending on F3 (program closed); M > delete P40 | `Floor 03 Standard capacity is fully reserved (30 parked + 10 pending of 40 spaces).`; parking_spaces.txt has `B01-F03-P40\|3\|40\|Standard`;  | [X] Floor 03 Standard capacity is fully reserved (30 parked + 10 pending of 40 spaces). | **PASS** |
| **TC-M13** Show occupied / available spaces | M > key > 1 > F1 occupied; 1 > F1 available | `Spaces shown: 1`; `Spaces shown: 49`; matches `B01-F01-P07 +01 +P07 +Standard +Occupied`;  | Spaces shown: 1 | **PASS** |
| **TC-M14** Assignment records (active + history) | M > key > 5 > all | `Records shown: 3 of 3`; matches `Released$`;  | Records shown: 3 of 3 | **PASS** |
| **TC-M15** Consistency check reports problems without deleting data | start; M > key > 6 | `parking availability value(s) did not match the assignments and were rebuilt.`; `Assignment #2: vehicle GHOST1 is not in the vehicle records.`; `Records were not changed automatically.`; parking_assignments.txt has `2\|224000004\|GHOST1\|`;  | [!] 2 parking availability value(s) did not match the assignments and were rebuilt. | **PASS** |
| **TC-M16** Spaces file beyond the approved layout: extra line skipped | 0 | `skipped: exceeds the approved Standard spaces for floor 01.`; `Parking spaces : 249`; file `parking_spaces.txt.bak` exists;  | [!] parking_spaces.txt line 43 skipped: exceeds the approved Standard spaces for floor 01. | **PASS** |

### 8. Files and robustness

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|
| **TC-FL01** Restart restores Pending, Parked and history | run 1: park, history, pending (closed); restart; run 2: find + resume + records | `Assignment records : 3 (2 active)`; `Location : B01-F01-P07`; `You have an unfinished parking entry`; `Records shown: 3 of 3`;  | Assignment records : 3 (2 active) | **PASS** |
| **TC-FL02** Missing data files (first run) | 0 | `vehicles.txt not found.`; `parking_assignments.txt not found.`; `Parking spaces : 250`; file `parking_spaces.txt` exists;  | [i] vehicles.txt not found. Starting with no vehicle records. | **PASS** |
| **TC-FL03** Empty data files | 0 | `Creating the initial building layout.`; `Vehicle records : 0`; `Parking spaces : 250`;  | [i] No parking space records found. Creating the initial building layout. | **PASS** |
| **TC-FL04** Students file missing: system does not start | (none) | `Cannot open`; `System cannot start. Gate Closed.`; exit code 1;  | [X] Cannot open tests/results/work/TC-FL04/students.txt. | **PASS** |
| **TC-FL05** Corrupted lines skipped and original backed up | 0 | `vehicles.txt line 5 skipped: expected 3 fields.`; `skipped: duplicate plate number.`; `skipped: invalid plate number.`; `skipped: unknown vehicle type.`; `skipped: floor out of range.`; `skipped: duplicate Parking ID.`; `invalid line(s) ignored. Original kept in`; file `vehicles.txt.bak` exists; file `parking_assignments.txt.bak` exists; vehicles.txt.bak has `THIS LINE IS BROKEN`;  | [!] vehicles.txt line 5 skipped: expected 3 fields. | **PASS** |
| **TC-FL06** Windows line endings (CR LF) in students file | 224000002 | `Accessible Permit : Yes (detected automatically)`;  | Accessible Permit : Yes (detected automatically) | **PASS** |
| **TC-FL07** Assignment array full: overflow line skipped, entry refused | start; 224000001 > 1 > ABC1234 > Y > accept | `skipped: assignment storage is full.`; `Assignment storage is full. Entry cannot be recorded.`; `Access Gate: CLOSED`; NOT `GATE OPEN`;  | [!] parking_assignments.txt line 2003 skipped: assignment storage is full. | **PASS** |
| **TC-FL08** Save failure: vehicle record not added | read-only data folder; add vehicle record | `Could not save vehicle data. The vehicle record was NOT added.`; NOT `Vehicle record ABC1234 (Sedan) added.`; vehicles.txt has NOT `ABC1234`;  | Select vehicle type (1-5): [X] Could not save vehicle data. The vehicle record was NOT added. | **PASS** |
| **TC-FL09** Save failure at entry: gate stays closed, nothing saved | read-only data folder; 224000004 enters with NEW900 | `Could not save the parking entry. Entry was NOT granted.`; `Access Gate: CLOSED`; NOT `GATE OPEN`; NOT `PARKING ACCESS GRANTED`; vehicles.txt has NOT `NEW900`; parking_assignments.txt: 3 line(s) match `^[0-9]`;  | Enter your choice: [X] Could not save the parking entry. Entry was NOT granted. | **PASS** |
| **TC-FL10** Save failure: confirmation not recorded, entry stays Pending | read-only data folder; 224000003 confirms 8, then program closed | `Location NOT confirmed; entry is still Pending.`; NOT `Parking Location Confirmed.`; parking_assignments.txt has `3\|224000003\|XYZ999\|SUV\|1\|Standard\|-\|`;  | Enter your actual parking number (1-50) or full Parking ID, or C to cancel this entry: [X] Could not save the assignment. Location NOT confirmed; entry is still Pending. | **PASS** |
| **TC-FL11** Save failure: release not recorded | read-only data folder; 224000001 exits | `Could not save the assignment. Parking was NOT released.`; NOT `PARKING RELEASED`;  | Confirm departure and release this parking space? (Y/N): [X] Could not save the assignment. Parking was NOT released. | **PASS** |
| **TC-FL12** Save failure: vehicle record not deleted | read-only data folder; delete TWO222 | `Could not save vehicle data. The vehicle record was NOT deleted.`; vehicles.txt has `TWO222`;  | Enter the plate number of the vehicle record to delete (0 to cancel): Delete vehicle record TWO222? (Y/N): [X] Could not save vehicle data. The vehicle record was NOT deleted. | **PASS** |
| **TC-NT01** Student changes own permit | - | - | Not tested automatically: There is no menu path or input that edits students.txt (by design). TC-A01 checks the file is unchanged after a session. | **NOT TESTED** |
| **TC-NT02** Statistics with 0 parking spaces (UI) | - | - | Not tested automatically: Reaching 0 spaces needs 250 manual deletions; division by zero is covered by unit test 'Percentage with total 0 returns 0'. | **NOT TESTED** |
| **TC-NT03** Windows build and console | - | - | Not tested automatically: Tests ran on Linux (g++). The code also compiled for Windows with MinGW-w64 g++ 13 (C++11/C++17, no warnings), but the .exe was not run on Windows. Steps: docs/Windows_Trial_Guide_AR.md; must be run by the team. | **NOT TESTED** |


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
=== Approved layout limits (maintenance) ===
PASS  full floor: no room for a 41st Standard space
PASS  full floor: no room for an 11th Accessible space
PASS  after deleting F2-P45: one Accessible space may be re-added
PASS  after deleting F2-P45: Standard still at its limit
PASS  re-added space restores 250 spaces
=== Vehicle types ===
PASS  listed vehicle types accepted
PASS  unlisted vehicle types rejected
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

Unit tests: 56 passed, 0 failed.
```
