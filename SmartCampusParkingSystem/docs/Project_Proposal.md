# Project Proposal — Smart Campus Parking System (Project 15)

*CS-210 Programming Methodologies · King Faisal University · 2026–2027, First Semester · Instructor: Dr. Abed Iqbal*

> Draft prepared with AI assistance for the team to review, edit and complete. Fields in **[brackets]** must be
> filled in by the team. Do not submit it without reviewing every statement.

## 1. Project Title
**Smart Campus Parking System** — a C++ console simulation that manages the parking building of a university campus.

## 2. Group Members and Student IDs
| # | Name | Student ID |
|---|---|---|
| 1 | [Member 1 name] | [ID] |
| 2 | [Member 2 name] | [ID] |
| 3 | [Member 3 name] | [ID] |

## 3. Problem Description
Students who drive to campus may lose time looking for a parking space. Several problems can occur in such a
building:
- drivers do not know which floors still have free spaces;
- vehicles may enter a building that is already full;
- spaces reserved for students with disabilities may be used without authorization;
- after lectures, students may not remember where they parked;
- the building may not keep organized records that link a student, a vehicle and a parking location.

These problems are the academic motivation of the project. They are **not** the result of a field study at King
Faisal University. The project is a software simulation of one closed parking building with 5 floors and
250 spaces. The layout is an initial configuration, not a real facility.

## 4. Project Objectives
1. Help students find a suitable parking floor quickly by recommending the nearest floor with free capacity.
2. Control entry: only pre-registered Student IDs may enter, whatever vehicle they drive (no vehicle ownership
   or pre-registration).
3. Protect accessible parking: eligibility is detected automatically from the student record.
4. Prevent over-allocation: never admit more vehicles than the capacity of each floor and parking type.
5. Let students choose their actual space freely, then require them to record it right after parking, using a
   two-stage assignment (Pending → Parked).
6. Help students find their vehicle later (Find My Vehicle).
7. Keep all records in files so that the state survives program restarts.
8. Apply the CS-210 concepts: structures, arrays, functions, selection, loops, strings, file handling and input
   validation.

## 5. Target Users
In normal operation the **only target user is the university student** who parks in the building. The program
provides no accounts for security staff or administrators.

The official requirements also ask for adding, updating and deleting parking records. These operations are placed
in a separate, key-protected **Maintenance Mode**. It is a technical tool for configuring the simulated building
and demonstrating those requirements, not a second user role.

## 6. Main Features / Functions
| Feature | Official requirement covered |
|---|---|
| Student access by Student ID with automatic accessible-permit detection | — (project vision) |
| Vehicle of each visit (plate and type typed at entry, saved without duplicates); Vehicle Records: add, update, delete, search, and the student's own visits | Add / Update / Delete vehicle; Search vehicle |
| Floor availability per floor and type, nearest-floor recommendation | Show available spaces; Assign a vehicle |
| Two-stage assignment: capacity reservation (Pending) → mandatory actual space confirmation (Parked), resumed at the next login if the program was closed | Assign a vehicle to a parking space |
| Exit Parking Building: release a space; explicit cancellation of an unconfirmed entry (Released) | Release a parking space |
| Find My Vehicle | Search for a vehicle; Display parking information |
| Text parking map and statistics | Show available / occupied spaces; Display parking information |
| Search parking space by ID or by floor and number | Search for a parking space |
| Maintenance Mode: add, update (type or location), delete parking spaces within the approved layout; consistency check | Add / Update / Delete parking |
| File storage of students, vehicles, spaces and assignments | Store parking, vehicle and assignment details |

## 7. Expected Inputs and Outputs
| Inputs (keyboard) | Outputs (console / files) |
|---|---|
| Student ID | Access granted or denied; gate status |
| Plate number and vehicle type of the vehicle being driven (at every entry) | Vehicle record reused or saved / validation messages |
| Menu choices; floor number; parking type (permit holders) | Floor availability table with the recommended floor |
| Actual parking number or Parking ID | Entry card (Pending), confirmation card (Parked) |
| Departure confirmation (Y/N) | Release card (Released), capacity returned |
| Search keys (Parking ID, floor + number, plate) | Parking information, vehicle location, map, statistics |
| Data files at start-up | Updated `vehicles.txt`, `parking_spaces.txt`, `parking_assignments.txt` |

## 8. Brief Description of the Proposed Solution
The program is written in standard C++ and runs in the console. It is divided into functional modules:
- Student Access;
- Vehicle Management;
- Parking Management;
- Smart Recommendation;
- Parking Assignment;
- Vehicle Finder;
- Map & Statistics;
- File Management;
- Input Validation.

**Data.** Four structures (`Student`, `Vehicle`, `ParkingSpace`, `ParkingAssignment`) are stored in fixed-size
arrays. They are loaded from text files at start-up and saved after every successful change.

**Capacity.** For each floor and parking type, capacity is calculated from the records as
`Available = Total − Parked − Pending`. Searching floors 1 → 5 gives the nearest suitable floor.

**Entry.** A student first reserves capacity on a floor; the gate opens only after this reservation is saved. The
student then records the actual space after parking. This keeps the student free to choose a space while making
over-allocation impossible.

Every operation validates its inputs. A failed save never shows a success message and never opens the gate.
