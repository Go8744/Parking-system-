#!/usr/bin/env bash
# =====================================================================
# Smart Campus Parking System - black-box test runner
# ---------------------------------------------------------------------
# Each test case:
#   1) copies one fixture folder (tests/fixtures/<name>) to tests/results/work/<ID>
#      -> the normal operating data in ./data is NEVER touched;
#   2) pipes scripted keyboard input into the real program;
#   3) checks the console output and the saved data files;
#   4) writes the ACTUAL result to tests/results/Test_Results.md.
#
# Run from the project folder (Linux, macOS, or Git Bash on Windows):
#   bash tests/run_tests.sh
#
# Check syntax used in the test table below:
#   +text            output contains text
#   -text            output does NOT contain text
#   R:regex          output matches the extended regex
#   O:count:regex    number of output lines matching regex == count
#   F:file:text      data file contains text after the run
#   !F:file:text     data file does NOT contain text after the run
#   C:file:count:re  number of lines in data file matching regex == count
#   E:file           file exists in the data folder after the run
#   X:code           exit code of the (last) program run
# Input: "\n" = Enter key. "@@RESTART@@" = close the program and start it
# again on the same data folder (tests persistence).
# =====================================================================

set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT" || exit 1

BIN="$ROOT/build/SmartParking"
FIX="$ROOT/tests/fixtures"
RES="$ROOT/tests/results"
WORK="$RES/work"
OUT="$RES/outputs"
MD="$RES/Test_Results.md"

mkdir -p "$ROOT/build"
echo "Building program..."
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o "$BIN" || { echo "BUILD FAILED"; exit 1; }
echo "Building unit tests..."
g++ -std=c++17 -Wall -Wextra -Iinclude tests/unit_tests.cpp src/Utilities.cpp src/StudentAccess.cpp \
    src/VehicleManagement.cpp src/ParkingManagement.cpp src/ParkingAssignment.cpp src/Reports.cpp \
    src/FileManagement.cpp -o "$ROOT/build/unit_tests" || { echo "UNIT TEST BUILD FAILED"; exit 1; }

rm -rf "$WORK" "$OUT"
mkdir -p "$WORK" "$OUT"

PASS=0
FAIL=0
SKIPPED=0
CURRENT_GROUP=""
BODY=""
MODE="normal"          # "readonly": data folder is read-only and the program runs as a normal user

# Markdown-safe text: escape | and drop control characters
md() { printf '%s' "$1" | tr -d '\r' | sed -e 's/|/\\|/g' -e 's/[[:space:]]\+/ /g'; }

group() {
    CURRENT_GROUP="$1"
    BODY+=$'\n'"### $1"$'\n\n'"| Test Case | Input | Expected Output | Actual Output | Result |"$'\n'"|---|---|---|---|---|"$'\n'
}

run_program() {   # $1 = data dir, $2 = input text, appends to $3
    local dir="$1" input="$2" outfile="$3"
    if [ "$MODE" = "readonly" ]; then
        chmod -R a+rX "$dir"
        chmod 555 "$dir"
        printf '%b' "$input" | setpriv --reuid=65534 --regid=65534 --clear-groups "$BIN" "$dir" >>"$outfile" 2>&1
    else
        printf '%b' "$input" | "$BIN" "$dir" >>"$outfile" 2>&1
    fi
}

