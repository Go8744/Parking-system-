#!/usr/bin/env python3
"""
Generates the TEST data folders used by tests/run_tests.sh.

The test data is kept separate from the normal program data in ../../data,
so running the tests never changes the operating files.
All Student IDs and plate numbers are artificial.

Run from anywhere:  python3 tests/fixtures/make_fixtures.py
"""
import os
import shutil

HERE = os.path.dirname(os.path.abspath(__file__))

BASE_STUDENTS = [("224000001", "No"), ("224000002", "Yes"), ("224000003", "No"),
                 ("224000004", "No"), ("224000005", "Yes"), ("224000006", "No")]

STUDENT_HEADER = "# TEST DATA - artificial Student IDs\n# Format: StudentID|AccessiblePermit (Yes/No)\n"
VEHICLE_HEADER = "# TEST DATA\n# Format: PlateNumber|VehicleType|LastStudentID\n"
SPACE_HEADER = "# TEST DATA\n# Format: ParkingID|FloorNumber|ParkingNumber|ParkingType|Availability\n"
ASSIGN_HEADER = ("# TEST DATA\n# Format: AssignmentID|StudentID|PlateNumber|VehicleType|FloorNumber|ParkingType|ParkingID|"
                 "EntryDate|EntryTime|ConfirmationDateTime|ReleaseDateTime|Status\n")


def pid(floor, number):
    return "B01-F%02d-P%02d" % (floor, number)


def default_spaces():
    """250 spaces: per floor P01-P40 Standard, P41-P50 Accessible."""
    spaces = []
    for f in range(1, 6):
        for n in range(1, 51):
            spaces.append([pid(f, n), f, n, "Standard" if n <= 40 else "Accessible", "Available"])
    return spaces


class Fixture:
    def __init__(self, name):
        self.name = name
        self.students = list(BASE_STUDENTS)
        self.vehicles = []
        self.spaces = default_spaces()
        self.assignments = []
        self.filler = 0

    def add_filler(self, floor, ptype, status, number=None):
        """Adds one filler student + vehicle + active assignment."""
        self.filler += 1
        sid = "225%06d" % self.filler
        plate = "FIL%04d" % self.filler
        self.students.append((sid, "Yes" if ptype == "Accessible" else "No"))
        self.vehicles.append((plate, "Sedan", sid))
        parking = pid(floor, number) if status == "Parked" else "-"
        conf = "01/09/2026 08:05" if status == "Parked" else "-"
        self.assignments.append([len(self.assignments) + 1, sid, plate, "Sedan", floor, ptype, parking,
                                 "01/09/2026", "08:00", conf, "-", status])
        if status == "Parked":
            for s in self.spaces:
                if s[0] == parking:
                    s[4] = "Occupied"

    def fill(self, floor, std_parked=0, std_pending=0, acc_parked=0, acc_pending=0):
        for i in range(std_parked):
            self.add_filler(floor, "Standard", "Parked", 1 + i)
        for i in range(std_pending):
            self.add_filler(floor, "Standard", "Pending")
        for i in range(acc_parked):
            self.add_filler(floor, "Accessible", "Parked", 41 + i)
        for i in range(acc_pending):
            self.add_filler(floor, "Accessible", "Pending")

    def write(self, skip=()):
        folder = os.path.join(HERE, self.name)
        if os.path.exists(folder):
            shutil.rmtree(folder)
        os.makedirs(folder)

        def out(fname, header, rows):
            if fname in skip:
                return
            with open(os.path.join(folder, fname), "w", newline="\n") as f:
                f.write(header)
                for r in rows:
                    f.write("|".join(str(x) for x in r) + "\n")

        out("students.txt", STUDENT_HEADER, self.students)
        out("vehicles.txt", VEHICLE_HEADER, self.vehicles)
        out("parking_spaces.txt", SPACE_HEADER, self.spaces)
        out("parking_assignments.txt", ASSIGN_HEADER, self.assignments)
        return folder


