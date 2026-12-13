# Report Draft Sections — for `CS-210 Project Report Template`

> **How to use this file.**
> - These drafts follow the official report headings. The current group report (`Template-1.docx`) was **not
>   available** in this session, so merge these drafts into it yourselves and keep your own wording where you
>   prefer it.
> - Sections 7–9 must describe **your real experience**. They contain guidance only, not invented content.
> - Disclose the use of AI tools as required by the course policy.

---

## 1. Introduction
University students who drive to campus often need to find a parking space quickly before their lectures. In a
multi-floor parking building, drivers usually cannot tell which floors still have free spaces. Vehicles may enter a
building that is already full, accessible spaces may be used without authorization, and students may forget where
they parked. Several studies of smart parking at universities discuss how guidance and parking information affect
campus mobility [1].

This project, **Smart Campus Parking System** (Project 15, CS-210), is a C++ console simulation of one closed
parking building at King Faisal University: building B01 with 5 floors and 250 spaces (initially 200 Standard and
50 Accessible). The layout is an assumed initial configuration for the simulation, not a description of a real
facility. The system identifies students by Student ID (entry depends on the Student ID, not on the vehicle),
records the plate and type of the vehicle being driven at each entry, detects the accessible-parking permit,
recommends the nearest suitable floor, reserves capacity before opening the simulated gate, requires the student
to record the actual space right after parking, helps students find their vehicles, and releases spaces on exit. The university provides support services
for students with disabilities [2]. The project reflects this value by protecting accessible spaces, but it does
not claim to model any real university facility or policy.

## 2. Objectives
1. Reduce the time students spend searching for parking by recommending the nearest floor with suitable capacity.
2. Allow entry only for pre-registered Student IDs and keep the gate closed otherwise, whatever vehicle the
   student drives (no vehicle ownership or pre-registration is required).
3. Detect accessible-parking eligibility automatically and prevent unauthorized use of accessible spaces.
4. Never allow more vehicles than the capacity of each floor and parking type, including vehicles that have
   entered but not yet confirmed their space.
5. Keep the student free to choose the actual space, then require it to be recorded immediately after parking
   (two-stage assignment with mandatory confirmation).
6. Provide a Find My Vehicle service based on the confirmed space.
7. Store and restore all data using text files.
8. Apply the CS-210 concepts: structures, arrays, functions, selection, loops, strings, file handling and input
   validation.

## 3. Requirements
**Functional requirements:**
- FR-01 to FR-16 in `Project_Design.md` §2. Summarize them as a table here.
- Include the official Project 15 items: store parking, vehicle and assignment details; add, update and delete
  parking and vehicles; assign; release; show available and occupied spaces; search; display information.
- Include the vision items: Student ID verification (entry by Student ID only), accessible permit, floor
  recommendation, the two-stage Pending / Parked / Released states with mandatory confirmation, restoring an
  unfinished Pending entry after the program is closed, vehicle storage (plate and type per visit; one active
  assignment per student and per vehicle), Find My Vehicle, file persistence, and the new building
  data (5 floors × 50 spaces, 40 Standard + 10 Accessible per floor).

**Non-functional requirements:**
- robust input handling;
- no array overflow;
- privacy of other students' data;
- no false success messages;
- readable code with Arabic comments.

**Assumptions and limitations:**
- Student ID verification against a local file is a teaching simulation, **not secure authentication**.
- The gate is simulated in text.
- The vehicle location is the number the student entered; there is no physical tracking.

## 4. Program Design
- **Data:** the four structures with their fields and the relationship
  Student → Parking Assignment ← Vehicle, and Parking Assignment → Parking Space (`Data_Description.md`, ER diagram
  `diagrams/DD1_data_relationships.png`). Structures [4] and arrays [3] are used to hold the records.
- **Modules:** the module diagram (`diagrams/D1_module_structure.png`); program functions are organized by
  module [5].
- **Algorithms:**
  - capacity formula `Available = Total − Parked − Pending`;
  - recommendation from Floor 1 to Floor 5;
  - two-stage assignment (state diagram `diagrams/F10.png`).
- **Pseudocode:** P1–P11 from `Pseudocode.md`.
- **Flowcharts:** F1–F11 from `Flowcharts.md` / `diagrams/`.

## 5. Implementation
> Write this section from the code **you** finally submit. If you rewrite modules yourselves, describe your version.