tc() {
    local id="$1" desc="$2" fixture="$3" inputDesc="$4" stdin="$5"
    shift 5
    local dir="tests/results/work/$id"
    local outfile="$OUT/$id.txt"
    rm -rf "$dir"
    cp -r "$FIX/$fixture" "$dir"
    : >"$outfile"

    local code=0 rest="$stdin" part
    while :; do
        part="${rest%%@@RESTART@@*}"
        run_program "$dir" "$part" "$outfile"
        code=$?
        [[ "$rest" == *@@RESTART@@* ]] || break
        rest="${rest#*@@RESTART@@}"
        echo "----- PROGRAM RESTARTED -----" >>"$outfile"
    done
    [ "$MODE" = "readonly" ] && chmod 755 "$dir"

    local ok=1 expected="" actual="" failedChecks="" check kind rest2 file text count re n line
    for check in "$@"; do
        case "$check" in
            +*)  text="${check:1}"; expected+="\`$text\`; "
                 line=$(grep -F -m1 -- "$text" "$outfile")
                 if [ -n "$line" ]; then [ -z "$actual" ] && actual="$line"; else ok=0; failedChecks+="missing: $text; "; fi ;;
            -*)  text="${check:1}"; expected+="NOT \`$text\`; "
                 if grep -qF -- "$text" "$outfile"; then ok=0; failedChecks+="unexpected: $text; "; fi ;;
            R:*) re="${check:2}"; expected+="matches \`$re\`; "
                 line=$(grep -E -m1 -- "$re" "$outfile")
                 if [ -n "$line" ]; then [ -z "$actual" ] && actual="$line"; else ok=0; failedChecks+="no match: $re; "; fi ;;
            O:*) rest2="${check:2}"; count="${rest2%%:*}"; re="${rest2#*:}"; expected+="$count line(s) match \`$re\`; "
                 n=$(grep -cE -- "$re" "$outfile")
                 if [ "$n" != "$count" ]; then ok=0; failedChecks+="expected $count lines matching $re, got $n; "; fi ;;
            F:*) rest2="${check:2}"; file="${rest2%%:*}"; text="${rest2#*:}"; expected+="$file has \`$text\`; "
                 if ! grep -qF -- "$text" "$dir/$file" 2>/dev/null; then ok=0; failedChecks+="$file lacks: $text; "; fi ;;
            !F:*) rest2="${check:3}"; file="${rest2%%:*}"; text="${rest2#*:}"; expected+="$file has NOT \`$text\`; "
                 if grep -qF -- "$text" "$dir/$file" 2>/dev/null; then ok=0; failedChecks+="$file still has: $text; "; fi ;;
            C:*) rest2="${check:2}"; file="${rest2%%:*}"; rest2="${rest2#*:}"; count="${rest2%%:*}"; re="${rest2#*:}"
                 expected+="$file: $count line(s) match \`$re\`; "
                 n=$(grep -cE -- "$re" "$dir/$file" 2>/dev/null)
                 if [ "$n" != "$count" ]; then ok=0; failedChecks+="$file: expected $count lines matching $re, got $n; "; fi ;;
            E:*) file="${check:2}"; expected+="file \`$file\` exists; "
                 if [ ! -e "$dir/$file" ]; then ok=0; failedChecks+="$file not created; "; fi ;;
            X:*) expected+="exit code ${check:2}; "
                 if [ "$code" != "${check:2}" ]; then ok=0; failedChecks+="exit code $code; "; fi ;;
        esac
    done

    local result
    if [ $ok -eq 1 ]; then
        result="PASS"; PASS=$((PASS + 1))
        [ -z "$actual" ] && actual="All checks satisfied (exit code $code)"
    else
        result="FAIL"; FAIL=$((FAIL + 1))
        actual="${failedChecks}"
    fi
    printf '%-7s %-4s %s\n' "$id" "$result" "$desc"
    BODY+="| **$id** $(md "$desc") | $(md "$inputDesc") | $(md "$expected") | $(md "$(echo "$actual" | sed 's/^ *//')") | **$result** |"$'\n'
}

not_tested() {   # documents a case that is not executed automatically, with the reason
    local id="$1" desc="$2" reason="$3"
    SKIPPED=$((SKIPPED + 1))
    printf '%-7s %-4s %s\n' "$id" "N/T" "$desc"
    BODY+="| **$id** $(md "$desc") | - | - | Not tested automatically: $(md "$reason") | **NOT TESTED** |"$'\n'
}

K="CS210-B01"   # maintenance key

# =====================================================================
group "1. Student access"
tc TC-A01 "Registered regular student" base "224000001, logout, shut down" '224000001\n0\n0\n' \
   "+Access Granted." "+Accessible Permit    : No (Standard parking only)" "+Logged out." \
   "F:students.txt:224000001|No"
tc TC-A02 "Registered student with accessible permit (detected automatically)" base "224000002" '224000002\n0\n0\n' \
   "+Accessible Permit    : Yes (detected automatically)"
tc TC-A03 "Unregistered Student ID" base "224999999" '224999999\n' \
   "+Student Not Registered." "+Access Denied." "+Gate Closed." "+System shut down" "-Access Granted" "X:0"
tc TC-A04 "Empty Student ID" base "(Enter), then 224000001" '\n224000001\n0\n0\n' \
   "+Student ID cannot be empty." "+Access Granted."
tc TC-A05 "Letters / wrong length" base "abc, 22400, then 224000001" 'abc\n22400\n224000001\n0\n0\n' \
   "O:2:Invalid Student ID. It must contain exactly 9 digits." "+Access Granted."
tc TC-A06 "Three invalid attempts" base "abc, 12, x!y" 'abc\n12\nx!y\n' \
   "+Too many invalid attempts." "+Gate Closed." "-Access Granted"
tc TC-A07 "Invalid menu input does not crash" base "224000001, 15, hello, 0" '224000001\n15\nhello\n0\n0\n' \
   "+Please enter a number between 0 and 9." "+Please enter a whole number." "+Logged out."
