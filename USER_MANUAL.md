# Vault Heist II — Developer User Manual & Code Walkthrough

Welcome to the developer manual for **Vault Heist: The Escape Network (`Vault-Heist-II`)**.
This guide walks through **every single file in the project**, one by one, in plain and simple English—showing real code snippets from the codebase and explaining *what each block does*, *why it is written that way*, and *how it connects to the rest of the game*.

---

## Table of Contents

1. [Project Architecture & Coding Patterns](#1-project-architecture--coding-patterns)
2. [Core Data Structures](#2-core-data-structures)
   - [`Graph.h` & `Graph.cpp`](#graphh--graphcpp)
   - [`MinHeap.h` & `MinHeap.cpp`](#minheaph--minheapcpp)
   - [`Results.h`, `StepLog.h/.cpp` & `min_heap.h/.cpp`](#resultsh-steploghcpp--min_heaphcpp)
3. [Graph Algorithms](#3-graph-algorithms)
   - [`GraphAlgorithms.h` & `GraphAlgorithms.cpp`](#graphalgorithmsh--graphalgorithmscpp)
   - [Act 3 & 4 Algorithms (`kruskalandunionfind`, `prim`, `kahns_algorithm`, `Bipartite_check`)](#act-3--4-algorithms-kruskalandunionfind-prim-kahns_algorithm-bipartite_check)
4. [Data Loading, Validation & Scoring](#4-data-loading-validation--scoring)
   - [`JsonReader.h` & `JsonReader.cpp`](#jsonreaderh--jsonreadercpp)
   - [`LevelManager.h` & `LevelManager.cpp`](#levelmanagerh--levelmanagercpp)
   - [`Validator.h` & `Validator.cpp`](#validatorh--validatorcpp)
   - [`ScoreManager.h` & `ScoreManager.cpp`](#scoremanagerh--scoremanagercpp)
5. [Level Gameplay Logic (Acts 1–5)](#5-level-gameplay-logic-acts-1-2--5)
   - [`level1_1.h` & `level1_1.cpp`](#level1_1h--level1_1cpp)
   - [`Level1_2.h` & `Level1_2.cpp`](#level1_2h--level1_2cpp)
   - [`Level2_1.h` & `Level2_1.cpp`](#level2_1h--level2_1cpp)
   - [`Level2_2.h` & `Level2_2.cpp`](#level2_2h--level2_2cpp)
   - [`LevelGames.h` & `LevelGames.cpp` (Act 3 & 4: Levels 3.1, 3.2, 4.1, 4.2)](#levelgamesh--levelgamescpp-act-3--4-levels-31-32-41-42)
   - [`Level5_1.h` & `Level5_1.cpp`](#level5_1h--level5_1cpp)
   - [`Level5_2.h` & `Level5_2.cpp`](#level5_2h--level5_2cpp)
6. [GUI Components & Screens](#6-gui-components--screens)
   - [`StartupScreen.h` & `StartupScreen.cpp`](#startupscreenh--startupscreencpp)
   - [`MainMenuScreen.h` & `MainMenuScreen.cpp`](#mainmenuscreenh--mainmenuscreencpp)
   - [`CampaignScreen.h` & `CampaignScreen.cpp`](#campaignscreenh--campaignscreencpp)
   - [`GraphRenderer.h` & `GraphRenderer.cpp`](#graphrendererh--graphrenderercpp)
   - [`RepresentationViewer.h` & `RepresentationViewer.cpp`](#representationviewerh--representationviewercpp)
   - [`QuestionBox.h` & `QuestionBox.cpp`](#questionboxh--questionboxcpp)
   - [`ResultView.h` & `ResultView.cpp`](#resultviewh--resultviewcpp)
   - [`LevelScreen.h` & `LevelScreen.cpp`](#levelscreenh--levelscreencpp)
7. [Main Game Loop & Audio (`main.cpp`)](#7-main-game-loop--audio-maincpp)
8. [Levels JSON, Assets & Unit Tests](#8-levels-json-assets--unit-tests)

---

## 1. Project Architecture & Coding Patterns

### High-Level Flow
The game is a C++20 / SFML 2.6.2 desktop game built around **4 screens** managed in `main.cpp`:

```
StartupScreen (loading bar + title)
       |
       v
MainMenuScreen (Start Campaign / Instructions / Exit)
       |
       v
CampaignScreen (scrollable city map with 10 stops & saved stars)
       |
       v
LevelScreen (hosts all 10 playable levels + instruction popup + ResultView)
```

### Key Coding Conventions Used Everywhere
Before diving into individual files, notice four consistent patterns across the whole codebase:

1. **Manual Dynamic Memory + Rule of Three:**
   Instead of `std::vector`, classes manage raw dynamic arrays (`new[]` / `delete[]`). Every class that owns pointers implements:
   - `initializeEmpty()` — sets all pointers to `nullptr` and counts to `0` before doing anything else.
   - `clearMemory()` / `clearArrays()` / `clear()` — frees every dynamic array and resets pointers to `nullptr`.
   - `copyFrom(const T& other)` — performs a deep copy so two objects never accidentally share the same heap pointer.
   - Copy constructor, `operator=`, and destructor `~T()`.
2. **Plain `const int` Constants:**
   Status codes, screen IDs, phase IDs, and action codes use `const int` (for example `STATUS_PLAYING = 0`, `STATUS_WON = 1`, `STATUS_LOST = 2`) instead of `enum`.
3. **Header Guards:**
   Headers use `#pragma once` (no `#ifdef` / `#ifndef` / `#endif` blocks anywhere in the project).
4. **Separation of Logic and GUI:**
   Each level's rules live in its own pure C++ logic class (`Level1_1` through `Level5_2`) with **zero SFML includes**. That means all level logic can be tested from the console (`Level11Test.cpp`..`Level52Test.cpp`) independently of the graphics window.

---

## 2. Core Data Structures

### `Graph.h` & `Graph.cpp`

**Purpose:** Stores the city map graph in **three synchronized representations at the same time**:
1. **Edge list** (`edges[]`) — flat array of every street.
2. **Adjacency list** (`adjList[v][]` + parallel `adjEdge[v][]`) — each district's direct neighbours and which edge index connects them.
3. **Adjacency matrix** (`matrix[r][c]`) — a `V x V` grid storing `1` if an edge exists from `r` to `c`, else `0`.

#### Data Structs (`Graph.h`)
```cpp
struct Vertex
{
    float x;       // normalized horizontal position on screen (0.0 to 1.0)
    float y;       // normalized vertical position on screen (0.0 to 1.0)
    int id;        // vertex index (0 .. V-1)
    string label;  // district name, e.g. "Vault District"
};

struct Edge
{
    int id;        // edge index (0 .. E-1)
    int weight;    // travel cost / toll (can be negative in Level 2.2)
    int capacity;  // max flow capacity (used in Level 5.2)
    bool directed; // true = one-way street, false = two-way street
    int from;      // start vertex ID
    int to;        // end vertex ID
};
```
- `x` and `y` are stored as fractions (`0.0` to `1.0`) instead of fixed pixels so the graph scales automatically to any monitor size.

#### Allocating All 3 Representations (`Graph.cpp`)
```cpp
// allocate vertex, edge, adj list, and matrix arrays
void Graph::allocateStorage(int V, int E)
{
    if (V <= 0) return;

    vCount = V;
    eCount = 0;
    eCapacity = (E > 0) ? E : 1;

    vertices = new Vertex[vCount];
    edges = new Edge[eCapacity];
    adjList = new int*[vCount];
    adjEdge = new int*[vCount];
    matrix = new int*[vCount];
    adjCount = new int[vCount];
    adjCapacity = new int[vCount];

    for (int i = 0; i < vCount; i++)
    {
        vertices[i] = Vertex(0.0f, 0.0f, i, "");
        adjCount[i] = 0;
        adjCapacity[i] = 2;
        adjList[i] = new int[adjCapacity[i]];
        adjEdge[i] = new int[adjCapacity[i]];

        matrix[i] = new int[vCount];
        for (int j = 0; j < vCount; j++)
            matrix[i][j] = 0;
    }
}
```
- Each vertex starts with a small neighbour array of capacity `2` (`adjList[i]` and `adjEdge[i]`), which doubles automatically as more edges are added.
- `adjEdge[v][k]` stores the **edge index** corresponding to neighbour `adjList[v][k]`. This lets Dijkstra, Tarjan, and the renderer jump straight from a neighbour entry to the exact `Edge` struct in `O(1)` time.

#### Growing the Adjacency List & Adding Edges (`Graph.cpp`)
```cpp
// add neighbour to adj list without duplicates
void Graph::addToAdjList(int v, int neighbour, int edgeIndex)
{
    if (v < 0 || v >= vCount || neighbour < 0 || neighbour >= vCount) return;

    if (adjCount[v] >= adjCapacity[v])
    {
        int newCap = adjCapacity[v] * 2;
        int* grownList = new int[newCap];
        int* grownEdge = new int[newCap];
        for (int i = 0; i < adjCount[v]; i++)
        {
            grownList[i] = adjList[v][i];
            grownEdge[i] = adjEdge[v][i];
        }
        delete[] adjList[v];
        delete[] adjEdge[v];
        adjList[v] = grownList;
        adjEdge[v] = grownEdge;
        adjCapacity[v] = newCap;
    }

    adjList[v][adjCount[v]] = neighbour;
    adjEdge[v][adjCount[v]] = edgeIndex;
    adjCount[v]++;
}
```
```cpp
// store edge in list, matrix, and adj list
void Graph::addEdge(int f, int t, int w, int c, bool d)
{
    ...
    int edgeIdx = eCount;
    edges[edgeIdx] = Edge(edgeIdx, w, c, d, f, t);
    eCount++;

    matrix[f][t] = 1;
    addToAdjList(f, t, edgeIdx);

    if (!d && f != t)
    {
        matrix[t][f] = 1;
        addToAdjList(t, f, edgeIdx);
    }
}
```
- If `d == false` (undirected street), `addEdge` writes both `(f -> t)` and `(t -> f)` into `matrix` and `adjList`, while storing the single `Edge` object once in `edges[]`.
- Notice all getters (`getVertex`, `getEdge`, `getNeighbour`, `getMatrixCell`, etc.) check array bounds first and safely return `-1`, `0`, or an empty struct if out of range.

---

### `MinHeap.h` & `MinHeap.cpp`

**Purpose:** A binary min-heap priority queue used by Dijkstra's algorithm (`GraphAlgorithms::dijkstra`) to extract the vertex with the smallest tentative distance in `O(log V)` time.

#### Internal Layout
Instead of an array of pairs, `MinHeap` keeps two parallel arrays:
- `heapKey[i]` — priority value (distance).
- `heapVertex[i]` — vertex ID paired with `heapKey[i]`.
- For any index `i`, its parent is `(i - 1) / 2`, left child is `2 * i + 1`, and right child is `2 * i + 2`.

#### Core Operations (`MinHeap.cpp`)
```cpp
// add at end and bubble up
void MinHeap::push(int newVertex, int newKey)
{
    if (count >= capacity) grow();

    int i = count;
    heapVertex[i] = newVertex;
    heapKey[i] = newKey;
    count++;

    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (heapKey[parent] > heapKey[i])
        {
            swapEntries(parent, i);
            i = parent;
        }
        else break;
    }
}
```
```cpp
// remove smallest root and fix heap
bool MinHeap::popMin(int& outVertex, int& outKey)
{
    if (count <= 0) return false;

    outVertex = heapVertex[0];
    outKey = heapKey[0];

    count--;
    if (count > 0)
    {
        heapVertex[0] = heapVertex[count];
        heapKey[0] = heapKey[count];
        heapify(count, 0);
    }
    return true;
}
```
- **`push`**: appends at the end, then bubbles upward swapping with its parent whenever the child's key is smaller.
- **`popMin`**: returns index `0` (always the minimum), moves the last element into index `0`, shrinks `count`, and calls `heapify(count, 0)` to sift the root down until the smaller child is above the larger one.
- **`grow`**: doubles capacity (`4 -> 8 -> 16...`) when full.

---

## 3. Graph Algorithms

### `GraphAlgorithms.h` & `GraphAlgorithms.cpp`

**Purpose:** Holds all reference graph algorithms used both to validate JSON levels and to power gameplay hints, step-by-step playback, and result reviews. Also defines two result container classes: `CutResult` (for Level 5.1) and `FlowResult` (for Level 5.2), plus `INF = 1000000000`.

#### 1. Breadth-First Search (`bfs`)
```cpp
// standard BFS from start using a queue
void GraphAlgorithms::bfs(Graph* graph, int start, int*& order, int& orderCount, int*& parent) const
{
    ...
    int* queue = new int[vertices];
    int front = 0, rear = 0;

    queue[rear++] = start;
    visited[start] = true;

    // visit neighbours level by level
    while (front < rear)
    {
        int current = queue[front++];
        order[orderCount++] = current;

        int deg = graph->getNeighbourCount(current);
        for (int i = 0; i < deg; i++)
        {
            int neighbor = graph->getNeighbour(current, i);
            if (!visited[neighbor])
            {
                queue[rear++] = neighbor;
                visited[neighbor] = true;
                parent[neighbor] = current;
            }
        }
    }
    delete[] visited;
    delete[] queue;
}
```
- Uses a manual array queue (`front` reads, `rear` writes).
- Marks `visited[neighbor] = true` **when enqueuing** (not when dequeuing) so no vertex is queued twice.
- Allocates `order` and `parent` for the caller (the caller deletes them with `delete[]`). Runs in `O(V + E)`.

#### 2. Depth-First Search (`dfs` & `startDfs`)
```cpp
// recursive DFS going deep first
void GraphAlgorithms::dfs(Graph* graph, int current, bool* visited, int* order, int& orderCount, int* parent, int parentVertex) const
{
    visited[current] = true;
    parent[current] = parentVertex;
    order[orderCount++] = current;

    int degree = graph->getNeighbourCount(current);
    for (int i = 0; i < degree; i++)
    {
        int adjVertex = graph->getNeighbour(current, i);
        if (!visited[adjVertex])
            dfs(graph, adjVertex, visited, order, orderCount, parent, current);
    }
}
```
- `startDfs` allocates `visited`, `order`, and `parent`, calls `dfs(..., -1)`, and frees `visited`.
- Visits neighbours in exact adjacency-list order so the player's DFS trace in Level 1.2 matches the reference deterministically.

#### 3. Connected Components (`dfsMarkComponent` & `findConnectedComponents`)
```cpp
// count and label each connected component
int GraphAlgorithms::findConnectedComponents(Graph* graph, int*& componentId) const
{
    ...
    int componentCount = 0;
    for (int i = 0; i < vertices; i++)
    {
        if (!visited[i])
        {
            dfsMarkComponent(graph, i, visited, componentId, componentCount);
            componentCount++;
        }
    }
    delete[] visited;
    return componentCount;
}
```
- Loops over every vertex `0..V-1`. Whenever it hits an unvisited vertex, it flood-fills that whole component with `componentCount` and increments `componentCount`.

#### 4. Undirected Cycle Detection (`dfsHasCycle` & `hasCycle`)
```cpp
// check if we hit a visited node that isnt our parent
bool GraphAlgorithms::dfsHasCycle(Graph* graph, int current, bool* visited, int parentVertex) const
{
    visited[current] = true;
    int degree = graph->getNeighbourCount(current);
    for (int i = 0; i < degree; i++)
    {
        int adjVertex = graph->getNeighbour(current, i);
        if (!visited[adjVertex])
        {
            if (dfsHasCycle(graph, adjVertex, visited, current)) return true;
        }
        else if (adjVertex != parentVertex)
        {
            return true;
        }
    }
    return false;
}
```
- In an undirected graph, seeing an already-visited neighbour that is **not** our direct parent means there is another path back to it—so a cycle exists.
- `hasCycle` calls `dfsHasCycle` on every unvisited vertex so cycles in disconnected components are also caught.

#### 5. Dijkstra's Shortest Path (`dijkstra`)
```cpp
// shortest paths with min-heap, non-negative weights only
bool GraphAlgorithms::dijkstra(Graph* graph, int source, int* dist, int* previous) const
{
    ...
    // stop if any edge has a negative weight
    for (int i = 0; i < E; i++)
        if (graph->getEdge(i).weight < 0) return false;
    ...
    MinHeap pq;
    pq.push(source, 0);

    while (!pq.isEmpty())
    {
        int u = -1, uDist = INF;
        pq.popMin(u, uDist);

        // skip if this node is already finalized
        if (settled[u]) continue;
        settled[u] = true;

        // try to improve distance to each neighbour
        int outCount = graph->getOutCount(u);
        for (int i = 0; i < outCount; i++)
        {
            int v = graph->getOutNeighbour(u, i);
            int w = graph->getEdge(graph->getOutEdgeIndex(u, i)).weight;
            int alt = dist[u] + w;
            if (alt < dist[v])
            {
                dist[v] = alt;
                previous[v] = u;
                pq.push(v, dist[v]);
            }
        }
    }
    ...
}
```
- Uses **lazy deletion**: instead of writing a `decreaseKey` operation on the heap, it simply pushes `(v, newDist)` again and skips stale copies with `if (settled[u]) continue;`. Total time: `O((V + E) log V)`.

#### 6. Bellman-Ford & Negative Cycle Check (`bellmanFord`)
```cpp
// relax every edge V-1 times
for (int i = 1; i <= V - 1; i++)
{
    for (int eIdx = 0; eIdx < E; eIdx++)
    {
        Edge e = graph->getEdge(eIdx);
        if (dist[e.from] != INF && dist[e.from] + e.weight < dist[e.to])
        {
            dist[e.to] = dist[e.from] + e.weight;
            previous[e.to] = e.from;
        }
        if (!e.directed && dist[e.to] != INF && dist[e.to] + e.weight < dist[e.from])
        {
            dist[e.from] = dist[e.to] + e.weight;
            previous[e.from] = e.to;
        }
    }
}

// extra pass to catch negative cycles
for (int eIdx = 0; eIdx < E; eIdx++)
{
    Edge e = graph->getEdge(eIdx);
    if (dist[e.from] != INF && dist[e.from] + e.weight < dist[e.to]) return true;
    if (!e.directed && dist[e.to] != INF && dist[e.to] + e.weight < dist[e.from]) return true;
}
return false;
```
- Any simple shortest path has at most `V - 1` edges, so `V - 1` passes guarantee convergence when no negative cycle exists.
- Returns `true` if a reachable negative cycle is detected on the extra pass, `false` otherwise.

#### 7. Bridges & Cut Vertices (`CutResult`, `visitLowLink`, `findCutPoints`)
```cpp
// DFS for bridges and cut vertices using disc and low times
void GraphAlgorithms::visitLowLink(Graph* graph, int u, int parentVertex, CutResult& result) const
{
    result.disc[u] = result.low[u] = result.timer++;
    result.addEvent(EVENT_DISCOVER, u);
    int children = 0;

    for (int i = 0; i < graph->getNeighbourCount(u); i++)
    {
        int v = graph->getNeighbour(u, i);
        int e = graph->getOutEdgeIndex(u, i);

        if (v == parentVertex) continue;          // skip edge back to parent

        if (result.disc[v] == -1)                 // tree edge
        {
            children++;
            result.parent[v] = u;
            visitLowLink(graph, v, u, result);
            result.low[u] = minOf(result.low[u], result.low[v]);

            // bridge if child subtree cant reach u or above
            if (result.low[v] > result.disc[u] && e >= 0 && e < result.edgeCount)
                result.isBridge[e] = true;

            // cut vertex if child cant bypass u
            if (parentVertex != -1 && result.low[v] >= result.disc[u])
                result.isCutVertex[u] = true;
        }
        else
        {
            // back-edge found, update low time
            result.low[u] = minOf(result.low[u], result.disc[v]);
        }
    }

    // root is a cut vertex if it has 2 or more children
    if (parentVertex == -1 && children >= 2)
        result.isCutVertex[u] = true;

    result.addEvent(EVENT_FINISH, u);
}
```
- `disc[u]` = when DFS first enters `u`.
- `low[u]` = smallest `disc` reachable from `u`'s subtree using tree edges + at most one back-edge.
- `result.addEvent(EVENT_DISCOVER / EVENT_FINISH, u)` records a timeline of `2 * V` events so Level 5.1 can replay the DFS step-by-step on screen.

#### 8. Edmonds-Karp Maximum Flow & Minimum Cut (`FlowResult`, `edmondsKarp`)
```cpp
while (true)
{
    // BFS for shortest path with remaining capacity
    ...
    if (!visited[sink]) break;

    // find smallest remaining capacity along the path
    int bottleneck = INF;
    for (int v = sink; v != source; v = parent[v])
        bottleneck = minOf(bottleneck, residual[parent[v]][v]);

    // push flow forward and add reverse capacity
    for (int v = sink; v != source; v = parent[v])
    {
        residual[parent[v]][v] -= bottleneck;
        residual[v][parent[v]] += bottleneck;
    }
    flowValue += bottleneck;
}
```
- Repeatedly finds the **fewest-hop** path from `source` to `sink` where `residual[u][v] > 0`.
- Updating `residual[v][u] += bottleneck` creates a reverse edge so later BFS iterations can "undo" and reroute earlier flow if needed.
- When the final BFS can no longer reach `sink`, the set of nodes still `visited[i] == true` is guaranteed by the **Max-Flow Min-Cut Theorem** to be a minimum cut (`result.cutSet[i] = visited[i]`).

---

## 4. Data Loading, Validation & Scoring

### `JsonReader.h` & `JsonReader.cpp`

**Purpose:** A lightweight, zero-dependency JSON parser written from scratch so the project needs no external JSON library.

#### How It Works
- **`load(path)`**: reads the entire file into `string content` and runs `checkBalanced()` to make sure every `{`, `}`, `[`, `]` matches outside quoted strings (handles `\"` escapes too).
- **`findKey(key, startPos, endPos)`**: searches inside `[startPos, endPos)` for `"key"` followed by `:`, while tracking whether it is inside a string value so a word inside a sentence won't be mistaken for a JSON key.
- **`readInt` / `readFloat` / `readBool` / `readString`**: call `findKey`, skip whitespace, and parse the value directly into `outValue`.
- **`getArrayRange(key, ..., begin, end)`**: finds the opening `[` and matching closing `]` of an array (accounting for nested arrays).
- **`readIntArray` / `readStringArray`**: dynamically allocate an array (`new int[count]` or `new string[count]`) containing all elements of a JSON array.
- **`countObjects` & `nextObject`**: track `{` / `}` nesting depth to iterate through objects inside arrays like `"vertices": [ {...}, {...} ]` and `"edges": [ {...}, {...} ]`.

```cpp
// check braces and brackets match outside strings
bool JsonReader::checkBalanced() const
{
    int curly = 0, square = 0;
    bool inString = false;
    for (int i = 0; i < (int)content.length(); i++)
    {
        char ch = content[i];
        if (ch == '"' && (i == 0 || content[i - 1] != '\\')) inString = !inString;
        if (inString) continue;
        if (ch == '{') curly++;
        else if (ch == '}') { curly--; if (curly < 0) return false; }
        else if (ch == '[') square++;
        else if (ch == ']') { square--; if (square < 0) return false; }
    }
    return !inString && curly == 0 && square == 0;
}
```

---

### `LevelManager.h` & `LevelManager.cpp`

**Purpose:** Defines the level data models (`Question` and `LevelData`) and loads JSON files into a ready-to-play `LevelData` object via `LevelManager::loadLevel(path)`.

#### Level Kind Constants (`LevelManager.h`)
| Constant | Value | Used By |
|---|---|---|
| `LEVEL_QUIZ` | `0` | Level 1.1 (Map the City) |
| `LEVEL_TRAVERSAL` | `1` | Level 1.2 (Scout the Districts) |
| `LEVEL_DIJKSTRA` | `2` | Level 2.1 (Fastest Escape) |
| `LEVEL_BELLMAN` | `3` | Level 2.2 (Toll Trap) |
| `LEVEL_CUTPOINTS` | `4` | Level 5.1 (Find the Weak Point) |
| `LEVEL_MAXFLOW` | `5` | Level 5.2 (Escape Capacity) |

#### Inside `LevelManager::loadLevel(path)`
1. Calls `unloadLevel()` to delete any previously loaded `LevelData*`.
2. Uses `JsonReader` to read top-level fields (`id`, `title`, `objective`, `act`, `maxHeat`, `showWeights`).
3. Counts vertex & edge objects, creates `new Graph(vCount, eCount)`, and calls `addVertex` / `addEdge` for each JSON entry.
4. Branches on `kind` (or auto-detects `questions` vs `expectedBfsOrder` for Act 1 files) to populate kind-specific expected arrays (`questions[]`, `expectedBfsOrder[]`, `expectedDist[]`, `expectedBridges[]`, `expectedCutSet[]`, etc.).
5. Stores the result in `currentLevel` and returns it (or deletes and returns `nullptr` if anything is malformed).

---

### `Validator.h` & `Validator.cpp`

**Purpose:** Acts as the **independent referee** for the entire game. Whenever a level JSON is loaded—and whenever a player finishes a level—`Validator` verifies that the graph and algorithm outputs obey mathematical invariants.

#### Major Validation Groups
1. **Graph Consistency (`representationsAgree`):**
   Recomputes adjacency matrix entries from the adjacency list and edge list to prove all 3 `Graph` representations agree 100%.
2. **Level 1.1 Quiz Checking (`checkAnswer`, `matchesExpected`, `getReferenceAnswer`, `getExplanation`):**
   Computes degree, neighbour sets, and matrix cells live from `Graph` and compares against both the player's answer and the JSON's expected value.
3. **Level 1.2 Checks (`validateTraversal`, `validateComponents`, `isEdgeOnCycle`):**
   - `validateTraversal`: verifies no duplicate vertices, exact reachable count, valid parent edges, and `parent[start] == -1`.
   - `isEdgeOnCycle`: runs `markReachableSkippingEdge` (BFS ignoring that edge)—if the endpoints still connect, the edge is on a cycle!
4. **Act 2 Checks (`validateDijkstraResult`, `validateRoute`, `validateBellmanFordResult`, `hasNoDeadEnds`):**
   - `validateDijkstraResult`: checks `dist[source] == 0`, triangle inequality (`dist[u] + w >= dist[v]` for all edges), and parent-edge tightness (`dist[p] + w == dist[v]`).
   - `validateRoute`: walks every step in the player's driven route to verify real edges and exact cost sum.
   - `hasNoDeadEnds`: ensures every district reachable from `source` can still reach `target` (prevents soft-locks in Level 2.1).
5. **Act 5 Checks (`countWithoutVertex`, `countWithoutEdge`, `checkCutPoints`, `cutValue`, `checkMaxFlow`):**
   - `checkCutPoints`: independently removes every single edge and every single vertex one by one (`countWithoutEdge` / `countWithoutVertex`) and verifies Tarjan's `isBridge` / `isCutVertex` matches brute-force disconnection!
   - `checkMaxFlow`: checks `0 <= flow <= capacity` on every edge, flow conservation (`flowIn == flowOut`) at every intermediate vertex, `source` in `cutSet` & `sink` not in `cutSet`, and `maxFlow == cutValue(graph, cutSet)`.
6. **Full Level Gatekeeper (`validateLevel(levelData, errorReason)`):**
   Called by `main.cpp` before starting any level. If a JSON file is corrupted or has wrong expected answers, it populates `errorReason`, causing `LevelScreen::showError` to display the red error box instead of crashing.

---

### `ScoreManager.h` & `ScoreManager.cpp`

**Purpose:** Tracks two things:
1. **Current attempt stats:** `heat`, `maxHeat`, `mistakes`, `helpUsed` (set when the player presses `RUN`).
2. **Campaign-wide progress:** `completed[10]` and `bestStars[10]`, persisted to `campaign_progress.txt`.

#### Star Calculation Rules (`ScoreManager.cpp`)
```cpp
// 3 stars for 0 mistakes, 2 for 1 mistake, 1 otherwise or if RUN used
int ScoreManager::calculateStars(bool levelWon) const
{
    if (!levelWon) return 0;
    if (helpUsed)  return 1;
    if (mistakes == 0) return 3;
    if (mistakes == 1) return 2;
    return 1;
}
```
- **Level 2.1 special rule (`calculateRouteStars`):**
  - 3 stars: `routeCost == optimalCost && mistakes == 0`
  - 2 stars: `routeCost <= 1.25 * optimalCost && mistakes <= 1` (checked using integer math `routeCost * 4 <= optimalCost * 5`)
  - 1 star: won otherwise (or `RUN` used)
  - Heat capacity (`calculateRouteHeatCapacity`): `ceil(1.5 * optimalCost) + 2`.

#### Saving & Loading Stars Across Runs (`ScoreManager.cpp`)
```cpp
// load saved level completions and stars from file
bool ScoreManager::loadProgress(const string& filePath)
{
    ifstream in(filePath);
    if (!in.is_open()) return false;

    int idx = 0, comp = 0, stars = 0;
    while (in >> idx >> comp >> stars)
    {
        if (idx >= 0 && idx < levelCount)
        {
            if (stars < 0) stars = 0;
            if (stars > 3) stars = 3;
            completed[idx] = (comp != 0);
            bestStars[idx] = completed[idx] ? stars : 0;
        }
    }
    return true;
}

// save level completions and best stars to file
bool ScoreManager::saveProgress(const string& filePath) const
{
    ofstream out(filePath);
    if (!out.is_open()) return false;

    for (int i = 0; i < levelCount; i++)
        out << i << " " << (completed[i] ? 1 : 0) << " " << bestStars[i] << "\n";
    return out.good();
}
```
- Each line in `campaign_progress.txt` is `<levelIndex> <0|1> <0..3>`.
- `markLevelCompleted(index, stars)` always keeps the **highest** star count earned (`if (stars > bestStars[index]) bestStars[index] = stars;`), so replaying a level can never lower your best score.


---

## 5. Level Gameplay Logic (Acts 1, 2 & 5)

All 6 gameplay logic classes follow the same clean contract:
- They hold borrowed pointers to `LevelData*` and `ScoreManager*`.
- They expose `start()`, player interaction methods (`submit`, `pickVertex`, `decide`, `pushFlow`, etc.), `step()` (free single-step assist), `run()` (auto-complete phase, usually marking `helpUsed`), and getters for `status` (`STATUS_PLAYING` / `STATUS_WON` / `STATUS_LOST`) and `getStars()`.

---

### `level1_1.h` & `level1_1.cpp`

**Topic:** Graph Representations (Degree, Direct Neighbours, Adjacency Matrix, Complexity Choice).

#### State & Flow
- Tracks `currentQuestion`, `questionSolved[]`, `playerNumber` (for degree/matrix), `playerSelection[]` (for neighbour vertex clicking), and `playerOption` (for multiple-choice).
- `toggleVertex(v)` adds or removes a district from `playerSelection[]` when the player clicks nodes on the map.
- `submit()` calls `Validator::checkAnswer(...)`:
  - **Correct:** marks `questionSolved[currentQuestion] = true`. When all questions are solved, sets `status = STATUS_WON`.
  - **Wrong:** calls `scoreManager->addMistake()`. If `scoreManager->isBudgetExhausted()` (`heat >= maxHeat`), sets `status = STATUS_LOST`.
- `nextQuestion()` advances `currentQuestion` and resets player input fields for the next prompt.

```cpp
// Core submit check in level1_1.cpp
Validator validator;
bool ok = validator.checkAnswer(q, data->getGraph(),
    playerNumber, playerSelection, selectionCount, playerOption);

if (ok)
{
    questionSolved[currentQuestion] = true;
    // win once every question is solved
    ...
    return ANSWER_CORRECT;
}
scoreManager->addMistake();
if (scoreManager->isBudgetExhausted()) status = STATUS_LOST;
return ANSWER_WRONG;
```

---

### `Level1_2.h` & `Level1_2.cpp`

**Topic:** BFS, DFS, Connected Components, and Cycle Detection.

#### 4-Phase State Machine
| Phase Constant | Value | Player Action |
|---|---|---|
| `PHASE_BFS` | `0` | Click districts in exact FIFO queue order from `startVertex` |
| `PHASE_DFS` | `1` | Click districts in exact LIFO stack order from `startVertex` |
| `PHASE_COMPONENTS` | `2` | Click all vertices of one connected group and press `SUBMIT` (repeat until all components found) |
| `PHASE_CYCLE` | `3` | Answer `YES`/`NO` on whether a cycle exists; if `YES`, click any edge belonging to a cycle |

#### Key Mechanics
- **`getExpectedNext()`**: looks at `queue[front]` during BFS or the top unvisited entry on `stack[stackTop - 1]` during DFS to know the exact next valid vertex.
- **`pickVertex(v)`**:
  - In BFS/DFS: compares `v` with `getExpectedNext()`. If right, pops it, records it in `playerOrder[]`, pushes its unvisited neighbours (reversed for DFS stack so the first adjacency-list neighbour pops first!), and saves completed orders/parents (`saveCompletedBfs` / `saveCompletedDfs`) before transitioning phases.
  - In `PHASE_COMPONENTS`: toggles `v` in `playerSelection[]`.
- **`submitComponent()`**: checks whether `playerSelection[]` equals the exact set of vertices of an unfound component from `algos.findConnectedComponents(...)`.
- **`answerCycleQuestion(bool)` & `pickEdge(edgeIndex)`**: validates the cycle answer against `algos.hasCycle(graph)` and verifies the clicked edge via `validator.isEdgeOnCycle(graph, edgeIndex)`.
- **`step()` vs `run()`**: `step()` advances 1 click for free (no star cap); `run()` finishes the active BFS/DFS phase automatically and calls `scoreManager->markHelpUsed()` (capping the attempt at 1 star).

---

### `Level2_1.h` & `Level2_1.cpp`

**Topic:** Dijkstra's Shortest Path Algorithm + Route Driving.

#### 2-Phase State Machine
1. **`PHASE_DIJKSTRA` (`0`):** Player manually runs Dijkstra.
   - `findMinInQVertex()` scans all vertices still `inQ[v] == true` and returns the minimum `dist[v]`.
   - When the player clicks `u` (`pickVertex(u)`), it checks whether `u` is in `Q` and has `dist[u] == minDist` (ties are allowed!).
   - On a valid click: removes `u` from `Q`, relaxes all outgoing edges (`dist[u] + w < dist[v]`), appends a `DijkstraRow` snapshot to `history[]` (so the GUI table shows every step), and moves to `PHASE_ROUTE` once no reachable vertices remain in `Q`.
2. **`PHASE_ROUTE` (`1`):** Player drives from `source` to `target` along adjacent edges.
   - Clicking an adjacent vertex `u` adds that edge's weight to `routeCost` AND to `scoreManager->addHeat(w)`.
   - If heat hits `maxHeat` (`calculateRouteHeatCapacity(optimalCost)`), the player loses (`STATUS_LOST`).
   - Reaching `target` with heat still under budget wins (`STATUS_WON`) and rates stars via `calculateRouteStars(routeCost, optimalCost, true)`.

```cpp
// DijkstraRow stores a snapshot of one settle step for the side-panel table
struct DijkstraRow
{
    int vertexCount;
    int* dist;        // distance array after settling this vertex
    int* previous;    // parent array
    bool* changed;    // highlights which cells improved on this step
    int settledVertex;
    string stepLabel;
    string message;
};
```

---

### `Level2_2.h` & `Level2_2.cpp`

**Topic:** Bellman-Ford Algorithm & Negative Cycle Detection (2 Rounds: Round A normal graph with negative rebates, Round B trap graph with a reachable negative cycle).

#### Stage & Pass Flow
- **`STAGE_PASSES` (`0`):** Steps through `passNumber = 1 .. V` and `edgeIndex = 0 .. E - 1`.
  - Passes `1 .. V - 1` are normal relaxation passes.
  - Pass `V` (`isFinalCheckPass()`) is the negative-cycle detection pass.
  - **`shouldRelaxCurrentEdge()`**: returns `true` iff `dist[u] != INF && dist[u] + w < dist[v]`.
  - **`decide(bool playerRelax)`**: compares the player's `RELAX` / `SKIP` button choice against `shouldRelaxCurrentEdge()`.
    - If right: updates `dist[v]` and `previous[v]` (when relaxing), records a `BellmanRow` in `history[]`, marks `checkPassRelaxedAny = true` if on pass `V`, and advances `edgeIndex` / `passNumber`.
    - If wrong: adds heat via `scoreManager->addMistake(penalty)` and keeps the player on the same edge.
- **`STAGE_QUESTION` (`1`):** Player answers `YES` / `NO` (`answerNegativeCycle`) on whether a reachable negative cycle exists.
  - Correct in **Round A** (`round == 0`): saves Round A's final distances (`roundAFinalDist[]`) for `ResultView`, then calls `beginRound(1)` to load the Round B trap graph (`dataRoundB`).
  - Correct in **Round B** (`round == 1`): sets `status = STATUS_WON`.

---

### `Level5_1.h` & `Level5_1.cpp`

**Topic:** Tarjan's DFS Discovery & Low-Link Times, Bridges, and Cut Vertices (Articulation Points).

#### 3-Phase State Machine
1. **`PHASE_NUMBER` (`0`):** Replays the precomputed `CutResult` timeline (`algos.findCutPoints(graph, *cutResult)`).
   - `step()` increments `eventsShown` by 1, revealing either a vertex's `disc[v]` (on `EVENT_DISCOVER`) or `low[v]` (on `EVENT_FINISH`).
   - `run()` reveals all remaining numbering events at once—**for free** (does *not* call `markHelpUsed()` because Phase 1 is observation/playback).
   - Once `eventsShown >= cutResult->getEventCount()`, advances automatically to `PHASE_BRIDGES`.
2. **`PHASE_BRIDGES` (`1`):** Player clicks edges on the map (`toggleEdge(e)`) and presses `SUBMIT` (`submit()`).
   - Compares `selectedEdge[e]` against `cutResult->getIsBridge(e)` for every edge. If exact match, advances to `PHASE_CUTS`; otherwise adds a mistake.
3. **`PHASE_CUTS` (`2`):** Player clicks vertices on the map (`toggleVertex(v)`) and presses `SUBMIT`.
   - Compares `selectedVertex[v]` against `cutResult->getIsCutVertex(v)`. Exact match sets `status = STATUS_WON`.

---

### `Level5_2.h` & `Level5_2.cpp`

**Topic:** Edmonds-Karp Maximum Flow & Minimum Cut.

#### 2-Stage State Machine
1. **`STAGE_PATH` (`0`):** Player clicks districts (`clickDistrict(v)`) starting from `source` (`Vault District`) to build a path to `sink` (`Airfield`), then clicks `PUSH FLOW` (`pushFlow()`).
   - **`findShortestPath(outPath, outLen)`**: runs BFS on `residual[][]` to find the minimum number of streets (hops) from `source` to `sink`.
   - **`pushFlow()`**: verifies the player's path starts at `source`, ends at `sink`, uses only positive-residual edges, and has length equal to the shortest BFS hop count (rejecting longer valid paths with `"Edmonds-Karp always uses a path with the fewest streets"`).
   - **`applyAugment(path, len)`**: computes the bottleneck residual along the path, subtracts it from forward residual entries, adds it to reverse residual entries (`residual[v][u] += bottleneck`), logs the push in `augLogs[]`, and transitions to `STAGE_CUT` as soon as no augmenting path remains.
2. **`STAGE_CUT` (`1`):** Player clicks intermediate districts (`toggleSide(v)`) to put them in the source set `S` (`source` is locked in `S`, `sink` is locked outside `S`), then presses `SUBMIT` (`submitCut()`).
   - Computes `validator.cutValue(graph, side)`. If `cutValue == flowValue`, the cut is a minimum cut and sets `status = STATUS_WON`!

---

## 6. GUI Components & Screens

### `StartupScreen.h` & `StartupScreen.cpp`

**Purpose:** The opening splash/loading screen with a 3-second progress bar, an animated glowing red border beam, and a `START GAME` button.

- **Background scaling (`fitBackground`):** Computes `scale = max(windowW / imgW, windowH / imgH)` ("cover" scaling) so the background fills the window with no black bars and no distortion.
- **Animated perimeter glow (`setupBorderGlow` & `updateBorderGlow`):** Builds layered `sf::Vertex` triangle strips (`borderStrips[4][180]`) that travel smoothly around all 4 edges and corners of the screen based on elapsed `sf::Clock` time.
- **Stage transition:** Starts in `STAGE_LOADING` while `progress` climbs from `0` to `1` over `loadTime = 3.0f` seconds, then switches to `STAGE_READY` where clicking `START GAME` or pressing `Enter`/`Space` sets `startPressed = true` (which `main.cpp` catches to switch to `SCREEN_MENU`).

---

### `MainMenuScreen.h` & `MainMenuScreen.cpp`

**Purpose:** The main menu with `START CAMPAIGN`, `INSTRUCTIONS`, and `EXIT`, styled with chamfered (angled-corner) tactical panels and a blinking city skyline silhouette.

- **`buildChamferBox`:** Creates an 8-point `sf::ConvexShape` with clipped corners for the menu frame and button plates.
- **`setupSkyline`:** Procedurally places 15 building rectangles and 22 lit windows along the bottom of the menu panel; `update()` gently pulses window brightness using `sin(t + windowPhase[i])`.
- **`setupHelp`:** Builds the full-screen `INSTRUCTIONS` overlay showing controls (`RUN`, `STEP`, `RESTART`, `ESC`) and star rules; toggled by clicking `INSTRUCTIONS` and closed with `Esc` or click.
- **Return codes:** `getResult()` returns `MENU_NONE` (`0`), `MENU_START_CAMPAIGN` (`1`), or `MENU_EXIT` (`2`).

---

### `CampaignScreen.h` & `CampaignScreen.cpp`

**Purpose:** The vertical scrolling city map (`1920 x 3600` artwork in `campaign_map_bg.png`) showing all 10 campaign stops from **VAULT DISTRICT / START** (bottom) to **AIRFIELD / GOAL** (top).

#### Coordinate & Scrolling System
```cpp
sf::Vector2f CampaignScreen::mapToScreen(sf::Vector2f mapPt) const
{
    return sf::Vector2f(mapPt.x * mapScale, mapPt.y * mapScale - scrollY);
}
```
- `mapScale = windowW / mapWidth` fits the map horizontally to the window width; `scrollY` scrolls vertically between `0` and `maxScrollY = mapHeight * mapScale - windowH`.
- Supports mouse wheel scrolling plus `Up`, `Down`, `PageUp`, and `PageDown` keys.
- **`focusActiveStop()`:** Automatically scrolls so the first uncompleted stop is centered vertically when entering the map.
- **Route highlight & stars (`draw`):**
  - Draws a dark casing + dim red escape route polyline across `routePoints[0..12]`, then overpaints it bright red up to the last completed stop.
  - Each stop shows its ring (gold dot if `AVAILABLE`, green checkmark if `COMPLETED`, grey padlock if `LOCKED`) and an info plate (`LEVEL x.y`, title, and status pill).
  - For completed stops (`scoreManager->isLevelCompleted(i)`), draws the green `OK` badge plus 3 mini stars (`drawMiniStar`) filled according to `scoreManager->getBestStars(i)`.
- **Pinned chrome:** Top header bar and bottom footer bar (`BACK TO MENU` + legend) are drawn last in fixed screen coordinates so they stay pinned while the map scrolls underneath.

---

### `GraphRenderer.h` & `GraphRenderer.cpp`

**Purpose:** Reusable interactive graph canvas used by **every** level inside `LevelScreen`.

#### Visual States
- **Vertex states (`VSTATE_*`):** `NEUTRAL` (dark/cream), `CURRENT` (bright gold), `CANDIDATE` (cyan/blue), `PROCESSED` (muted grey/teal), `CORRECT` (green), `WRONG` (red).
- **Edge states (`ESTATE_*`):** `NEUTRAL`, `ACCEPTED` (green), `REJECTED` (red), `CURRENT` (gold), `SKIPPED` (dim), `TRAIL` (highlighted route).
- **Optional labels:** `setShowWeights` (weights on edges), `setShowDistances` (`d=..` or `disc/low` pills under vertices), and `setShowFlowLabels` (`flow/cap` badges on edges for Level 5.2).

#### Hit-Testing (`hitTest` & `hitTestEdge`)
- **`hitTest(point)`:** Checks squared Euclidean distance from mouse to each `nodePositions[v]` against `nodeRadius^2`.
- **`hitTestEdge(point)`:** Projects the mouse point onto each edge's line segment `A -> B` (clamped `t` in `[0, 1]`) and checks if perpendicular distance is within a click tolerance—enabling players to click directly on streets in Levels 1.2 and 5.1!

---

### `RepresentationViewer.h` & `RepresentationViewer.cpp`

**Purpose:** Displays the live graph data structures in the top-right panel (used in Levels 1.1 and 1.2).

- **3 interactive tabs:** `TAB_LIST` (Adjacency List), `TAB_MATRIX` (`V x V` Adjacency Matrix grid), and `TAB_EDGES` (Edge List table).
- `setListOnlyMode(true)` locks it to the Adjacency List tab during Level 1.2 so players can check exact neighbour order while tracing BFS/DFS.
- `setHighlight(vertexId, rowId, colId)` visually highlights the relevant row/cell when a quiz question asks about a specific vertex or matrix entry.

---

### `QuestionBox.h` & `QuestionBox.cpp`

**Purpose:** Bottom-right quiz interaction panel exclusively for Level 1.1.

- Dynamically creates the right controls for each question type (`loadQuestion`):
  - `Q_DEGREE`: numeric choice buttons `0 .. maxDegree`.
  - `Q_MATRIX`: `0` / `1` buttons.
  - `Q_CHOICE`: one button per option string from JSON.
  - `Q_NEIGHBOURS`: prompts the player to click districts directly on `GraphRenderer`.
- Returns event codes (`QBOX_ANSWER_CHANGED`, `QBOX_SUBMITTED_CORRECT`, `QBOX_SUBMITTED_WRONG`, `QBOX_NEXT_PRESSED`) back to `LevelScreen`.

---

### `ResultView.h` & `ResultView.cpp`

**Purpose:** Full-screen dimmed summary modal shown when any level finishes (`STATUS_WON` or `STATUS_LOST`).

#### Key Elements Drawn (`ResultView::draw`)
- Header: `"OK  |  MISSION COMPLETE"` (green border) if `won == true`, or `"X  |  MISSION FAILED - HEAT EXHAUSTED"` (red border) if `won == false`.
- 3 large star shapes (`drawStarShape`), stats line (`STARS`, `MISTAKES`, `HEAT`), and a scrollable-density review box displaying `questionLines[i]`, `refLines[i]` (reference answer), and `expLines[i]` (explanation) populated by one of the 6 `populate(...)` overloads.
- **3 action buttons at the bottom:**
  - `0`: `RETRY` -> returns `RESULT_RETRY`
  - `1`: `BACK TO MAP` -> returns `RESULT_BACK`
  - `2`: `NEXT LEVEL` / `NEXT LEVEL (LOCKED)` -> toggled via `setNextLevelAvailable(bool)`; returns `RESULT_NEXT` when enabled and clicked.

```cpp
void ResultView::setNextLevelAvailable(bool available)
{
    if (buttonLabels == nullptr || buttonEnabled == nullptr || buttonCount < 3) return;
    buttonEnabled[2] = available;
    buttonLabels[2] = available ? "NEXT LEVEL" : "NEXT LEVEL (LOCKED)";
    layoutButtons();
}
```

---

### `LevelScreen.h` & `LevelScreen.cpp`

**Purpose:** The central gameplay screen that hosts **all 6 levels**, wires mouse/keyboard input to the active level logic, syncs visual highlights, renders HUD bars, shows the Mission Briefing popup when any level opens, and presents `ResultView` when a level ends.

#### Key Responsibilities
1. **Six `startLevel(...)` overloads:**
   Each overload sets `currentLevelKind`, selects the Act's background image (`selectBackgroundForAct`), resets the active logic object (`logic->start()`), configures `GraphRenderer` flags (weights/distances/flow), lays out buttons (`setupLayout`), sets `showInstructions = true` so the Mission Briefing popup appears every time a level opens, and runs `syncVisuals()`.
2. **Mission Briefing Instruction Popup (`drawInstructionPopup`):**
   - Drawn last in `LevelScreen::draw()` whenever `showInstructions == true`.
   - Displays level-specific **ALGORITHM & HOW IT WORKS** and **HOW TO PLAY THIS LEVEL** sections tailored to `currentLevelKind`.
   - Consumes all input in `handleEvent()` until the player clicks **START MISSION** or presses `Enter` / `Space` (while `Esc` still exits to the campaign map).
3. **`syncVisuals()` + `syncVisuals12/21/22/51/52()`:**
   Translates raw level logic arrays (visited, queue, stack, settled, dist, disc/low, bridges, cut vertices, residual flow, player path) into `GraphRenderer` vertex/edge states and badges after every move.
4. **HUD & Side Panels:**
   - `drawTopBar`: level code, title, objective, and live progress/phase indicator.
   - `drawPhaseBanner*`: phase strip below the top bar.
   - `drawStatePanel*`: right-hand interactive panel (Queue/Stack, Dijkstra table, Bellman-Ford `RELAX`/`SKIP` & table, Tarjan `disc`/`low` table & `SUBMIT`, Edmonds-Karp path log, `PUSH FLOW`/`CLEAR PATH`/`SUBMIT`).
   - `drawBottomBar`: live heat bar (`heat / maxHeat`) plus `RUN`, `STEP`, `RESTART`, `BACK`.
5. **End-of-Level & Failure Detection (`update` & `isFailureScreenShown`):**
   - In `update()`, as soon as `status != STATUS_PLAYING` and `!resultPopulated`, populates `resultView`, unlocks `NEXT LEVEL` only if `status == STATUS_WON && stars >= 1` (and not on Level 5.2), and records `completedThisSession` and `bestStarsEarned`.
   - `isFailureScreenShown()` returns `true` whenever the active level's status is `STATUS_LOST`, which `main.cpp` uses to switch from game music to the alarm sound.
   - `resetAction()` clears `action`, `completedThisSession`, and `bestStarsEarned` cleanly when leaving a level.

---

## 7. Main Game Loop & Audio (`main.cpp`)

**Purpose:** Entry point of the executable. Sets up the SFML window, audio streams, persistent progress, level loaders, and the 60 FPS main loop.

### Step-by-Step Breakdown of `main()`

1. **Window Creation:**
   Reads the user's desktop resolution (`sf::VideoMode::getDesktopMode()`), subtracts a `96 px` margin on every side so the window fits comfortably on any monitor, sets title `"Vault Heist: The Escape Network"`, and caps framerate at `60 FPS`.
2. **Screen Loading:**
   Constructs `StartupScreen`, `MainMenuScreen`, `CampaignScreen`, and `LevelScreen`, calling `.load()` on each. Exits with code `1` if any required font/asset fails.
3. **Audio Setup (`sf::Music`):**
   ```cpp
   sf::Music gameMusic;
   bool gameMusicLoaded = gameMusic.openFromFile("assets/audio/audio_trimmed.wav");
   if (gameMusicLoaded)
   {
       gameMusic.setLoop(true);
       gameMusic.play();
   }

   sf::Music alarmMusic;
   bool alarmMusicLoaded = alarmMusic.openFromFile("assets/audio/alarm_sound.wav");
   if (alarmMusicLoaded)
   {
       alarmMusic.setLoop(true);
   }
   bool alarmPlaying = false;
   ```
   - `audio_trimmed.wav` is the trimmed 12-second segment (18s–30s) looping seamlessly in the background across all screens.
   - `alarm_sound.wav` loops whenever the mission-failed screen is displayed.
4. **Persistent Progress & Logic Wiring:**
   ```cpp
   ScoreManager scoreManager;
   scoreManager.loadProgress("campaign_progress.txt");
   campaign.setScoreManager(&scoreManager);
   ```
   - Loads any stars earned in previous game runs right at startup and passes `&scoreManager` to `CampaignScreen` and all 10 level logic objects (`level11Logic`, `level12Logic`, `level21Logic`, `level22Logic`, `level31Logic`, `level32Logic`, `level41Logic`, `level42Logic`, `level51Logic`, `level52Logic`).
5. **Level Dispatch & Progression Helpers:**
   - `startLevelByIndex(int selectedIdx)`: loads the matching JSON (`levels/level_*.json`, plus the Round B trap file for 2.2, 4.1, and 4.2), runs `validator.validateLevel(...)` (calling `levelScreen.showError(...)` on failure), or starts the level on `levelScreen`.
   - `getNextLevelIndex(int idx)`: advances sequentially across all 10 campaign stops (`0 -> 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9 -> -1`).
6. **Main Loop (`while (window.isOpen())`):**
   - **Event Polling:**
     - On `sf::Event::Closed`: if the player closes the window directly from a won level, saves stars to `campaign_progress.txt` before closing!
     - Routes all other events to whichever screen matches `currentScreen`.
   - **Screen Updates & Transitions:**
     - `SCREEN_STARTUP` -> `SCREEN_MENU` when `startup.isStartPressed()`.
     - `SCREEN_MENU` -> `SCREEN_CAMPAIGN` on `MENU_START_CAMPAIGN`, or closes on `MENU_EXIT`.
     - `SCREEN_CAMPAIGN` -> `SCREEN_MENU` on `CAMPAIGN_ACTION_BACK`, or calls `startLevelByIndex(selectedIdx)` on `CAMPAIGN_ACTION_PLAY_LEVEL`.
     - `SCREEN_LEVEL`:
       - On `LEVEL_ACTION_BACK`: saves stars if won, resets action, focuses campaign map, returns to `SCREEN_CAMPAIGN`.
       - On `LEVEL_ACTION_NEXT`: saves stars if won, resets action, and if `completed && earnedStars >= 1 && nextIdx >= 0`, immediately launches `startLevelByIndex(nextIdx)`.
   - **Failure Alarm Audio Switching:**
     ```cpp
     bool showFailure = (currentScreen == SCREEN_LEVEL && levelScreen.isFailureScreenShown());
     if (showFailure && !alarmPlaying)
     {
         if (gameMusicLoaded) gameMusic.pause();
         if (alarmMusicLoaded) alarmMusic.play();
         alarmPlaying = true;
     }
     else if (!showFailure && alarmPlaying)
     {
         if (alarmMusicLoaded) alarmMusic.stop();
         if (gameMusicLoaded) gameMusic.play();
         alarmPlaying = false;
     }
     ```
     - Pauses `gameMusic` and plays `alarmMusic` the moment `STATUS_LOST` appears; stops `alarmMusic` and resumes `gameMusic` right where it left off as soon as you click `RETRY`, `BACK TO MAP`, or press `Esc`.
   - **Rendering:** Calls `window.clear()`, draws the active screen, and calls `window.display()`.

---

## 8. Levels JSON, Assets & Unit Tests

### Level Data Files (`levels/`)
Every level is data-driven from JSON so maps and puzzles can be edited without recompiling C++:
- `levels/level_1_1.json` — 7 vertices, 9 undirected weighted edges, 7 questions (`degree`, `neighbours`, `matrix`, `choice`).
- `levels/level_1_2.json` — 9 vertices, 7 undirected edges (3 components + 1 cycle), expected BFS/DFS orders, parents, component IDs, and cycle edges.
- `levels/level_2_1.json` — 8 vertices, 12 weighted edges (mix of directed & undirected, non-negative weights), `source = 0`, `target = 6`, `expectedOptimalCost = 17`.
- `levels/level_2_2.json` & `levels/level_2_2_trap.json` — Round A (4 vertices, negative rebate `-2`, no negative cycle) and Round B (trap graph containing a reachable negative cycle).
- `levels/level_3_1.json` — Act 3 Kruskal MST (`kind: 4`): 5 vertices, 5 undirected edges (`0-2` w=1, `1-2` w=2, `3-4` w=3, `0-1` w=4 cycle edge, `1-3` w=5), `expectedMstWeight = 11`, `expectedMstEdges = [0, 1, 2, 4]`.
- `levels/level_3_2.json` — Act 3 Prim MST (`kind: 5`): same 5-vertex graph starting at `startVertex = 0`, `expectedMstWeight = 11`, `expectedMstEdges = [0, 1, 4, 2]`.
- `levels/level_4_1.json` & `levels/level_4_1_trap.json` — Act 4 Kahn Topological Sort (`kind: 6`): Round A is a 5-task heist DAG (`expectedTopoOrder = [0, 1, 2, 3, 4]`); Round B contains directed cycle `1 -> 2 -> 3 -> 1` (`expectedHasDirectedCycle = true`).
- `levels/level_4_2.json` & `levels/level_4_2_trap.json` — Act 4 Bipartite Check (`kind: 7`): Round A is a 4-cycle crew graph (`expectedIsBipartite = true`, `expectedBipartiteColors = [0, 1, 0, 1]`); Round B is a 3-vertex triangle odd cycle (`expectedIsBipartite = false`).
- `levels/level_5_1.json` — Act 5 Bridges & Cut Vertices (`kind: 8`): 9 vertices, 10 undirected edges, expected Tarjan `disc`/`low`, 3 bridges, and 4 cut vertices.
- `levels/level_5_2.json` — Act 5 Max Flow & Min-Cut (`kind: 9`): 6 vertices, 8 directed capacitated edges, `source = 0`, `sink = 5`, `expectedMaxFlow = 15`, `expectedCutSet = [0, 1, 2, 3]`.

---

## 9. Act 3 & Act 4 Modules (Integrated Details)

### `Results.h`, `StepLog.h/.cpp` & `min_heap.h/.cpp`

#### `Results.h`
Defines the result structs returned by the four Act 3 & Act 4 algorithms, each following the Rule of Three (`initializeEmpty`, `clear`, `copyFrom`):
- `MSTResult`: stores `edgeIds[]`, `edgeCount`, `totalWeight`, and `isConnected` (true when all `V` vertices form a single spanning tree of `V - 1` edges).
- `TopoResult`: stores `order[]`, `orderCount`, and `hasCycle` (true when Kahn's algorithm stops before placing all `V` vertices).
- `BipartiteResult`: stores `isBipartite`, `colors[]` (`0` = Team Red, `1` = Team Blue), `vertexCount`, and `conflictEdgeId` (index of the same-color edge proving an odd cycle).

#### `StepLog.h` & `StepLog.cpp`
A manual growable array (`StepEntry* entries`) that records every algorithm step (`stepIndex`, `actionCode`, `edgeId`, `vertex`, `weight`, `extra`, `note`) so both unit tests and `ResultView` can inspect or replay what happened step by step without using `std::vector`. Action codes are plain `const int` values (`STEP_CONSIDER`, `STEP_ACCEPT`, `STEP_REJECT`, `STEP_PUSH`, `STEP_POP`, `STEP_COLOR`, `STEP_CONFLICT`, `STEP_DONE`).

#### `min_heap.h` & `min_heap.cpp` (`PrimMinHeap`)
A dedicated binary min-heap storing `HeapItem { int weight; int edgeId; int vertex; }` for Prim's algorithm (named `PrimMinHeap` so it does not collide with `MinHeap` used by Dijkstra in Level 2.1):
```cpp
bool PrimMinHeap::isBetter(const HeapItem& a, const HeapItem& b) const
{
    if (a.weight != b.weight) return a.weight < b.weight;
    if (a.edgeId != b.edgeId) return a.edgeId < b.edgeId;
    return a.vertex < b.vertex;
}
```
- **Deterministic tie-breaking:** When two frontier crossing edges have the same weight, `isBetter` breaks ties by smaller `edgeId`, then smaller `vertex`, guaranteeing reproducible MST steps in both `Prim` and `LevelScreen::drawStatePanel32`.

---

### Act 3 & 4 Algorithms (`kruskalandunionfind`, `prim`, `kahns_algorithm`, `Bipartite_check`)

#### `kruskalandunionfind.h` & `kruskalandunionfind.cpp`
- **`UnionFind`:** Maintains `parent[]` and `rank[]` arrays. `find(x)` uses path compression (flattening every node along the path directly to the root), and `unite(a, b)` uses union-by-rank (attaching the shallower tree under the taller root) for near-`O(1)` amortized disjoint-set operations.
- **`Kruskal::run(const Graph& g, StepLog* log)`:** Copies all edges into a dynamic array, sorts them using a deterministic insertion sort (`weight`, then `id`), and scans each edge:
  - If `uf.find(u) != uf.find(v)`: accepts the edge into `MSTResult`, merges the two sets with `uf.unite(u, v)`, and adds `e.weight` to `totalWeight`.
  - Otherwise: rejects the edge because both endpoints are already connected (adding it would create a cycle).

#### `prim.h` & `prim.cpp`
- **`Prim::run(const Graph& g, int startVertex, StepLog* log)`:** Starts with `inTree[startVertex] = true` and pushes all incident edges into a `PrimMinHeap`.
- On each pop, if `inTree[item.vertex]` is already true (stale heap entry), it skips it; otherwise it adds `item.vertex` and `item.edgeId` to the MST and pushes all outgoing edges from `item.vertex` to unvisited neighbours.

#### `kahns_algorithm.h` & `kahns_algorithm.cpp`
- **`KahnTopoSort::run(const Graph& g, StepLog* log)`:** Computes `indegree[v]` for every vertex by counting incoming directed edges, pushes every vertex with `indegree == 0` into a manual circular/linear FIFO queue, and repeatedly pops a ready vertex `u`:
  - Appends `u` to `result.order[]`.
  - Decrements `indegree[v]` for each outgoing edge `u -> v`; whenever `indegree[v]` hits `0`, pushes `v` to the queue.
- If `orderCount < V` when the queue empties, sets `result.hasCycle = true`.

#### `Bipartite_check.h` & `Bipartite_check.cpp`
- **`BipartiteChecker::run(const Graph& g, StepLog* log)`:** Loops over every vertex `s` (`0 .. V-1`) so disconnected graphs are handled completely. For each uncolored component, assigns `colors[s] = 0` and runs BFS:
  - For every neighbour `v` of `u`, if `colors[v] == -1`, assigns `colors[v] = 1 - colors[u]` and enqueues `v`.
  - If `colors[v] == colors[u]`, records `result.isBipartite = false` and `result.conflictEdgeId = e.id`.

---

### `LevelGames.h` & `LevelGames.cpp` (Act 3 & 4: Levels 3.1, 3.2, 4.1, 4.2)

Contains the four interactive gameplay state machines (all pure C++, zero SFML includes, all wired into `LevelScreen` and `ResultView`):

1. **`KruskalGame` (Level 3.1 — Build the Tunnel):**
   - Sorts all edges at `start()` and steps through them one by one.
   - Player calls `submitDecision(true)` (`ACCEPT`) or `submitDecision(false)` (`REJECT`).
   - Checks `uf.find(u) != uf.find(v)` against the player's choice; wrong decisions add heat via `ScoreManager`, right decisions advance the edge cursor and update Union-Find sets.
   - Supports `step()` (free single-edge guidance) and `run()` (auto-completes remaining edges, capping stars at 1).

2. **`PrimGame` (Level 3.2 — Power the District):**
   - Starts with `inTree[startVertex] = true`.
   - Player clicks an edge on the graph, calling `submitEdge(edgeId)`.
   - Validates that the edge crosses the cut (one endpoint in tree, one outside) and matches `getCheapestWeight()` (any tied minimum crossing edge is accepted).
   - Wrong choices (internal edge, disconnected edge, or non-minimum crossing edge) add heat; valid picks grow the tree until `treeSize == V`.

3. **`TopoGame` (Level 4.1 — Schedule the Heist):**
   - Runs **two rounds**: Round A (`levels/level_4_1.json`, valid DAG) and Round B (`levels/level_4_1_trap.json`, directed cycle trap).
   - Player clicks any blue vertex with `indegree == 0` (`submitVertex(v)`) to schedule it and decrement its neighbours' indegrees, or clicks `IMPOSSIBLE` (`claimImpossible()`) when no unplaced vertex has indegree 0.
   - Finishing Round A automatically transitions the graph to Round B; detecting the cycle in Round B wins the level.

4. **`BipartiteGame` (Level 4.2 — Crew Assignment):**
   - Runs **two rounds**: Round A (`levels/level_4_2.json`, bipartite 4-cycle) and Round B (`levels/level_4_2_trap.json`, triangle odd cycle).
   - Clicking a vertex calls `toggleVertexColor(v)` (`unassigned -> Red -> Blue -> unassigned`, free with no heat penalty) and highlights same-color edges live as `CONFLICT`.
   - Pressing `SUBMIT TEAMS` calls `submitColoring(reason)`, which verifies via `Validator::validateBipartiteColoring(...)`; pressing `NOT BIPARTITE` calls `claimNotBipartite()`, verified against `BipartiteChecker::run(...)`.

### Updated Shared Systems for Act 3 & 4
- **`LevelManager`:** Renumbered `LEVEL_*` constants cleanly across all 10 campaign stops (`0..9`), adding `LEVEL_KRUSKAL = 4`, `LEVEL_PRIM = 5`, `LEVEL_KAHN = 6`, `LEVEL_BIPARTITE = 7`, `LEVEL_CUTPOINTS = 8`, `LEVEL_MAXFLOW = 9`, plus `expectedMst*`, `expectedTopo*`, and `expectedBipartite*` fields.
- **`Validator`:** Cross-checks Act 3 MST levels with both Kruskal and Prim (`validateMSTAgreement` + `validateMST`), cross-checks Act 4.1 Kahn against independent 3-color DFS cycle detection (`hasDirectedCycleDFS`), and cross-checks Act 4.2 Bipartite against brute-force 2-coloring (`bruteForceBipartite`).
- **`GraphRenderer`:** Added `EDGE_STATE_CANDIDATE = 6` (blue stroke) so Prim's non-minimum frontier crossing edges stand out visually from gold `[MIN]` edges and green accepted tree edges.
- **`ResultView`, `LevelScreen`, and `main.cpp`:** Wired all 4 new levels into Mission Briefing instruction popups, HUD top/bottom bars, state panels, `ResultView::populate(...)`, `NEXT LEVEL` progression (unlocked when `status == STATUS_WON && stars >= 1`), persistent `campaign_progress.txt` star saving, and failure alarm audio switching (`isFailureScreenShown()`).

### Assets (`assets/`) & Runtime Files
- `assets/fonts/BebasNeue-Regular.ttf` — main display font used across all screens.
- `assets/backgrounds/` — startup, menu, campaign map (`1920 x 3600`), and per-Act level backdrops (`level_bg_act1.png`..`level_bg_act5.png`).
- `assets/audio/audio_trimmed.wav` — 12-second looped game audio (44100 Hz stereo 16-bit PCM).
- `assets/audio/alarm_sound.wav` — looped alarm audio played on the mission-failed screen (44100 Hz stereo 16-bit PCM).
- `campaign_progress.txt` — auto-generated in the working directory whenever a level is won to persist completed levels and best star counts across game launches.
- **Required SFML 2.6.2 DLLs** in the working directory: `sfml-graphics-d-2.dll`, `sfml-window-d-2.dll`, `sfml-system-d-2.dll`, `sfml-audio-d-2.dll`, and `openal32.dll` (required by `sfml-audio`).

### Console Unit Tests
Each implemented level has a standalone console test suite (`Level11Test.cpp`, `Level12Test.cpp`, `Level21Test.cpp`, `Level22Test.cpp`, `Level51Test.cpp`, `Level52Test.cpp`) and matching checklist (`Level*_TestChecklist.md`). Because level logic, `Graph`, `GraphAlgorithms`, `MinHeap`, `JsonReader`, `LevelManager`, `Validator`, and `ScoreManager` do not depend on SFML, all algorithm invariants, edge cases, mistake penalties, heat exhaustion, and star ratings can be tested directly from the terminal.
