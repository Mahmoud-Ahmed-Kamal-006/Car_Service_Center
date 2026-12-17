# Smart Car Service & Repair Center — Phase 2

**Course:** CMPS103 – Data Structures and Algorithms (Fall 2026)
**Phase:** 2 — Full simulation, input/output files, interactive and silent modes, and all three bonus features
**Team:** Mahmoud KamalEldin Mansour, Youssef Atef Kodsy, Salma Elhoseny Adel, Nawal Salah (`ID.txt`) · **Workload split:** `1_Team_Workload_Sheet/Team_Workload_Phase2.xlsx`

---

## 1. Submission contents

```
FINAL_SUBMISSION/
├─ 1_Team_Workload_Sheet/Team_Workload_Phase2.xlsx    team workload (who did what + weights)
├─ 2_Test_Cases/  (+ 2_Test_Cases.zip)                  test inputs, their outputs, Test_description.txt
└─ 3_Phase2_Code_and_ID/  (+ 3_Phase2_Code_and_ID.zip)
   ├─ ID.txt                                             names, IDs, emails
   ├─ CarServiceCenter/                                  the code (open CarServiceCenter.sln)
   └─ TestFiles/                                         same test files, so Visual Studio finds them
```

| Deliverable (Doc[2], Phase 2) | Where |
|---|---|
| `ID.txt` (names, IDs, emails) | `3_Phase2_Code_and_ID/ID.txt` |
| Team workload document | `1_Team_Workload_Sheet/Team_Workload_Phase2.xlsx` |
| Final project code (no executables) | `3_Phase2_Code_and_ID/CarServiceCenter/` |
| 6 sample input files (100 … 350 cars) + their output files | `2_Test_Cases/FileN_XXXcars.txt`, `FileN_XXXcars_output.txt` |
| A file designed for cancellation & rescheduling | `2_Test_Cases/File1_100cars.txt` |
| `Test_description.txt` | `2_Test_Cases/Test_description.txt` |
| Bonus test file (VIP, COMBO, Rescue Unit) + output | `2_Test_Cases/Bonus_20cars.txt`, `Bonus_20cars_output.txt` |

---

## 2. Build and run

**Visual Studio:** open `CarServiceCenter.sln` → Build → Run (Ctrl + F5).
The program runs inside the `TestFiles` folder, so you can type a test file name directly
(e.g. `File1_100cars.txt`); output files you name are written there too.

In Solution Explorer the files use the standard Visual Studio folders:
**Header Files** (all `.h`, including the `DS` lists), **Source Files** (all `.cpp`) and
**Resource Files** (this README and the test files, so they open from Visual Studio).
These are Visual Studio filters only: the files stay where they are on disk.

**g++:**
```
g++ -std=c++11 -Wall -o CarServiceCenter *.cpp
./CarServiceCenter
```

**Menu:** 1) Interactive (prints each timestep, ENTER to continue) · 2) Step-by-step
(prints each timestep without stopping) · 3) Silent (output file only) · 4) Data-structure
tests · 5) Exit. After choosing a mode the program asks for the input and output file names.
The UI only reads the names; `Center` opens and writes the files.

**Batch (silent) run:** `CarServiceCenter <input> <output>`

---

## 3. Phase 2 features → functions

Every item of the workload sheet is a member function of `Center` (rows = sheet numbers).