tc TC-A08 "Student menu has no building maintenance functions" base "224000001, logout" '224000001\n0\n0\n' \
   "-Add Parking Space" "-Delete Parking Space" "-Update Parking Space"
tc TC-A09 "Input ends unexpectedly (EOF)" base "224000001 then end of input" '224000001\n' \
   "+Input stream closed. All saved data is kept." "X:0"

# =====================================================================
group "2. Vehicles"
tc TC-V01 "Register a new vehicle (saved, linked to session ID)" base "224000001 > 5 > 2 > 'abc 1234' > Sedan" \
   '224000001\n5\n2\nabc 1234\n1\n0\n0\n0\n' \
   "+Vehicle ABC1234 (Sedan) registered successfully." "F:vehicles.txt:ABC1234|Sedan|224000001"
tc TC-V02 "Retrieve saved vehicle after restart" scenario_active "224000001 > 5 > 1" '224000001\n5\n1\n0\n0\n0\n' \
   "+ABC1234" "+Parked at B01-F01-P07"
tc TC-V03 "Duplicate plate, different format (own vehicle)" scenario_active "224000001 > add 'ABC-1234'" \
   '224000001\n5\n2\nABC-1234\n0\n0\n0\n0\n' "+This vehicle is already registered under your Student ID." \
   "C:vehicles.txt:1:^ABC1234"
tc TC-V04 "Duplicate plate of another student (owner not revealed)" scenario_active "224000005 > add 'xyz 999'" \
   '224000005\n5\n2\nxyz 999\n0\n0\n0\n0\n' "+This plate number is already registered in the system." "-224000003"
tc TC-V05 "Student with several vehicles" scenario_active "224000004 > 5 > 1" '224000004\n5\n1\n0\n0\n0\n' \
   "+TWO111" "+TWO222" "+Total: 2 vehicle(s)"
tc TC-V06 "Enter building choosing one of several vehicles" scenario_active "224000004 > 1 > vehicle 2 > accept" \
   '224000004\n1\n2\n1\n0\n0\n' "+Your registered vehicles:" "+Selected vehicle: TWO222 (Pickup)" \
   "+PARKING ACCESS GRANTED" "F:parking_assignments.txt:4|224000004|TWO222|1|Standard|-|"
tc TC-V07 "Enter with saved vehicle (no re-registration)" scenario_active "224000002 > 1 > vehicle 1 > accept" \
   '224000002\n1\n1\n1\n0\n0\n' "+Selected vehicle: ACC111 (Van)" "+Parking Type         : Accessible" "-Enter plate number"
tc TC-V08 "Update vehicle type" scenario_active "224000004 > 5 > 3 > vehicle 1 > type > SUV" \
   '224000004\n5\n3\n1\n1\n2\n0\n0\n0\n' "+Vehicle updated: TWO111 (SUV)." "F:vehicles.txt:TWO111|SUV|224000004"
tc TC-V09 "Update plate number (no active assignment)" scenario_active "224000004 > update plate 'new 555'" \
   '224000004\n5\n3\n1\n2\nnew 555\n0\n0\n0\n' "+Vehicle updated: NEW555 (Sedan)." \
   "F:vehicles.txt:NEW555|Sedan|224000004" "!F:vehicles.txt:TWO111"
tc TC-V10 "Plate change blocked while vehicle is parked" scenario_active "224000001 > update plate" \
   '224000001\n5\n3\n1\n2\n0\n0\n0\n' "+The plate number cannot be changed while the vehicle has an active" \
   "F:vehicles.txt:ABC1234|Sedan|224000001"
tc TC-V11 "Plate change to an existing plate" scenario_active "224000004 > update plate 'TWO222'" \
   '224000004\n5\n3\n1\n2\nTWO222\n0\n0\n0\n' "+This plate number is already registered in the system. No changes were made."
tc TC-V12 "Delete vehicle without active assignment" scenario_active "224000004 > 5 > 4 > vehicle 2 > Y" \
   '224000004\n5\n4\n2\nY\n0\n0\n0\n' "+Vehicle TWO222 deleted." "!F:vehicles.txt:TWO222"
tc TC-V13 "Delete parked vehicle is refused" scenario_active "224000001 > 5 > 4 > vehicle 1" \
   '224000001\n5\n4\n1\n0\n0\n0\n' "+Vehicle ABC1234 has an active parking assignment." "+It cannot be deleted." \
   "F:vehicles.txt:ABC1234"
tc TC-V14 "Delete vehicle that has history keeps the history" scenario_active "224000006 > delete OLD777 > Y" \
   '224000006\n5\n4\n1\nY\n0\n0\n0\n' "+Vehicle OLD777 deleted." "+Past parking records of this vehicle are kept as history." \
   "F:parking_assignments.txt:1|224000006|OLD777|2|Standard|B01-F02-P03|"