def main():
    # 1) base: same as the initial operating data (no vehicles, no assignments)
    Fixture("base").write()

    # 2) brief_example: the dynamic floor availability example (brief section 19)
    #    Standard available: F1=0 F2=0 F3=2 F4=4 F5=6
    #    Accessible available: F1=0 F2=1 F3=0 F4=1 F5=2
    #    F3 Standard = 30 parked + 8 pending (brief section 22 example)
    #    F4 Accessible = 7 parked + 2 pending (brief section 22 example)
    fx = Fixture("brief_example")
    fx.fill(1, std_parked=40, acc_parked=10)
    fx.fill(2, std_parked=40, acc_parked=9)
    fx.fill(3, std_parked=30, std_pending=8, acc_parked=10)
    fx.fill(4, std_parked=36, acc_parked=7, acc_pending=2)
    fx.fill(5, std_parked=34, acc_parked=8)
    fx.write()

    # 3) floor1_standard_full: Floor 1 Standard fully parked
    fx = Fixture("floor1_standard_full")
    fx.fill(1, std_parked=40)
    fx.write()

    # 4) standard_full: every Standard space parked, Accessible all free
    fx = Fixture("standard_full")
    for f in range(1, 6):
        fx.fill(f, std_parked=40)
    fx.write()

    # 5) building_full: all 250 spaces parked
    fx = Fixture("building_full")
    for f in range(1, 6):
        fx.fill(f, std_parked=40, acc_parked=10)
    fx.write()

    # 6) scenario_active: small realistic state for vehicle / privacy / confirmation tests
    #    Vehicle records have no owner: lastStudentID is information only.
    fx = Fixture("scenario_active")
    fx.vehicles = [("ABC1234", "Sedan", "224000001"),
                   ("XYZ999", "SUV", "224000003"),
                   ("ACC111", "Van", "224000002"),
                   ("TWO111", "Sedan", "224000004"),
                   ("TWO222", "Pickup", "224000004"),
                   ("OLD777", "Sedan", "224000006")]
    fx.assignments = [
        [1, "224000006", "OLD777", "Sedan", 2, "Standard", "B01-F02-P03", "30/08/2026", "07:50",
         "30/08/2026 07:55", "30/08/2026 13:10", "Released"],
        [2, "224000001", "ABC1234", "Sedan", 1, "Standard", "B01-F01-P07", "01/09/2026", "08:00",
         "01/09/2026 08:04", "-", "Parked"],
        # Pending left by a student who closed the program before confirming
        [3, "224000003", "XYZ999", "SUV", 1, "Standard", "-", "01/09/2026", "08:10", "-", "-", "Pending"],
    ]
    for s in fx.spaces:
        if s[0] == "B01-F01-P07":
            s[4] = "Occupied"
    fx.write()

    # 7) corrupt: damaged lines, an availability mismatch and a broken active link
    fx = Fixture("corrupt")
    fx.vehicles = [("ABC1234", "Sedan", "224000001"), ("GOOD55", "SUV", "224000005")]
    fx.assignments = [
        [1, "224000001", "ABC1234", "Sedan", 1, "Standard", "B01-F01-P07", "01/09/2026", "08:00",
         "01/09/2026 08:04", "-", "Parked"],
        [2, "224000004", "GHOST1", "Sedan", 1, "Standard", "-", "01/09/2026", "08:20", "-", "-", "Pending"],
    ]
    for s in fx.spaces:
        if s[0] == "B01-F02-P10":
            s[4] = "Occupied"            # mismatch: no assignment parks here
    folder = fx.write()
    with open(os.path.join(folder, "vehicles.txt"), "a") as f:
        f.write("THIS LINE IS BROKEN\n")
        f.write("ABC1234|Sedan|224000001\n")      # duplicate plate
        f.write("BAD|Sedan|224000003\n")          # invalid plate (no digit)
        f.write("GOOD99|Truck|224000003\n")       # unknown vehicle type
    with open(os.path.join(folder, "parking_assignments.txt"), "a") as f:
        f.write("3|224000002|ACC111|Van|9|Accessible|-|01/09/2026|08:30|-|-|Pending\n")   # floor 9
        f.write("x|y|z\n")
    with open(os.path.join(folder, "parking_spaces.txt"), "a") as f:
        f.write("B01-F01-P01|1|1|Standard|Available\n")   # duplicate ID

    # 8) first_run: only students.txt exists
    Fixture("first_run").write(skip=("vehicles.txt", "parking_spaces.txt", "parking_assignments.txt"))

    # 9) no_students: students.txt missing
    Fixture("no_students").write(skip=("students.txt",))

    # 10) empty_files: all files exist but are empty (0 bytes) except a valid students file
    folder = Fixture("empty_files").write()
    for name in ("vehicles.txt", "parking_spaces.txt", "parking_assignments.txt"):
        open(os.path.join(folder, name), "w").close()

    # 11) assignments_full: 2000 Released history records + 1 extra line beyond capacity
    fx = Fixture("assignments_full")
    fx.vehicles = [("ABC1234", "Sedan", "224000001")]
    for i in range(1, 2002):
        fx.assignments.append([i, "224000006", "HIS%04d" % i, "Sedan", 1, "Standard", "B01-F01-P01",
                               "01/01/2026", "08:00", "01/01/2026 08:05", "01/01/2026 12:00", "Released"])
    fx.write()

    # 12) deleted_space: B01-F01-P10 removed (used for the non-existent space test)
    fx = Fixture("deleted_space")
    fx.spaces = [s for s in fx.spaces if s[0] != "B01-F01-P10"]
    fx.write()

    # 13) stats_example: brief section 28 example -> 150 Parked + 20 Pending of 250
    #     expected: Occupancy 60.00 %, Capacity Utilization 68.00 %, Available 80
    fx = Fixture("stats_example")
    for f in (1, 2, 3):
        fx.fill(f, std_parked=40)
    fx.fill(4, std_parked=30)
    fx.fill(5, std_pending=20)
    fx.write()

    # 14) crlf: students file saved with Windows line endings (CR LF)
    folder = Fixture("crlf").write()
    path = os.path.join(folder, "students.txt")
    with open(path) as f:
        text = f.read()
    with open(path, "w", newline="") as f:
        f.write(text.replace("\n", "\r\n"))

    # 15) vehicles_full: 2000 vehicle records (array limit) + 1 extra line beyond capacity
    fx = Fixture("vehicles_full")
    fx.vehicles = [("VEH%04d" % i, "Sedan", "224000006") for i in range(1, 2002)]
    fx.write()

    # 16) over_quota: B01-F01-P41 wrongly marked Standard -> Floor 1 would have 41 Standard
    fx = Fixture("over_quota")
    for s in fx.spaces:
        if s[0] == "B01-F01-P41":
            s[3] = "Standard"
    fx.write()

    print("Fixtures generated in", HERE)


if __name__ == "__main__":
    main()