Suggested content:
1. **Tools:** C++ (C++11/17), the g++ compiler, the IDE you used, and the files in `src/` and `include/`.
2. **Key functions:**
   - `getCapacityInfo`
   - `recommendForStudent`
   - `readEntryVehicle`
   - `createPendingAssignment`
   - `confirmParkingLocation` / `validateParkingConfirmation`
   - `resumePendingEntry`
   - `exitParkingBuilding`
   - `loadAllData` / `save…`

   For each one, give a short code excerpt and explain it.
3. **File handling:** the `|`-separated text files, the temporary-file save, the `.bak` backup of corrupt files,
   and the availability rebuilt from assignments [6].
4. **Input validation:** line-based reading and range checks.
5. **Screenshots:** access screen, floor table with the recommendation, entry card, confirmation, Find My Vehicle
   with the map, statistics, exit card, and Maintenance Mode.

## 6. Testing
Use the university table:

| Test Case | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|

- Copy the cases you **ran yourselves** from `tests/results/Test_Results.md`, or rerun `bash tests/run_tests.sh`
  and take the generated table.
- Report the real totals. The reference run gave 100/100 console cases and 56/56 unit tests, on Linux, with 3 cases
  documented as not tested.
- List the cases that were not tested and the reason.
- Add your own Windows run and screenshots.

## 7. Challenges and Solutions — *write from your real experience*
Only write challenges you actually met. Possible topics to check against your experience:
- Keeping capacity correct while the actual space is still unknown (Pending).
- Linking a student to a different vehicle on each visit without vehicle ownership, while keeping history correct.
- Protecting accessible spaces when the student types a space number manually.
- Supporting add, update and delete of parking records while the student is the only user (Maintenance Mode).
- Not losing data when a file is corrupt or a save fails.

## 8. Conclusion — *write at the end*
Summarize what was achieved (verified by tests), the limitations (§3), and possible future work:
- reports of past visits per student;
- a graphical interface;
- integration with real gate or sensor hardware.

## 9. Individual Contributions — *real contributions only*
For each member, fill in the following. Do not copy the suggested split in `00_Phase1_Analysis_Report_AR.md` §9
unless it actually happened.

| Member | Design | Code (files/functions) | Tests | Report sections |
|---|---|---|---|---|

Add a statement on AI assistance: which tool was used, for what, and how the team verified and understood the
results.

## 10. References
APA 7th style. **Verification status:** none of these could be opened from the AI session (network restricted).
Each one must be checked by the team before submission: open the link, confirm the title, authors, year and
pages, and make sure each in-text use matches what the source actually says.

[1] Channamallu, S. S., Kermanshachi, S., Rosenberger, J. M., Pamidimukkala, A., & Hladik, G. (2025). Smart
parking intervention: Impact on university mobility. *Transportation Research Procedia, 91*, 401–408.
https://doi.org/10.1016/j.trpro.2025.10.052
— *Used in:* Introduction (background on smart parking at universities). *Check:* exact title, page range,
volume, and what the study actually found before citing a specific finding.

[2] King Faisal University. (n.d.). *Disability Unit* [Web page]. Retrieved [date], from
https://www.kfu.edu.sa/ar/Deans/AhsaaStudent/Pages/Disability-Unit.aspx
— *Used in:* Introduction (university support for students with disabilities). It does not support any claim
about the building layout.

[3] Microsoft. (n.d.). *Arrays (C++)*. Microsoft Learn. Retrieved [date], from
https://learn.microsoft.com/en-us/cpp/cpp/arrays-cpp
— *Used in:* Program Design / Implementation (record arrays).

[4] Microsoft. (n.d.). *struct (C++)*. Microsoft Learn. Retrieved [date], from
https://learn.microsoft.com/en-us/cpp/cpp/struct-cpp
— *Used in:* Program Design (data structures).

[5] Microsoft. (n.d.). *Functions (C++)*. Microsoft Learn. Retrieved [date], from
https://learn.microsoft.com/en-us/cpp/cpp/functions-cpp
— *Used in:* Program Design (modular functions, parameters).

[6] cppreference.com. (n.d.). *std::basic_fstream*. Retrieved [date], from
https://en.cppreference.com/w/cpp/io/basic_fstream
— *Used in:* Implementation (file handling). **Note:** the brief's link `https://en.cppreference.com/cpp/io/basic_fstream`
appears to be missing `/w/`. The corrected form above is the usual cppreference path, but it was not verified here.