tc TC-V15 "Search own vehicle (normalized input)" scenario_active "224000004 > 5 > 5 > 'two-111'" \
   '224000004\n5\n5\ntwo-111\n0\n0\n0\n' "+Vehicle found." "+Plate Number         : TWO111"
tc TC-V16 "Search another student's vehicle is not revealed" scenario_active "224000004 > search 'ABC1234'" \
   '224000004\n5\n5\nABC1234\n0\n0\n0\n' "+No vehicle with plate 'ABC1234' is registered under your Student ID." "-224000001"
tc TC-V17 "Invalid plate characters / length" base "224000005 > add 'A@#', 'AB'" \
   '224000005\n5\n2\nA@#\nAB\n0\n0\n0\n0\n' "O:2:Invalid plate number" "+Vehicle registration cancelled."
tc TC-V18 "Maximum vehicles per student" base "224000005 > add 5 vehicles > add 6th" \
   '224000005\n5\n2\nP1001\n1\n2\nP1002\n1\n2\nP1003\n1\n2\nP1004\n1\n2\nP1005\n1\n2\n0\n0\n0\n' \
   "+You already have the maximum of 5 registered vehicles." "C:vehicles.txt:5:224000005$"

# =====================================================================
group "3. Floors, recommendation and capacity"
tc TC-F01 "First run creates 250 spaces (200 Standard / 50 Accessible)" first_run "0 (shut down)" '0\n' \
   "+Creating the initial building layout." "+Parking spaces       : 250" \
   "C:parking_spaces.txt:200:\|Standard\|Available$" "C:parking_spaces.txt:50:\|Accessible\|Available$"
tc TC-F02 "Each floor: 40 Standard + 10 Accessible" base "224000002 > 9 (statistics)" '224000002\n9\n0\n0\n' \
   "O:5:^  F0[1-5] +Standard +40 +0 +0 +40$" "O:5:^ +Accessible +10 +0 +0 +10$" \
   "C:parking_spaces.txt:40:^B01-F03-.*\|Standard\|" "C:parking_spaces.txt:10:^B01-F05-P(4[1-9]|50)\|.*\|Accessible\|"
tc TC-F03 "Floor 1 recommended when available" base "224000001 > 6" '224000001\n6\n0\n0\n' \
   "+Nearest suitable floor now: Floor 01 (Standard)." "R:F01 +40 +Available  << Recommended"
tc TC-F04 "Floor 2 recommended when Floor 1 Standard is full" floor1_standard_full "224000001 > 6" '224000001\n6\n0\n0\n' \
   "+Nearest suitable floor now: Floor 02 (Standard)." "R:F01 +0 +Unavailable for you"
tc TC-F05 "Brief example, regular student (blocked / unavailable / recommended)" brief_example "224000001 > 6" \
   '224000001\n6\n0\n0\n' "R:F01 +0 +Blocked \(full\)" "R:F02 +0 +Unavailable for you" \
   "R:F03 +2 +Available  << Recommended" "R:F04 +4 +Available$" "R:F05 +6 +Available$"
tc TC-F06 "Brief example, permit holder (same floors)" brief_example "224000002 > 6" '224000002\n6\n0\n0\n' \
   "R:F01 +0 +0 +Blocked \(full\)" "R:F02 +0 +1 +Available  << Recommended" \
   "+Nearest suitable floor now: Floor 02 (Accessible)."
tc TC-F07 "Regular student cannot choose an Accessible-only floor" brief_example \
   "224000001 > 1 > register > choose floor 2 > cancel" '224000001\n1\nREG100\n1\n2\n2\n0\n0\n0\n' \
   "+Floor 02 has no available Standard capacity (Unavailable for you)." "+Access Gate: CLOSED" "-GATE OPEN"
tc TC-F08 "Pending consumes capacity: 3rd student moves to next floor" brief_example \
   "3 regular students enter one after another" \
   '224000001\n1\nR1001\n1\n1\n0\n224000003\n1\nR1003\n1\n1\n0\n224000004\n1\nR1004\n1\n1\n0\n0\n' \
   "F:parking_assignments.txt:224000001|R1001|3|Standard|-|" "F:parking_assignments.txt:224000003|R1003|3|Standard|-|" \
   "F:parking_assignments.txt:224000004|R1004|4|Standard|-|"
tc TC-F09 "Floor becomes available again after release" floor1_standard_full \
   "225000001 exits; 224000001 views floors" '225000001\n4\nY\n0\n224000001\n6\n0\n0\n' \
   "+PARKING RELEASED" "+Nearest suitable floor now: Floor 01 (Standard)."