| # | Feature (weight) | Member | Function(s) | Lists touched |
|---|---|---|---|---|
| 1 | Main simulation function (0.25) | Nawal Salah | `Simulate()` | all |
| 2 | Load input file into IDLE (0.75) | Nawal Salah | `LoadInputFile()`, `ReadNextLine()`, `ReadBonusTag()`, `CreateBays()`, `LineParser` | IDLE, free bays |
| 3 | Move arrived cars IDLE → ERLY/LATE/REDY (0.5) | Nawal Salah | `MoveArrivedCars()` | IDLE → ERLY / LATE / REDY (VIP REDY, RMOT) |
| 4 | Move ERLY cars to REDY (0.5) | Salma Elhoseny Adel | `MoveEarlyToReady()` | ERLY → REDY |
| 5 | Move LATE cars to REDY (0.5) | Salma Elhoseny Adel | `MoveLateToReady()` | LATE → REDY |
| 6 | Handle cancellation (0.75) | Salma Elhoseny Adel | `HandleLateCancellation()`, `CancelAfterDiagnosis()` | LATE → CNCL, DIAG → CNCL |
| 7 | Handle early rescheduling (0.75) | Salma Elhoseny Adel | `HandleRescheduling()` | ERLY → IDLE |
| 8 | Assign REDY cars to diagnosis bays (0.5) | Youssef Atef Kodsy | `AssignReadyToDiagBays()`, `MoveToDiag()` | (VIP) REDY → DIAG |
| 9 | Check finished diagnosis & generate service list (1.25) | Youssef Atef Kodsy | `CheckFinishedDiagnosis()`, `GenerateServiceList()` | DIAG → WAIT / CNCL |
| 10 | Move car to its next waiting list SS/FS (1.5) | Mahmoud KamalEldin Mansour | `MoveToNextWaitList()`, `ChooseFSWaitList()`, `WaitingTimeAhead()` | → MB / EB / WB wait |
| 11 | Assign waiting cars to service bays, FCFS (1.5) | Mahmoud KamalEldin Mansour | `AssignWaitingToServiceBays()`, `MoveToServ()` | WAIT → SERV |
| 12 | Move finished cars to FNSH (0.75) | Youssef Atef Kodsy | `CheckFinishedServices()`, `MoveToFinish()` | SERV → FNSH / WAIT |
| 13 | Statistics, output file, silent mode (0.75) | Nawal Salah | `Statistics` class, `CollectBayStatistics()`, `WriteOutputFile()`, silent branch of `Simulate()` | FNSH, CNCL, bays |
| 14 | 6 input files + outputs (0.25) | Nawal Salah | `TestFiles/` | — |
| B1 | Bonus: VIP cars (3%) | Salma Elhoseny Adel (3%) | `VipWaitQueue`, `MoveToVipRedy()`, `AssignVipServiceBays()`, `Car::GetVipPriority()` | VIP REDY, VIP MB/EB/WB wait |
| B2 | Bonus: COMBO overhaul (3%) | Youssef Atef Kodsy (3%) | `MoveToCombo()`, `AssignComboBays()`, `Car::StartCombo()`, `Car::TakeSecondBay()` | COMBO wait → SERV |
| B3 | Bonus: Mobile Rescue Unit (4%, shared) | Mahmoud KamalEldin Mansour (2%) | `MoveToRmot()`, `AssignRescueBays()` | RMOT → RESC |
| B3 | | Nawal Salah (2%) | `MoveToRescue()`, `CheckFinishedRescues()` | RESC → FNSH |

### 3.1 Order of work inside one timestep (`Simulate`)

```
currentTime++
 1. MoveArrivedCars()             IDLE -> ERLY / LATE / REDY (VIP REDY, RMOT)   (VT <= now)
 2. HandleRescheduling()          ERLY -> IDLE                    (prob. Presc)
 3. HandleLateCancellation()      LATE -> CNCL                    (prob. Pcancel)
 4. MoveEarlyToReady()            ERLY -> REDY
 5. MoveLateToReady()             LATE -> REDY
 6. CheckFinishedDiagnosis()      DIAG -> WAIT / COMBO wait, or CNCL   (frees D bays)
 7. CheckFinishedServices()       SERV -> WAIT (next service) or FNSH  (frees bays)
 8. CheckFinishedRescues()        RESC -> FNSH                     (bonus, frees RBs)
 9. AssignReadyToDiagBays()       VIP REDY, then REDY -> DIAG
10. AssignVipServiceBays()        VIP WAIT -> SERV                 (bonus, before everyone)
11. AssignComboBays()             COMBO wait -> SERV (MB + EB)     (bonus)
12. AssignWaitingToServiceBays()  WAIT -> SERV
13. AssignRescueBays()            RMOT -> RESC                     (bonus)
14. print the screen (interactive / step-by-step modes)
until every car is in FNSH or CNCL; then statistics and output file
```
Finished work is checked **before** new work is assigned, so a bay freed at timestep *t*
is reused at *t*, and a car whose diagnosis ends at *t* can start its first service at *t*.

