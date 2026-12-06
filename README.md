# Vault Heist: The Escape Network

A small game where you learn graph algorithms by playing them.
You escaped the vault, but the city alarm is blaring. Districts are **vertices**, streets are **edges**, and you must reach the **Airfield** by clearing 10 missions across 5 acts.

Course: Design and Analysis of Algorithms (Deliverable 02)
Team members: *<Mehreen Mahmud – 24I-3122>*, *<Minaal Mohsin – 25I-3054>*

---

## 1. What is inside the game

| Act | Level | Mission | Algorithm |
|-----|-------|---------|-----------|
| 1 | 1.1 | Map the City | Adjacency list, adjacency matrix, edge list |
| 1 | 1.2 | Scout the Districts | BFS, DFS, connected components, cycle detection |
| 2 | 2.1 | Fastest Escape | Dijkstra (binary min-heap) |
| 2 | 2.2 | Toll Trap | Bellman–Ford (negative edges and negative cycles) |
| 3 | 3.1 | Build the Tunnel | Kruskal + Union-Find |
| 3 | 3.2 | Power the District | Prim (binary min-heap) |
| 4 | 4.1 | Schedule the Heist | Kahn's topological sort |
| 4 | 4.2 | Crew Assignment | Bipartite check (BFS two-colouring) |
| 5 | 5.1 | Find the Weak Point | Bridges and articulation points (low-link) |
| 5 | 5.2 | Escape Capacity | Edmonds–Karp maximum flow + min-cut |

---

## 2. Setup instructions

The game is written in **C++** and uses the **SFML 2.1.6** library for graphics, text and sound.
It was built and tested with **Visual Studio (Windows, x64)**.

### What you need
- Windows with **Visual Studio 2019 or 2022** (Desktop development with C++)
- **SFML 2.5 or newer (2.x, 64-bit)** – download from <https://www.sfml-dev.org/download.php> (pick the one that matches your Visual Studio version)

### Build steps (Visual Studio)
1. Open Visual Studio and create a new **Empty C++ Project**.
2. Add every `.cpp` and `.h` file from this folder to the project.
   **Do not add** the test files: `Level11Test.cpp`, `Level12Test.cpp`, `Level21Test.cpp`, `Level22Test.cpp`, `Level34Test.cpp`, `Level51Test.cpp`, `Level52Test.cpp` (each has its own `main()`).
3. Open **Project → Properties** (set Configuration = *All Configurations*, Platform = *x64*) and set:
   - **C/C++ → General → Additional Include Directories**: `<SFML folder>\include`
   - **Linker → General → Additional Library Directories**: `<SFML folder>\lib`
   - **Linker → Input → Additional Dependencies**
     - Debug: `sfml-graphics-d.lib; sfml-window-d.lib; sfml-system-d.lib; sfml-audio-d.lib`
     - Release: `sfml-graphics.lib; sfml-window.lib; sfml-system.lib; sfml-audio.lib`
4. Copy the SFML `.dll` files (from `<SFML folder>\bin`) next to the built `.exe`
   (Debug uses the `-d` DLLs).
5. Make sure the **working directory** is the project folder, so the game can find `assets/`, `levels/` and `campaign_progress.txt` (in Visual Studio this is the default for *Debug → Start*).

---

## 3. Run instructions

1. Press **F5** (or *Debug → Start Debugging*) in Visual Studio, or double-click the built `.exe` after placing it in the project folder.
2. The game opens in a window. On the startup screen, click or press **Enter / Space** to reach the **Main Menu**.
3. Choose **START CAMPAIGN**, then click a level on the **Campaign Map** (all ten levels are open from the start; each shows AVAILABLE or COMPLETED).

> The folders `assets/` (fonts, images, sound) and `levels/` (the ten graphs as JSON) must stay in the same folder as the game, or the levels will not load.

---

## 4. Controls

| Where | Control | What it does |
|-------|---------|--------------|
| Main Menu | Mouse click, or **↑ / ↓** then **Enter / Space** | Choose **START CAMPAIGN**, **INSTRUCTIONS** or **EXIT** |
| Instructions popup | Click anywhere or **Esc** | Close the "How to play" popup |
| Campaign Map | Mouse click on a level | Start that level |
| Campaign Map | **↑ / ↓** keys | Scroll the map |
| Campaign Map | **Esc** | Go back to the menu |
| Level popup | **Enter / Space** or the OK button | Close the mission instructions and start |
| Level screen | **Click a vertex or edge** | Make your move (pick next vertex, choose an edge, mark a weak point, build a path, etc.) |
| Level screen | **RUN** | Runs the algorithm to the end for you. *Using RUN limits that level to 1 star.* |
| Level screen | **STEP** | Shows the next algorithm step (no penalty) |
| Level screen | **RESTART** | Puts the level back to its starting state |
| Level screen | **BACK** or **Esc** | Return to the Campaign Map |
| Some levels | **SUBMIT**, **ACCEPT / REJECT**, **RELAX**, **YES / NO**, **SUBMIT TEAMS / NOT BIPARTITE** | Answer buttons for that mission |
| Startup screen | Click, or **Enter / Space** | Continue to the Main Menu |
| Result screen | **RETRY**, **BACK TO MAP**, **NEXT LEVEL** | Play again, go back, or move on (NEXT LEVEL shows "LOCKED" when it is not available) |