tc TC-F10 "All Standard full: regular student refused, gate closed" standard_full "224000001 > 1" '224000001\n1\n0\n0\n' \
   "+No Suitable Parking Available." "+Access Gate: CLOSED" "-GATE OPEN" "-Enter plate number"
tc TC-F11 "All Standard full: permit holder still gets Accessible" standard_full "224000002 > 6" '224000002\n6\n0\n0\n' \
   "+Nearest suitable floor now: Floor 01 (Accessible)."
tc TC-F12 "Whole building full: no entry for anyone" building_full "224000002 > 1" '224000002\n1\n0\n0\n' \
   "+No Suitable Parking Available." "+Access Gate: CLOSED" "-GATE OPEN"
tc TC-F13 "Permit holder switches to Standard" base "224000002 > 1 > register > 3 (switch) > 1" \
   '224000002\n1\nACC500\n1\n3\n1\n0\n0\n' "+Switched to Standard parking." "+Parking Type         : Standard"
tc TC-F14 "Student chooses a different floor" base "224000005 > 1 > register > 2 > floor 4" \
   '224000005\n1\nPRM100\n1\n2\n4\n0\n0\n' "+Selected Floor       : 04" "+Parking Type         : Accessible"
tc TC-F15 "Statistics (brief example: 150 parked, 20 pending)" stats_example "224000002 > 9" '224000002\n9\n0\n0\n' \
   "+Occupancy Rate       : 60.00 %" "+Capacity Utilization : 68.00 %" "+Available Capacity   : 80"

# =====================================================================
group "4. Two-stage assignment (Pending / Parked)"
tc TC-P01 "Create Pending assignment; no parking number shown" base "224000001 > 1 > register > accept" \
   '224000001\n1\nABC1234\n1\n1\n0\n0\n' "+PARKING ACCESS GRANTED" "+Status               : Pending" "+GATE OPEN" \
   "-Parking Number" "F:parking_assignments.txt:1|224000001|ABC1234|1|Standard|-|"
tc TC-P02 "Pending deducts exactly one capacity" base "enter, then 6 (floors)" '224000001\n1\nABC1234\n1\n1\n6\n0\n0\n' \
   "R:F01 +39 +Available  << Recommended"
tc TC-P03 "Choosing a full floor is refused" brief_example "224000001 > 1 > register > choose floor 1" \
   '224000001\n1\nREG100\n1\n2\n1\n0\n0\n0\n' "+Floor 01 has no available Standard capacity (Blocked (full))."
tc TC-P04 "Confirm a valid parking number" scenario_active "224000003 > 2 > 8" '224000003\n2\n8\n0\n0\n' \
   "+Parking Location Confirmed." "+Location             : B01-F01-P08" \
   "F:parking_assignments.txt:3|224000003|XYZ999|1|Standard|B01-F01-P08|" \
   "F:parking_spaces.txt:B01-F01-P08|1|8|Standard|Occupied"
tc TC-P05 "Pending -> Parked does not deduct capacity twice" scenario_active "6, confirm 8, 6" '224000003\n6\n2\n8\n6\n0\n0\n' \
   "O:2:F01 +38 +Available"
tc TC-P06 "Occupied space refused; Pending kept" scenario_active "224000003 > 2 > 7" '224000003\n2\n7\n0\n0\n0\n' \
   "+B01-F01-P07 is already occupied." "+Your entry is still Pending." \
   "F:parking_assignments.txt:3|224000003|XYZ999|1|Standard|-|"
tc TC-P07 "Non-existent space / out of range" deleted_space "enter F1, confirm 10, then 55" \
   '224000001\n1\nABC1234\n1\n1\n2\n10\n55\n0\n0\n0\n' "+Parking space B01-F01-P10 does not exist." \
   "+Parking number must be between 1 and 50."
tc TC-P08 "Space on a different floor refused" scenario_active "224000003 > 2 > B01-F02-P08" \
   '224000003\n2\nB01-F02-P08\n0\n0\n0\n' "+Parking B01-F02-P08 is on Floor 02, but your entry is for Floor 01."
tc TC-P09 "Space of a different type refused (permit holder reserved Standard)" base \
   "224000002 > 1 > switch to Standard > confirm 45" '224000002\n1\nACC500\n1\n3\n1\n2\n45\n0\n0\n0\n' \
   "+B01-F01-P45 is an Accessible space, but your entry reserved Standard parking."
tc TC-P10 "Regular student cannot confirm an Accessible space" scenario_active "224000003 > 2 > 45" \
   '224000003\n2\n45\n0\n0\n0\n' "+B01-F01-P45 is an Accessible space. Your Student ID has no accessible parking permit."
