#include <iostream>
using namespace std;

// Lab 12: Graph Representation, BFS and DFS
// Name: Eshal Ayub
// Registration No.: B25F1061AI100
// Course: Data Structures and Algorithms
//
// Run one task at a time. Task 1 is active by default.
// Uncomment a different task call in main() when you want to run it.

// ------------------------------------------------------------
// Task 1: LeetCode 1791 - Find Center of Star Graph
// ------------------------------------------------------------
void task1_FindCenterOfStarGraph() {
    const int n = 5;
    vector<pair<int, int>> edges = {
        {3, 1}, {3, 2}, {4, 3}, {5, 3}
    };

    // Build an adjacency matrix and adjacency list.
    vector<vector<int>> matrix(n + 1, vector<int>(n + 1, 0));
    vector<vector<int>> adj(n + 1);
    vector<int> degree(n + 1, 0);

    for (const auto& edge : edges) {
        int u = edge.first;
        int v = edge.second;
        matrix[u][v] = matrix[v][u] = 1;
        adj[u].push_back(v);
        adj[v].push_back(u);
        degree[u]++;
        degree[v]++;
    }

    cout << "Task 1: Find Center of Star Graph\n";
    cout << "Adjacency Matrix (vertices 1 to 5):\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) cout << matrix[i][j] << " ";
        cout << "\n";
    }

    cout << "Adjacency List:\n";
    for (int i = 1; i <= n; i++) {
        cout << i << ": ";
        for (int neighbour : adj[i]) cout << neighbour << " ";
        cout << "\n";
    }

    int center = -1;
    for (int i = 1; i <= n; i++) {
        if (degree[i] == n - 1) {
            center = i;
            break;
        }
    }

    cout << "Center of the star graph: " << center << "\n";
}

// ------------------------------------------------------------
// Task 2: LeetCode 997 - Find the Town Judge
// ------------------------------------------------------------
void task2_FindTownJudge() {
    const int n = 4;
    vector<pair<int, int>> trust = {
        {1, 3}, {2, 3}, {4, 3}, {1, 2}
    };

    // Directed graph: a -> b means person a trusts person b.
    vector<vector<int>> matrix(n + 1, vector<int>(n + 1, 0));
    vector<vector<int>> adj(n + 1);
    vector<int> inDegree(n + 1, 0);
    vector<int> outDegree(n + 1, 0);

    for (const auto& relation : trust) {
        int a = relation.first;
        int b = relation.second;
        matrix[a][b] = 1;
        adj[a].push_back(b);
        outDegree[a]++;
        inDegree[b]++;
    }

    cout << "Task 2: Find the Town Judge\n";
    cout << "Adjacency Matrix (people 1 to 4; rows trust columns):\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) cout << matrix[i][j] << " ";
        cout << "\n";
    }

    cout << "Adjacency List (outgoing trust):\n";
    for (int i = 1; i <= n; i++) {
        cout << i << ": ";
        for (int person : adj[i]) cout << person << " ";
        cout << "\n";
    }

    int judge = -1;
    for (int person = 1; person <= n; person++) {
        if (inDegree[person] == n - 1 && outDegree[person] == 0) {
            judge = person;
            break;
        }
    }

    cout << "Town judge: " << judge << "\n";
}

// ------------------------------------------------------------
// Task 3: LeetCode 547 - Number of Provinces
// ------------------------------------------------------------
void task3_NumberOfProvinces() {
    const int n = 5;
    // 0-1, 1-2, and 3-4 are the roads in the manual's example.
    vector<vector<int>> matrix(n, vector<int>(n, 0));
    vector<pair<int, int>> roads = {
        {0, 1}, {1, 2}, {3, 4}
    };

    for (const auto& road : roads) {
        int u = road.first;
        int v = road.second;
        matrix[u][v] = matrix[v][u] = 1;
    }

    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == 1) adj[i].push_back(j);
        }
    }

    cout << "Task 3: Number of Provinces\n";
    cout << "Adjacency Matrix (cities 0 to 4):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << matrix[i][j] << " ";
        cout << "\n";
    }

    cout << "Adjacency List:\n";
    for (int i = 0; i < n; i++) {
        cout << i << ": ";
        for (int neighbour : adj[i]) cout << neighbour << " ";
        cout << "\n";
    }

    vector<bool> visited(n, false);
    int provinces = 0;

    // Every unvisited city starts a new connected component (province).
    function<void(int)> dfs = [&](int city) {
        visited[city] = true;
        for (int neighbour : adj[city]) {
            if (!visited[neighbour]) dfs(neighbour);
        }
    };

    for (int city = 0; city < n; city++) {
        if (!visited[city]) {
            provinces++;
            dfs(city);
        }
    }

    cout << "Number of provinces: " << provinces << "\n";
}

