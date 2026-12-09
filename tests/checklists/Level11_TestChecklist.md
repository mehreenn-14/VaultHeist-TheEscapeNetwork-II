# Level 1.1 ("Map the City") — Test Checklist

Compiled and executed with `g++ -std=c++17 -Wall -Wextra JsonReader.cpp Graph.cpp LevelManager.cpp Validator.cpp level1_1.cpp Level11Test.cpp -o Level11Test.exe` (0 warnings, **42 / 42 checks passing**). Full SFML application compiled and linked cleanly with MSVC (`cl /W3 /std:c++20`, 0 warnings).

| test | input | expected output | actual output |
| :--- | :--- | :--- | :--- |
| Load Level 1.1 JSON | `levels/level_1_1.json` via `LevelManager::loadLevel` | Returns non-null `LevelData*` with 7 vertices (`Vault District`..`Airfield`), 9 undirected edges, 7 questions, `maxHeat = 3` | PASS — Loaded 7 vertices, 9 edges, 7 questions, `maxHeat = 3`, vertex 0 = `Vault District`, vertex 6 = `Airfield` |
| Representation agreement | 7-vertex, 9-edge graph from `level_1_1.json` | `Validator::representationsAgree` returns `true`; matrix, adjacency list, and edge list match for all 49 vertex pairs | PASS — `representationsAgree` returned `true`; all three representations printed and verified |
| Level validation at load | Loaded `LevelData*` for `level_1_1.json` | `Validator::validateLevel` returns `true` (all 7 questions match graph-recomputed answers) | PASS — `validateLevel` returned `true` |
| Tampered JSON validation | Copy of `LevelData` with Q1 `expectedNumber = 99` | `Validator::validateLevel` prints failure reason with `endl` and returns `false` | PASS — Printed `Validation failed: Question 1 expected answer does not match the graph.` and returned `false` |
| Vertex with degree 0 | 3-vertex graph where vertex 0 has no incident edges | `degreeOf(g, 0) == 0`, `neighboursOf(g, 0)` returns count `0` and `nullptr`, empty neighbour set accepted | PASS — `degreeOf == 0`, `neighboursOf` returned `0 / nullptr`, degree-0 and empty-neighbour checks passed |
| Vertex with degree 1 | Vertex 6 (`Airfield`) in `level_1_1.json` and vertex 1 in 3-vertex graph | `degreeOf == 1`, `neighboursOf(6)` returns `[5]` | PASS — `degreeOf(6) == 1`, `neighboursOf(6)` returned `[5]` |
| Matrix cell with no edge | `matrix[0][6]` (`Vault District` to `Airfield`) and `matrix[0][1]` in small graph | Cell equals `0` and matrix question expects `0` | PASS — `matrix[0][6] == 0` and `matrix[0][1] == 0` |
| Matrix cell with edge | `matrix[1][5]` (`Harbour` to `Tunnel Gate`) | Cell equals `1` and matrix question expects `1` | PASS — `matrix[1][5] == 1` |
| Missing JSON file | `levels/does_not_exist.json` | Prints error with `endl`, returns `nullptr`, does not crash | PASS — Printed `JsonReader error: could not open file levels/does_not_exist.json`, returned `nullptr` |
| Malformed JSON file | Truncated JSON file with unclosed `{` and `[` | Prints error with `endl`, returns `nullptr`, does not crash | PASS — Printed `JsonReader error: malformed JSON structure...`, returned `nullptr` |
| Order-independent neighbours | `toggleVertex(2)`, `toggleVertex(5)`, `toggleVertex(5)` (deselect), `toggleVertex(1)` on Q3 (`Vault District`) | `submit()` returns `ANSWER_CORRECT` | PASS — Returned `ANSWER_CORRECT` |
| Scoring — 0 mistakes | Solve all 7 questions with 0 wrong submits | `STATUS_WON`, `getStars() == 3` | PASS — `STATUS_WON`, 3 stars |
| Scoring — 1 mistake | 1 wrong submit then solve all 7 questions | `STATUS_WON`, `mistakes == 1`, `getStars() == 2` | PASS — `STATUS_WON`, 2 stars |
| Scoring — 2 mistakes | 2 wrong submits then solve all 7 questions | `STATUS_WON`, `mistakes == 2`, `getStars() == 1` | PASS — `STATUS_WON`, 1 star |
| Heat exhaustion / loss | 3 wrong submits (`heat == maxHeat == 3`) | `STATUS_LOST`, `getStars() == 0` | PASS — `STATUS_LOST`, 0 stars |
| Rule of Three deep copy | `Graph copyGraph(smallGraph)` and `assignedGraph = smallGraph` | Independent deep copies with matching representations and no double-free | PASS — Both copy constructor and `operator=` verified cleanly |