tc TC-P11 "Cancel Pending returns capacity" scenario_active "224000003 > 4 > Y > 6" '224000003\n4\nY\n6\n0\n0\n' \
   "+ENTRY CANCELLED" "+Not confirmed (reserved capacity returned)" "R:F01 +39 +Available" \
   "C:parking_assignments.txt:1:^3\|224000003\|XYZ999\|1\|Standard\|-\|01/09/2026\|08:10\|-\|[0-9/]{10} [0-9:]{5}\|Released$"
tc TC-P12 "Invalid Parking ID format" scenario_active "224000003 > 2 > hello" '224000003\n2\nhello\n0\n0\n0\n' \
   "+Invalid Parking ID. Use the format B01-Fxx-Pxx"
tc TC-P13 "Second entry while active is refused" scenario_active "224000001 > 1" '224000001\n1\n0\n0\n' \
   "+You already have an active parking assignment:" "+Access Gate: CLOSED" "-GATE OPEN"
tc TC-P14 "Confirm when already Parked" scenario_active "224000001 > 2" '224000001\n2\n0\n0\n' \
   "+Your parking location is already confirmed."
tc TC-P15 "Confirm without an entry" base "224000001 > 2" '224000001\n2\n0\n0\n' "+You have no active parking entry."

# =====================================================================
group "5. Find My Vehicle"
tc TC-FV01 "Parked vehicle: building, floor, parking, map highlight" scenario_active "224000001 > 3 > Y" \
   '224000001\n3\nY\n0\n0\n' "+VEHICLE FOUND" "+Location             : B01-F01-P07" "+Parking              : P07" "+07:**"
tc TC-FV02 "Pending vehicle: location not invented" scenario_active "224000003 > 3" '224000003\n3\n0\n0\n' \
   "+Actual parking number has not" "+been confirmed yet." "+Floor                : 01" "-VEHICLE FOUND"
tc TC-FV03 "Registered vehicle not parked" scenario_active "224000004 > 3" '224000004\n3\n0\n0\n' \
   "+Vehicle registered, but not" "+currently parked."
tc TC-FV04 "No registered vehicle" scenario_active "224000005 > 3" '224000005\n3\n0\n0\n' "+No Registered Vehicle Found."
tc TC-FV05 "Map and search never reveal other students' vehicles" scenario_active "224000004 > map F1 > search P07" \
   '224000004\n7\n1\n8\n1\nB01-F01-P07\n0\n0\n' "+07:SO" "+Availability         : Occupied" "-ABC1234" "-224000001"

# =====================================================================
group "6. Exit and release"
tc TC-E01 "Release a Parked assignment" scenario_active "224000001 > 4 > Y" '224000001\n4\nY\n0\n0\n' \
   "+PARKING RELEASED" "+Status               : Released" "+GATE OPEN" \
   "F:parking_spaces.txt:B01-F01-P07|1|7|Standard|Available" "R:Thank you."
tc TC-E02 "Released record stored with release time" scenario_active "224000001 > 4 > Y" '224000001\n4\nY\n0\n0\n' \
   "C:parking_assignments.txt:1:^2\|224000001\|ABC1234\|1\|Standard\|B01-F01-P07\|01/09/2026\|08:00\|01/09/2026 08:04\|[0-9]{2}/[0-9]{2}/[0-9]{4} [0-9]{2}:[0-9]{2}\|Released$"
tc TC-E03 "Release cannot happen twice" scenario_active "4 > Y, then 4 again" '224000001\n4\nY\n4\n0\n0\n' \
   "+You have no active parking assignment." "+No parking space was changed."
tc TC-E04 "Released space can be used by another student" scenario_active "224000001 exits; 224000003 confirms 7" \
   '224000001\n4\nY\n0\n224000003\n2\n7\n0\n0\n' "+Location             : B01-F01-P07" "+Parking Location Confirmed."
tc TC-E05 "Logout does not release parking (also after restart)" scenario_active "logout, restart, 224000001 > 3" \
   '224000001\n0\n0\n@@RESTART@@224000001\n3\nN\n0\n0\n' "+Logged out." "+VEHICLE FOUND" \
   "F:parking_assignments.txt:2|224000001|ABC1234|1|Standard|B01-F01-P07|"
tc TC-E06 "Departure not confirmed: nothing changes" scenario_active "224000001 > 4 > N" '224000001\n4\nN\n0\n0\n' \
   "+No changes made. Your assignment is still Parked." "F:parking_spaces.txt:B01-F01-P07|1|7|Standard|Occupied"