---

## 4. Rules and our interpretations

Where the description leaves a choice open, this is what the code does and why.

| Rule | Implementation |
|---|---|
| **Arrival** | At timestep *t* every IDLE car with VT ≤ *t* leaves IDLE: VT < PT → ERLY, VT > PT → LATE, VT = PT → REDY (on time). |
| **Early cars** | ERLY is sorted by PT. Every ERLY car with PT ≤ *t* enters REDY. Then, if REDY is empty **and** no car arrived on time at *t*, up to **3** cars from the top of ERLY enter REDY early. |
| **Late cars wait for 3 on-time cars** | `onTimeEntered` counts every non-late car that has entered REDY. A late car stores this count when it arrives (`Car::onTimeRef`). It may enter REDY once `onTimeEntered − onTimeRef ≥ 3`, i.e. 3 on-time cars have entered after it. LATE is FIFO, so only the front car is checked; at most **2** late cars move per timestep. |
| **No more on-time cars** | If no non-late car is left in IDLE (`idleNonLate == 0`) and ERLY is empty, no on-time car can ever arrive, so the 3-car condition is dropped (the 2-per-timestep limit stays). Without this the last late cars would wait forever. |
| **Probabilities** | "random 0–100, T ≤ P" is implemented as `Random::Chance(P)` (uniform 1–100 ≤ P), so P is exactly P %: Pcancel = 0 never cancels, 100 always does. |
| **Cancellation, case 1** | Each timestep, with probability Pcancel, one **random** car of LATE (any position, using `RemovableQueue::RemoveAt`) cancels. |
| **Cancellation, case 2** | A car that has just finished diagnosis cancels with probability Pcancel (before services are generated). |
| **Cancelled car times** | CT = FT = cancel timestep, TS = 0, TW = CT − VT. |
| **Rescheduling** | Each timestep, with probability Presc, one random ERLY car gets VT_new = *t* + 1…10 and PT_new = max(PT_old + 1, VT_new) + 0…10, so PT_new > PT_old, VT_new > *t* and VT_new ≤ PT_new. It goes back to IDLE (sorted by VT). A car reschedules **at most twice**; a third request is refused. Without this limit a single early car with Presc = 100 is rescheduled every timestep and the run never ends. |
| **Diagnosis** | Free D bays are used FIFO, REDY is FCFS. Diagnosis lasts DD from the file. |
| **Service list** | 1–3 **different** services in random order; MB 3–8, EB 2–6, WB 1–3 timesteps; SS or FS with 50 % each. Only unit types that have at least one bay are used. |
| **SS / FS** | SS: the next service in the list decides the waiting list. FS: among its remaining services, the car joins the waiting list with the **minimum total service time** of the cars already waiting (`WaitQueue::GetTotalServiceTime`, O(1)); ties go to MB, then EB, then WB. That service is moved to the front of the car's list (`ServiceList::MoveTypeToFront`, node relinked, not copied). |
| **Service bays** | Each waiting list is FCFS. A car takes a free bay of its type; a wash bay accepts cars until it holds `WB_Cap` of them and stays in the free list while it has room. |
| **After a service** | The bay is released. If the car has services left it joins its next waiting list (SS/FS rule again), otherwise it moves to FNSH with FT = *t*. |
| **End** | The run ends at the timestep when FNSH + CNCL = M. |
| **Input validation** | The file is rejected (message, back to the menu) if it is missing, a number is missing, N_DU < 1, there is no service bay at all, or WB_Cap < 1 with wash bays. CIDs may be written `190` or `C190`. |