// ------------------------------------------------------------
// Task 4: LeetCode 785 - Is Graph Bipartite?
// ------------------------------------------------------------
void task4_IsGraphBipartite() {
    const int n = 5;
    // Manual's true example: 0-1, 1-2, 2-3, 3-0, 3-4.
    // The manual says adding 0-2 makes the graph non-bipartite.
    vector<pair<int, int>> edges = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0}, {3, 4}
    };

    vector<vector<int>> matrix(n, vector<int>(n, 0));
    vector<vector<int>> adj(n);

    for (const auto& edge : edges) {
        int u = edge.first;
        int v = edge.second;
        matrix[u][v] = matrix[v][u] = 1;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cout << "Task 4: Is Graph Bipartite?\n";
    cout << "Adjacency Matrix (base example):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << matrix[i][j] << " ";
        cout << "\n";
    }

    cout << "Adjacency List (base example):\n";
    for (int i = 0; i < n; i++) {
        cout << i << ": ";
        for (int neighbour : adj[i]) cout << neighbour << " ";
        cout << "\n";
    }

    // BFS two-colouring: adjacent vertices must have opposite colours.
    auto isBipartite = [&](const vector<vector<int>>& graph) {
        vector<int> colour(n, -1); // -1 = not coloured; 0 and 1 = two teams
        queue<int> q;

        for (int start = 0; start < n; start++) {
            if (colour[start] != -1) continue;

            colour[start] = 0;
            q.push(start);

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                for (int v : graph[u]) {
                    if (colour[v] == -1) {
                        colour[v] = 1 - colour[u];
                        q.push(v);
                    } else if (colour[v] == colour[u]) {
                        return false;
                    }
                }
            }
        }
        return true;
    };

    cout << "Base graph is bipartite: "
         << (isBipartite(adj) ? "true" : "false") << "\n";

    // Test the manual's second case by adding edge 0-2.
    vector<vector<int>> graphWithExtraEdge = adj;
    graphWithExtraEdge[0].push_back(2);
    graphWithExtraEdge[2].push_back(0);

    cout << "After adding edge 0-2, graph is bipartite: "
         << (isBipartite(graphWithExtraEdge) ? "true" : "false") << "\n";
}

// ------------------------------------------------------------
// Task 5: LeetCode 207 - Course Schedule
// ------------------------------------------------------------
void task5_CourseSchedule() {
    // Example A: 4 courses, prerequisites [1,0], [2,1], [3,1].
    // Each pair [a,b] becomes a directed edge b -> a.
    const int n1 = 4;
    vector<pair<int, int>> prerequisites1 = {
        {1, 0}, {2, 1}, {3, 1}
    };

    vector<vector<int>> matrix1(n1, vector<int>(n1, 0));
    vector<vector<int>> adj1(n1);
    for (const auto& p : prerequisites1) {
        int course = p.first;
        int prerequisite = p.second;
        matrix1[prerequisite][course] = 1;
        adj1[prerequisite].push_back(course);
    }

    cout << "Task 5: Course Schedule\n";
    cout << "Example A adjacency matrix (edge prerequisite -> course):\n";
    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < n1; j++) cout << matrix1[i][j] << " ";
        cout << "\n";
    }
    cout << "Example A adjacency list:\n";
    for (int i = 0; i < n1; i++) {
        cout << i << ": ";
        for (int next : adj1[i]) cout << next << " ";
        cout << "\n";
    }

    // DFS states: 0 = not visited, 1 = currently in recursion, 2 = finished.
    auto canFinish = [](int n, const vector<pair<int, int>>& prerequisites) {
        vector<vector<int>> graph(n);
        for (const auto& p : prerequisites) {
            int course = p.first;
            int prerequisite = p.second;
            graph[prerequisite].push_back(course); // prerequisite -> course
        }

        vector<int> state(n, 0);
        function<bool(int)> dfs = [&](int course) {
            if (state[course] == 1) return false; // back edge: cycle found
            if (state[course] == 2) return true;  // already completed

            state[course] = 1;
            for (int next : graph[course]) {
                if (!dfs(next)) return false;
            }
            state[course] = 2;
            return true;
        };

        for (int course = 0; course < n; course++) {
            if (state[course] == 0 && !dfs(course)) return false;
        }
        return true;
    };

    cout << "Example A can finish all courses: "
         << (canFinish(4, prerequisites1) ? "true" : "false") << "\n";

    // Example B from the manual contains a cycle: 0 -> 1 -> 2 -> 0.
    vector<pair<int, int>> prerequisites2 = {
        {1, 0}, {2, 1}, {0, 2}
    };

    cout << "Example B can finish all courses: "
         << (canFinish(3, prerequisites2) ? "true" : "false") << "\n";
}

int main() {
    // Keep only one task active at a time.
    task1_FindCenterOfStarGraph();

    // task2_FindTownJudge();
    // task3_NumberOfProvinces();
    // task4_IsGraphBipartite();
    // task5_CourseSchedule();

    return 0;
}