(RUN/STEP show "N/A" on levels where they do not apply, for example the quiz in Level 1.1.)

### Heat and stars
- **Heat** goes up when you make a wrong choice. If it reaches the level's limit, you lose and can retry.
- In the route level (2.1), travelling along a street also adds heat equal to its cost. The limit there is `ceil(1.5 × best route cost) + 2`.
- **3 stars** = correct with no mistakes. **2 stars** = one mistake. **1 star** = finished with more mistakes, or you used RUN. **0 stars** = lost.
- Your best stars are saved automatically in `campaign_progress.txt`. Delete that file to start with fresh progress.

### Colour guide
Each state also has a text label or shape, so you never rely on colour alone.

| Look | Meaning |
|------|---------|
| Grey | Not visited / not used |
| Gold | Current vertex or edge |
| Blue | Frontier / candidate |
| Teal | Already visited / processed |
| Green | Accepted (final path, MST edge) |
| Red | Rejected / wrong choice |

---

## 5. Project structure

```
VaultHeist-TheEscapeNetwork-II/
├── main.cpp                  Starts the window and switches between screens
├── assets/                   fonts/, backgrounds/, audio/
├── levels/                   level_1_1.json … level_5_2.json (+ *_trap.json second rounds)
├── campaign_progress.txt     Saved stars (auto-updated)
│
├── ── Graph and algorithms (no graphics code) ──
├── Graph.h / .cpp            Vertices, edges, adjacency list, matrix
├── GraphAlgorithms.h / .cpp  BFS, DFS, components, cycles, Dijkstra, Bellman–Ford,
│                             bridges/articulation points, Edmonds–Karp
├── MinHeap.h / .cpp          Our own binary min-heap (Dijkstra, Prim)
├── kruskalandunionfind.*     Kruskal + Union-Find + merge sort
├── prim.h / .cpp             Prim's algorithm
├── kahns_algorithm.*         Kahn's topological sort
├── Bipartite_check.*         BFS two-colouring
├── StepLog.h / .cpp          Records algorithm steps for the state panel
├── Results.h                 Result structures (MST, topo order, colours, cut, flow)
│
├── ── Game logic ──
├── LevelManager.*            Loads the JSON levels
├── JsonReader.*              Small JSON reader
├── Validator.*               Checks results independently of the GUI
├── ScoreManager.*            Heat, mistakes, stars, saved progress
├── level1_1.* Level1_2.*     Level 1.1 and 1.2 logic
├── Level2_1.* Level2_2.*     Level 2.1 and 2.2 logic
├── LevelGames.*              Levels 3.1, 3.2, 4.1, 4.2 (Kruskal, Prim, Kahn, Bipartite games)
├── Level5_1.* Level5_2.*     Level 5.1 and 5.2 logic
│
├── ── Screens and drawing (SFML) ──
├── StartupScreen.*  MainMenuScreen.*  CampaignScreen.*  LevelScreen.*  ResultView.*
├── GraphRenderer.*  RepresentationViewer.*  QuestionBox.*
│
└── ── Tests ──
    Level11Test.cpp, Level12Test.cpp, Level21Test.cpp, Level22Test.cpp,
    Level34Test.cpp, Level51Test.cpp, Level52Test.cpp, Level*_TestChecklist.md
```

**Design idea:** the algorithm files never draw anything. They return results and a list of steps, and the screens only display them. This is why every algorithm can be tested on its own.

---

## 6. Running the tests (no SFML needed)

The tests only use the algorithm and game-logic files, so they compile with plain `g++` (C++17).
Run these commands from the project folder (they need the `levels/` folder):

```bash
CORE="JsonReader.cpp Graph.cpp MinHeap.cpp GraphAlgorithms.cpp LevelManager.cpp ScoreManager.cpp Validator.cpp StepLog.cpp kruskalandunionfind.cpp prim.cpp kahns_algorithm.cpp Bipartite_check.cpp level1_1.cpp"

g++ -std=c++17 $CORE Level11Test.cpp -o Level11Test
g++ -std=c++17 $CORE Level1_2.cpp Level12Test.cpp -o Level12Test
g++ -std=c++17 $CORE Level2_1.cpp Level21Test.cpp -o Level21Test
g++ -std=c++17 $CORE Level2_2.cpp Level22Test.cpp -o Level22Test
g++ -std=c++17 $CORE LevelGames.cpp Level34Test.cpp -o Level34Test
g++ -std=c++17 $CORE Level5_1.cpp Level51Test.cpp -o Level51Test
g++ -std=c++17 $CORE Level5_2.cpp Level52Test.cpp -o Level52Test
```

Then run each program (for example `./Level21Test`). Each one prints `[PASS]` / `[FAIL]` lines and a summary. The full results are in **Test_Report.docx**.

---

## 7. Known limitations
- Only the ten fixed campaign graphs are playable (no graph editor, zoom or pan).
- Edmonds–Karp uses an adjacency matrix, which is fine for our small graphs but slower than a list version on big ones.
- Built and tested on Windows with Visual Studio; other systems would need their own SFML setup.