---

## 5. Bonus features

All three are on. The input format is extended (both extensions are optional, so the
regular test files are unchanged):
```
N_DU N_MU N_EU N_WU [N_RU RB_Speed]          N_RU rescue bays, RB_Speed km per timestep (default 10)
VT CID PT DD [VIP tier | COMBO duration | REMOTE km]     one tag per car; the number is optional
```
Defaults when the number is left out: VIP tier 3, COMBO duration 6, REMOTE 10 km. The file is
rejected if a tag is unknown, a COMBO car exists without an MB and an EB, or a remote car exists
without a rescue bay.

| Feature | Design |
|---|---|
| **VIP cars** | On arrival a VIP car goes straight to `vipRedyList` (`priQueue`), even if early or late, and is diagnosed before regular cars. It is never cancelled. After diagnosis it waits in `vipWaitLists[MB/EB/WB]` (`VipWaitQueue`, derived from `priQueue`), which are served before the regular lists. **Priority (3 factors):** `tier × 1,000,000 − PT × 1000 − VT`: higher tier first, then earlier appointment, then earlier arrival. FS VIP cars compare only the VIP lists (regular cars never delay them); FS regular cars compare regular + VIP totals, since VIP cars are served first. |
| **COMBO overhaul** | A COMBO car is diagnosed (and may cancel) like a regular car, but gets one service instead of a random list. It waits FCFS in `comboWaitList` until an MB **and** an EB are both free at the same timestep, takes both for the combo duration (`Car::StartCombo`: the MB is `assignedBay`, the EB is `secondBay`), then finishes. COMBO bays are assigned after VIP and before regular cars. |
| **Mobile Rescue Unit** | A remote request has VT = PT = request time. It waits FCFS in `rmotList` for a free rescue bay (`freeBays[RU]`). Travel time = ⌈distance / RB_Speed⌉ (at least 1), counted as **waiting**; the repair on site takes DD, counted as **service** (an `RU` service in the car's list). The car is in `rescueList` (key −end time) until the rescue ends, then it is finished and the RB is free again. No diagnosis, cancellation or rescheduling. |

The screen shows the bonus lists after the regular ones (VIP REDY, VIP waiting, COMBO waiting,
RMOT, free RBs, in-rescue). In the output file bonus cars are tagged after the state, RB
utilization is added, and a Bonus Statistics block gives the average TW of finished VIP, COMBO,
remote and normal cars. COMBO and remote cars have no SS/FS list, so they are left out of the
FS/SS comparison.

---

## 6. Output file and statistics

One line per car, **sorted descending by FT** (FT = CT for cancelled cars), in fixed-width,
left-aligned columns (FT 6, CID 8, PT/VT/TW/TS 6), followed by the statistics block:
```
FT    CID     PT    VT    TW    TS    State
82    C190    50    50    10    22    F
80    C26     75    75    5     0     C
46    C16     5     5     36    5     F  COMBO
------------------------- Statistics -------------------------
```
FNSH and CNCL are both kept sorted descending, so `WriteOutputFile` **merges** them (peek both,
take the larger FT). The cars are put back afterwards, so the lists are not changed.
PT and VT are the car's final values (after any rescheduling).

| Statistic | Definition |
|---|---|
| Total Simulation Time | last timestep |
| Avg TW, Avg TS | averages over **finished** cars. TW = FT − VT − TS, so it includes time in ERLY/LATE/REDY, in diagnosis, and in the waiting lists |
| Wait-to-Service Ratio | Avg TW / Avg TS × 100 |
| Bay Utilization (per type) | Σ busy time of the bays of that type / (number of places × total time) × 100. A wash bay counts as `WB_Cap` places |
| Cancellation Rate | cancelled cars / M × 100 |
| Rescheduling Rate | cars that rescheduled at least once / M × 100 (the number of reschedule requests is also shown) |
| FS / SS Average WT | average TW of finished FS cars / SS cars (COMBO and remote cars excluded) |
| Latency reduction via FS | (SS avg − FS avg) / SS avg × 100 (printed as an "increase" if FS was slower) |
| Bonus block | average TW of finished VIP, COMBO, remote and normal cars; RB utilization in the bay line |

Statistics are collected by the `Statistics` class **while the simulation runs**
(`RecordFinished`, `RecordCancelled`, `RecordReschedule`), and bay figures once at the end
(`CollectBayStatistics`). `Statistics::Print(ostream&)` writes the same block to the output
file and, in interactive/step mode, to the screen.

---

## 7. Data structures (from Phase 1, plus `GetAt` and the bonus lists)

| List | Structure | Key / order |
|---|---|---|
| IDLE | `priQueue<Car*>` | −VT (earliest arrival; a rescheduled car is re-inserted at its new place) |
| ERLY | `RemovablePriQueue<Car*>` | −PT; `GetAt`/`RemoveAt` for random rescheduling |
| LATE | `RemovableQueue<Car*>` | FIFO; `RemoveAt` for random cancellation |
| REDY | `LinkedQueue<Car*>` | FIFO |
| DIAG, SERV | `priQueue<Car*>` | −end time: only the front is checked each timestep |
| MB / EB / WB waiting | `WaitQueue` (×3) | FIFO + running total of waiting service time |
| CNCL, FNSH | `priQueue<Car*>` | +CT / +FT: latest first (screen and output order) |
| Free bays | `LinkedQueue<Bay*>` (×4) | FIFO |
| Car's services | `ServiceList` | FIFO + `MoveTypeToFront` for FS |
| Bonus: VIP REDY | `priQueue<Car*>` | VIP priority |
| Bonus: VIP MB / EB / WB waiting | `VipWaitQueue` (×3, derived from `priQueue`) | VIP priority + running total of waiting service time |
| Bonus: COMBO waiting | `LinkedQueue<Car*>` | FIFO |
| Bonus: RMOT | `LinkedQueue<Car*>` | FIFO |
| Bonus: in rescue | `priQueue<Car*>` | −end time |
| Bonus: free rescue bays | `LinkedQueue<Bay*>` (`freeBays[RU]`) | FIFO |

All derived classes inherit from the lab `LinkedQueue` / `priQueue`; the lab classes contain only
the allowed additions (`count`, `GetCount()`, `Print()`). Phase 2 added one member to a derived
class: `RemovablePriQueue::GetAt(index, item)` (read the item at a position without removing it).

**Rules kept:** no global variables (constants are class `enum`s, `Random` has only static
functions), no `friend`, no STL (only `<iostream>`, `<fstream>`, `<cstdlib>`, `<ctime>`;
input lines are parsed by our own `LineParser` on a `char` array, not `std::string`),
and **share, move, don't copy**: every `Car` is created once in `LoadInputFile`, every `Bay` once
in `CreateBays`; lists hold pointers only.

---

## 8. Testing

| Check | Result |
|---|---|
| Compiler warnings (`g++ -Wall -Wextra -pedantic`, -O0 and -O2) | 0 |
| Unit tests (menu option 4), incl. `VipWaitQueue`, `LineParser`, COMBO car | 12 / 12 pass |
| AddressSanitizer + UndefinedBehaviorSanitizer: 120 regular random inputs (no wash/EB bays, Pcancel/Presc = 0 and 100, M = 0, …) and 150 random inputs mixing VIP, COMBO and REMOTE cars | 0 errors, every run ends |
| 2,100-car input | finishes in well under a second |
| Valgrind, two runs + tests in one session | all heap blocks freed |
| Output checker on every run: each car exactly once, sorted by FT, FT = VT + TW + TS, cancelled TS = 0, finished TW ≥ DD, rescheduled PT increased, correct bonus tag, VIP/remote never cancelled, remote PT = VT and TS = DD | pass |
| Invalid/missing input file, unknown tag, COMBO without EB, REMOTE without RB, RB speed 0 | message, back to menu |