# =====================================================================
group "7. Parking records (Maintenance Mode)"
tc TC-M01 "Wrong maintenance key" base "M > wrong" 'M\nwrong\n0\n' "+Invalid maintenance key. Access denied." "-MAINTENANCE MODE\n"
tc TC-M02 "Add a parking space" deleted_space "M > key > 2 > floor 1 > number 10 > Standard" \
   "M\n$K\n2\n1\n10\n1\n0\n0\n" "+Parking space B01-F01-P10 (Standard) added." \
   "F:parking_spaces.txt:B01-F01-P10|1|10|Standard|Available" "+Floor 01 now has 40 Standard and 10 Accessible spaces."
tc TC-M03 "Add duplicate Parking ID refused" base "M > key > 2 > 1 > 7" "M\n$K\n2\n1\n7\n0\n0\n" \
   "+Parking space B01-F01-P07 already exists. Duplicate IDs are not allowed."
tc TC-M04 "Floor outside 1-5 refused" base "M > key > 2 > floor 6, 0, then 1 > 7" "M\n$K\n2\n6\n0\n1\n7\n0\n0\n" \
   "O:2:Please enter a number between 1 and 5." "+already exists"
tc TC-M05 "Update parking type; statistics follow the records" base "M > key > 3 > B01-F05-P40 > Y; then student stats" \
   "M\n$K\n3\nB01-F05-P40\nY\n0\n224000002\n9\n0\n0\n" "+Parking space B01-F05-P40 is now Accessible." \
   "F:parking_spaces.txt:B01-F05-P40|5|40|Accessible|Available" "R:F05 +Standard +39 " "R:^ +Accessible +11 "
tc TC-M06 "Delete an available parking space" base "M > key > 4 > B01-F05-P50 > Y" "M\n$K\n4\nB01-F05-P50\nY\n0\n0\n" \
   "+Parking space B01-F05-P50 deleted." "!F:parking_spaces.txt:B01-F05-P50"
tc TC-M07 "Delete an occupied space refused" scenario_active "M > key > 4 > B01-F01-P07" "M\n$K\n4\nB01-F01-P07\n0\n0\n" \
   "+is occupied by a parked vehicle." "F:parking_spaces.txt:B01-F01-P07"
tc TC-M08 "Delete/update refused when capacity < Parked + Pending" brief_example \
   "2 students fill F3; M > delete P40; update P39" \
   "224000001\n1\nR1001\n1\n1\n0\n224000003\n1\nR1003\n1\n1\n0\nM\n$K\n4\nB01-F03-P40\n3\nB01-F03-P39\n0\n0\n" \
   "O:2:Floor 03 Standard capacity is fully reserved \(30 parked \+ 10 pending of 40 spaces\)" \
   "F:parking_spaces.txt:B01-F03-P40|3|40|Standard" "F:parking_spaces.txt:B01-F03-P39|3|39|Standard"
tc TC-M09 "Show occupied / available spaces" scenario_active "M > key > 1 > F1 occupied; 1 > F1 available" \
   "M\n$K\n1\n1\n3\n1\n1\n2\n0\n0\n" "+Spaces shown: 1" "+Spaces shown: 49" "R:B01-F01-P07 +01 +P07 +Standard +Occupied"
tc TC-M10 "Assignment records (active + history)" scenario_active "M > key > 5 > all" "M\n$K\n5\n1\n0\n0\n" \
   "+Records shown: 3 of 3" "R:Released$"
tc TC-M11 "Consistency check reports problems without deleting data" corrupt "start; M > key > 6" "M\n$K\n6\n0\n0\n" \
   "+parking availability value(s) did not match the assignments and were rebuilt." \
   "+Assignment #2: vehicle GHOST1 is not registered." "+Records were not changed automatically." \
   "F:parking_assignments.txt:2|224000004|GHOST1|"

# =====================================================================
group "8. Files and robustness"
tc TC-FL01 "Restart restores Pending, Parked and history" base \
   "run 1: park, pending, history; restart; run 2: find + records" \
   "224000001\n1\nABC1234\n1\n1\n2\n7\n0\n224000003\n1\nXYZ999\n1\n1\n0\n224000006\n1\nOLD777\n1\n1\n2\n3\n4\nY\n0\n0\n@@RESTART@@224000001\n3\nN\n0\n224000003\n3\n0\nM\n$K\n5\n1\n0\n0\n" \
   "+Assignment records   : 3 (2 active)" "+Location             : B01-F01-P07" "+Actual parking number has not" \
   "+Records shown: 3 of 3"
tc TC-FL02 "Missing data files (first run)" first_run "0" '0\n' "+vehicles.txt not found." \
   "+parking_assignments.txt not found." "+Parking spaces       : 250" "E:parking_spaces.txt"
