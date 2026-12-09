<div align="center">

# Vault Heist II: The Escape Network

**An interactive C++20 / SFML graph-algorithms strategy game — learn classical graph theory by planning an escape across a locked-down city.**

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![SFML](https://img.shields.io/badge/SFML-2.6.2-8CC445?style=flat-square&logo=sfml&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20x64-0078D6?style=flat-square&logo=windows&logoColor=white)
![Campaign](https://img.shields.io/badge/Campaign-5%20Acts%20%7C%2010%20Missions-B71C1C?style=flat-square)

<br/>

<img src="assets/screenshots/main_menu.png" alt="Vault Heist II Main Menu" width="88%"/>

</div>

---

## Overview

You have breached the vault, and the city-wide alarm is active. Districts are **vertices**, streets are **edges**, and your objective is to escape from the **Vault District** to the **Airfield** by clearing **10 interactive missions across 5 acts** — tracing, validating, and applying core graph algorithms step by step.

- **Course:** Data Structures (Semester Project - Deliverable 02)
- **Team:** Mehreen Mahmud (`24I-3122`) · Minaal Mohsin (`25I-3054`)

---

## Visual Showcase

<table>
  <tr>
    <td width="50%" align="center">
      <img src="assets/screenshots/campaign_map.png" alt="Campaign Map" width="100%"/><br/>
      <sub><b>Campaign Map</b> — Scrollable 5-act escape route with saved star ratings</sub>
    </td>
    <td width="50%" align="center">
      <img src="assets/screenshots/level_1_1_representations.png" alt="Level 1.1 Graph Representations" width="100%"/><br/>
      <sub><b>Act 1 · Level 1.1 (Map the City)</b> — Synchronized List, Matrix &amp; Edge List viewer</sub>
    </td>
  </tr>
  <tr>
    <td width="50%" align="center">
      <img src="assets/screenshots/level_2_1_dijkstra.png" alt="Level 2.1 Dijkstra" width="100%"/><br/>
      <sub><b>Act 2 · Level 2.1 (Fastest Escape)</b> — Interactive Dijkstra trace &amp; live distance table</sub>
    </td>
    <td width="50%" align="center">
      <img src="assets/screenshots/level_3_1_kruskal.png" alt="Level 3.1 Kruskal MST" width="100%"/><br/>
      <sub><b>Act 3 · Level 3.1 (Build the Tunnel)</b> — Kruskal MST &amp; Union-Find cycle detection</sub>
    </td>
  </tr>
  <tr>
    <td width="50%" align="center">
      <img src="assets/screenshots/level_5_2_maxflow.png" alt="Level 5.2 Edmonds-Karp Max Flow" width="100%"/><br/>
      <sub><b>Act 5 · Level 5.2 (Escape Capacity)</b> — Edmonds–Karp max flow &amp; residual capacities</sub>
    </td>
    <td width="50%" align="center">
      <img src="assets/screenshots/result_victory.png" alt="Mission Complete Summary" width="100%"/><br/>
      <sub><b>Mission Complete</b> — Star rating, algorithm verification &amp; execution summary</sub>
    </td>
  </tr>
</table>

---

## Campaign Missions

| Act | Level | Mission | Algorithm / Concept |
| :-: | :-: | :--- | :--- |
| **1** | 1.1 | Map the City | Adjacency List, Adjacency Matrix & Edge List |
| **1** | 1.2 | Scout the Districts | BFS, DFS, Connected Components & Cycle Detection |
| **2** | 2.1 | Fastest Escape | Dijkstra's Shortest Path (Custom Binary Min-Heap) |
| **2** | 2.2 | Toll Trap | Bellman–Ford (Negative Weights & Negative Cycle Detection) |
| **3** | 3.1 | Build the Tunnel | Kruskal's MST + Union-Find (Path Compression & Rank) |
| **3** | 3.2 | Power the District | Prim's MST (Binary Min-Heap) |
| **4** | 4.1 | Schedule the Heist | Kahn's Topological Sort (DAG & Cycle Trap) |
| **4** | 4.2 | Crew Assignment | Bipartite Graph Check (BFS Two-Colouring & Odd-Cycle Trap) |
| **5** | 5.1 | Find the Weak Point | Bridges & Articulation Points (DFS Low-Link Values) |
| **5** | 5.2 | Escape Capacity | Edmonds–Karp Maximum Flow & Minimum s–t Cut |

---

## Project Structure

The codebase strictly separates **pure C++ algorithms and level logic** (zero SFML dependencies) from **SFML screens and UI components**, enabling every core algorithm and level to be unit-tested headlessly from the command line.

```text
Vault-Heist-II/
├── src/
│   ├── main.cpp                          # Entry point, window loop, audio, screen routing
│   ├── core/                             # Pure C++ graph data structures & algorithms
│   │   ├── Graph.h / .cpp                # Synchronized adjacency list, matrix & edge list
│   │   ├── GraphAlgorithms.h / .cpp      # BFS, DFS, Dijkstra, Bellman-Ford, MST, Topo,
│   │   │                                 # Bipartite, Bridges/Articulation Points, Edmonds-Karp
│   │   ├── MinHeap.h / .cpp              # Custom binary min-heap
│   │   ├── Results.h                     # Algorithm result structs
│   │   └── StepLog.h / .cpp              # Step-by-step execution recorder
│   ├── engine/                           # Game systems (data loading, validation, scoring)
│   │   ├── JsonReader.h / .cpp           # Lightweight JSON parser
│   │   ├── LevelManager.h / .cpp         # Loads JSON levels into LevelData + Graph
│   │   ├── ScoreManager.h / .cpp         # Heat, mistakes, stars & campaign_progress.txt I/O
│   │   └── Validator.h / .cpp            # Independent invariant & level validator
│   ├── levels/                           # Interactive gameplay state machines (Acts 1–5)
│   │   └── Level1_1.h/.cpp … Level5_2.h/.cpp
│   ├── screens/                          # Full-window SFML screens
│   │   ├── StartupScreen.h / .cpp        # Animated launch & loading screen
│   │   ├── MainMenuScreen.h / .cpp       # Title menu & instructions overlay
│   │   ├── CampaignScreen.h / .cpp       # Scrollable 10-mission escape map
│   │   └── LevelScreen.h / .cpp          # Active mission host, HUD & state tables
│   └── ui/                               # Reusable SFML rendering widgets
│       ├── GraphRenderer.h / .cpp        # Vertices, weighted/directed edges & badges
│       ├── RepresentationViewer.h / .cpp # Tabbed List / Matrix / Edge List inspector
│       ├── QuestionBox.h / .cpp          # Interactive quiz panel (Level 1.1)
│       └── ResultView.h / .cpp           # Mission complete / failed summary overlay
├── levels/                               # JSON level definitions (level_1_1..5_2 + *_trap.json)
├── assets/
│   ├── audio/                            # Background music & alarm sound effects
│   ├── backgrounds/                      # Screen & per-act background art
│   ├── fonts/                            # UI typography (.ttf)
│   └── screenshots/                      # In-game screenshots used in this README
├── tests/                                # Standalone console unit tests (no SFML needed)
│   ├── Level11Test.cpp … Level52Test.cpp # Automated algorithm & gameplay test suites
│   ├── run_tests.ps1                     # One-command build & run script for all suites
│   └── checklists/                       # Manual QA & verification checklists
├── docs/                                 # Developer manual, reports & walkthrough PDFs
│   ├── USER_MANUAL.md
│   ├── DS_deliverable2_Project_Report.pdf
│   ├── DS_Deliverable2_Test_Report.pdf
│   └── Vault_Heist_II_Complete_Walkthrough.pdf
├── campaign_progress.txt                 # Saved best star ratings per mission
└── README.md
```

---

## Setup & Build

### Prerequisites
- **OS:** Windows (64-bit)
- **Compiler / IDE:** Visual Studio 2022 or newer (*Desktop development with C++*, C++20)
- **Graphics & Audio Library:** [SFML 2.6.2 (64-bit, VC17)](https://www.sfml-dev.org/download/sfml/2.6.2/)

### Building in Visual Studio
1. Open `Vault-Heist-II.slnx` (or create an **Empty C++ Project** and add all `.cpp` and `.h` files inside `src/` — **exclude** `tests/`).
2. Open **Project → Properties** (`Platform: x64`):
   - **C/C++ → Language → C++ Language Standard:** `ISO C++20 Standard (/std:c++20)`
   - **C/C++ → General → Additional Include Directories:**
     `$(ProjectDir)src;<SFML_DIR>\include`
   - **Linker → General → Additional Library Directories:**
     `<SFML_DIR>\lib`
   - **Linker → Input → Additional Dependencies:**
     - **Debug:** `sfml-graphics-d.lib;sfml-window-d.lib;sfml-system-d.lib;sfml-audio-d.lib`
     - **Release:** `sfml-graphics.lib;sfml-window.lib;sfml-system.lib;sfml-audio.lib`
3. Copy the SFML runtime DLLs from `<SFML_DIR>\bin` (including `openal32.dll`) into the project root (or next to the built `.exe`).
4. Ensure the **Debugging Working Directory** is set to `$(ProjectDir)` (Visual Studio default) so the game locates `assets/`, `levels/`, and `campaign_progress.txt`.
5. Press **F5** (*Debug → Start Debugging*) to launch.

---

## Controls & Gameplay

| Screen | Input | Action |
| :--- | :--- | :--- |
| **Startup** | Click / `Enter` / `Space` | Continue to Main Menu |
| **Main Menu** | Mouse click or `↑` / `↓` + `Enter` | Select **Start Campaign**, **Instructions**, or **Exit** |
| **Campaign Map** | Click stop · `↑` / `↓` · `Esc` | Start mission · Scroll map · Return to Main Menu |
| **Mission Popup** | `Enter` / `Space` / **OK** | Dismiss mission briefing and begin |
| **Level Screen** | Click vertex or edge | Execute algorithm move (relax, accept/reject, build path, mark cut) |
| **Level Controls** | **STEP** / **RUN** / **RESTART** / **BACK** | Advance 1 step (no penalty) · Auto-solve (caps at 1 star) · Reset · Return to Map |
| **Result Screen** | **RETRY** / **BACK TO MAP** / **NEXT LEVEL** | Replay mission, return to map, or advance |

### Heat, Stars & Visual Legend
- **Heat** increases on wrong decisions (and by edge cost during Level 2.1's drive phase). Reaching the heat cap fails the mission.
- **Star Rating:** **3★** = 0 mistakes · **2★** = 1 mistake · **1★** = 2+ mistakes or **RUN** used · **0★** = failed. Progress saves automatically to `campaign_progress.txt`.
- **State Colours** *(paired with text tags for accessibility)*:
  `Grey` Unvisited · `Gold` Current / Active · `Blue` Frontier / Candidate · `Teal` Settled / Visited · `Green` Accepted (Path / MST) · `Red` Rejected / Mistake

---

## Running Unit Tests (No SFML Needed)

All standalone tests compile with `g++` (C++17) against `src/core`, `src/engine`, and `src/levels`.

### Quick Run (PowerShell — Windows)
From the repository root:
```powershell
powershell -ExecutionPolicy Bypass -File .\tests\run_tests.ps1
```

### Manual Compilation (`g++`)
```bash
CORE="src/core/Graph.cpp src/core/MinHeap.cpp src/core/StepLog.cpp src/core/GraphAlgorithms.cpp src/engine/JsonReader.cpp src/engine/LevelManager.cpp src/engine/ScoreManager.cpp src/engine/Validator.cpp src/levels/Level1_1.cpp"

g++ -std=c++17 -Isrc $CORE tests/Level11Test.cpp -o tests/bin/Level11Test
g++ -std=c++17 -Isrc $CORE src/levels/Level1_2.cpp tests/Level12Test.cpp -o tests/bin/Level12Test
g++ -std=c++17 -Isrc $CORE src/levels/Level2_1.cpp tests/Level21Test.cpp -o tests/bin/Level21Test
g++ -std=c++17 -Isrc $CORE src/levels/Level2_2.cpp tests/Level22Test.cpp -o tests/bin/Level22Test
g++ -std=c++17 -Isrc $CORE src/levels/Level5_1.cpp tests/Level51Test.cpp -o tests/bin/Level51Test
g++ -std=c++17 -Isrc $CORE src/levels/Level5_2.cpp tests/Level52Test.cpp -o tests/bin/Level52Test
```

Each test binary outputs `[PASS]` / `[FAIL]` lines and a final summary (run from the repo root so it can access `levels/`).

---

## Documentation

Additional guides, reports, and QA checklists live in [`docs/`](docs/) and [`tests/checklists/`](tests/checklists/):

- [Developer User Manual & Code Walkthrough](docs/USER_MANUAL.md)
- [Project Report (PDF)](docs/DS_deliverable2_Project_Report.pdf)
- [Test Report (PDF)](docs/DS_Deliverable2_Test_Report.pdf)
- [Complete Walkthrough (PDF)](docs/Vault_Heist_II_Complete_Walkthrough.pdf)

---

## Known Limitations
- Playable maps are limited to the 10 built-in campaign JSON levels (plus trap rounds); there is no in-game graph editor or zoom/pan canvas.
- Edmonds–Karp uses an adjacency matrix for residual capacities, which is fast and readable for campaign-sized graphs but $O(V^2)$ in memory for very large sparse graphs.
- Preconfigured for Windows x64 with Visual Studio and SFML 2.6.2; Linux/macOS builds require linking against a local SFML 2.x installation.