tc TC-FL03 "Empty data files" empty_files "0" '0\n' "+Creating the initial building layout." \
   "+Registered vehicles  : 0" "+Parking spaces       : 250"
tc TC-FL04 "Students file missing: system does not start" no_students "(none)" '' \
   "+Cannot open" "+System cannot start. Gate Closed." "X:1"
tc TC-FL05 "Corrupted lines skipped and original backed up" corrupt "0" '0\n' \
   "+vehicles.txt line 5 skipped: expected 3 fields." "+skipped: duplicate plate number." \
   "+skipped: invalid plate number." "+skipped: unknown vehicle type." "+skipped: floor out of range." \
   "+skipped: duplicate Parking ID." \
   "+invalid line(s) ignored. Original kept in" "E:vehicles.txt.bak" "E:parking_assignments.txt.bak" \
   "F:vehicles.txt.bak:THIS LINE IS BROKEN"
tc TC-FL06 "Windows line endings (CR LF) in students file" crlf "224000002" '224000002\n0\n0\n' \
   "+Accessible Permit    : Yes (detected automatically)"
tc TC-FL07 "Assignment array full: overflow line skipped, entry refused" assignments_full "start; 224000001 > 1 > vehicle 1 > accept" \
   '224000001\n1\n1\n1\n0\n0\n' "+skipped: assignment storage is full." \
   "+Assignment storage is full. Entry cannot be recorded." "+Access Gate: CLOSED" "-GATE OPEN"

MODE="readonly"
tc TC-FL08 "Save failure: vehicle not registered" base "read-only data folder; add vehicle" \
   '224000001\n5\n2\nABC1234\n1\n0\n0\n0\n' "+Could not save vehicle data. The vehicle was NOT registered." \
   "-registered successfully" "!F:vehicles.txt:ABC1234"
tc TC-FL09 "Save failure: gate stays closed" scenario_active "read-only data folder; 224000004 enters" \
   '224000004\n1\n1\n1\n0\n0\n' "+Could not save the parking assignment. Entry was NOT granted." \
   "+Access Gate: CLOSED" "-GATE OPEN" "-PARKING ACCESS GRANTED"
tc TC-FL10 "Save failure: confirmation not recorded" scenario_active "read-only data folder; 224000003 confirms 8" \
   '224000003\n2\n8\n0\n0\n' "+Location NOT confirmed; entry is still Pending." "-Parking Location Confirmed."
tc TC-FL11 "Save failure: release not recorded" scenario_active "read-only data folder; 224000001 exits" \
   '224000001\n4\nY\n0\n0\n' "+Could not save the assignment. Parking was NOT released." "-PARKING RELEASED"
MODE="normal"

not_tested TC-NT01 "Student changes own permit" "There is no menu path or input that edits students.txt (by design). TC-A01 checks the file is unchanged after a session."
not_tested TC-NT02 "Statistics with 0 parking spaces (UI)" "Reaching 0 spaces needs 250 manual deletions; division by zero is covered by unit test 'Percentage with total 0 returns 0'."
not_tested TC-NT03 "Windows build and console" "Tests ran on Linux (g++). The program uses only standard C++; build steps for Windows are in README.md and must be run by the team."

# =====================================================================
echo ""
echo "Running unit tests..."
UNIT_OUT="$("$ROOT/build/unit_tests")"
UNIT_CODE=$?
echo "$UNIT_OUT" | tail -1

{
    echo "# Test Results — Smart Campus Parking System"
    echo ""
    echo "> Generated automatically by \`tests/run_tests.sh\` on $(date '+%d/%m/%Y %H:%M') ($(uname -s), $(g++ --version | head -1))."
    echo "> Every **Actual Output** below was produced by running the real program; nothing was written by hand."
    echo "> Full console output of each case: \`tests/results/outputs/<ID>.txt\`."
    echo ""
    echo "**Console test cases:** $PASS passed, $FAIL failed, $SKIPPED not tested automatically (reason given)."
    echo ""
    echo "**Unit tests (\`tests/unit_tests.cpp\`):** $(echo "$UNIT_OUT" | tail -1) Exit code $UNIT_CODE."
    echo "$BODY"
    echo ""
    echo "### Unit test output"
    echo ""
    echo '```'
    echo "$UNIT_OUT"
    echo '```'
} >"$MD"

rm -rf "$WORK"
echo ""
echo "Console tests: $PASS passed, $FAIL failed, $SKIPPED not tested automatically."
echo "Report written to tests/results/Test_Results.md"
[ $FAIL -eq 0 ] && [ $UNIT_CODE -eq 0 ]
