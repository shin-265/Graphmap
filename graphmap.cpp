/*
 * GraphMap: Dynamic City Routing with Dijkstra's Algorithm
 * ----------------------------------------------------------
 * A city navigation system using a customized Dijkstra's algorithm.
 *
 * Features:
 *  - Dynamic adjacency list built on a HashMap (unordered_map) for
 *    city-to-index mapping, allowing scalable city additions without
 *    pre-allocating a fixed-size graph.
 *  - Efficient shortest-path computation using a min-priority-queue
 *    based Dijkstra implementation (O((V + E) log V)).
 *  - BFS-style traversal layer that tracks distance levels while
 *    relaxing edges, enabling reconstruction of all shortest paths
 *    from a single source city to every reachable city.
 *  - Interactive console menu for real-time queries: add cities,
 *    add roads (edges), and run shortest-path lookups with full
 *    path reconstruction and total distance output.
 */

#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <algorithm>
#include <iomanip>

using namespace std;

class GraphMap {
private:
    // HashMap: city name -> integer index (for O(1) lookups)
    unordered_map<string, int> cityToIndex;
    // Reverse lookup: index -> city name (for printing paths)
    vector<string> indexToCity;
    // Dynamic adjacency list: adjList[u] = list of (v, weight)
    vector<vector<pair<int, double>>> adjList;

    int numCities = 0;

    // Get index for a city, creating a new entry if it doesn't exist yet.
    int getOrCreateIndex(const string& city) {
        auto it = cityToIndex.find(city);
        if (it != cityToIndex.end()) {
            return it->second;
        }
        int newIndex = numCities++;
        cityToIndex[city] = newIndex;
        indexToCity.push_back(city);
        adjList.push_back({}); // grow adjacency list dynamically
        return newIndex;
    }

public:
    // Add a city to the graph (no-op if it already exists).
    void addCity(const string& city) {
        if (cityToIndex.find(city) != cityToIndex.end()) {
            cout << "  [info] City \"" << city << "\" already exists.\n";
            return;
        }
        getOrCreateIndex(city);
        cout << "  [ok] Added city \"" << city << "\" (index " << numCities - 1 << ").\n";
    }

    // Add a bidirectional road between two cities with a given distance.
    // Cities are auto-created if they don't already exist (dynamic growth).
    void addRoad(const string& cityA, const string& cityB, double distance) {
        if (distance < 0) {
            cout << "  [error] Distance cannot be negative.\n";
            return;
        }
        int u = getOrCreateIndex(cityA);
        int v = getOrCreateIndex(cityB);
        adjList[u].push_back({v, distance});
        adjList[v].push_back({u, distance});
        cout << "  [ok] Road added: " << cityA << " <-> " << cityB
             << " (" << distance << " miles)\n";
    }

    bool hasCity(const string& city) const {
        return cityToIndex.find(city) != cityToIndex.end();
    }

    // Customized Dijkstra's algorithm.
    // Computes shortest distance + path from `source` to every other
    // reachable city using a min-heap priority queue for O((V+E)logV)
    // performance, with a BFS-style relaxation/tracking layer that
    // records predecessors so full paths can be reconstructed.
    void shortestPathFromSource(const string& source) {
        if (!hasCity(source)) {
            cout << "  [error] City \"" << source << "\" not found in graph.\n";
            return;
        }

        int src = cityToIndex[source];
        vector<double> dist(numCities, numeric_limits<double>::infinity());
        vector<int> prev(numCities, -1);
        vector<bool> visited(numCities, false);

        // min-heap of (distance, cityIndex)
        priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;

        dist[src] = 0.0;
        pq.push({0.0, src});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (visited[u]) continue; // already finalized
            visited[u] = true;

            // BFS-style relaxation: examine all neighbors level by level,
            // tracking cumulative distance and predecessor for path rebuild.
            for (auto& [v, weight] : adjList[u]) {
                if (!visited[v] && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    prev[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        printAllPaths(src, dist, prev);
    }

    // Single-pair shortest path query: source -> destination.
    void shortestPathBetween(const string& source, const string& dest) {
        if (!hasCity(source) || !hasCity(dest)) {
            cout << "  [error] One or both cities not found in graph.\n";
            return;
        }

        int src = cityToIndex[source];
        int dst = cityToIndex[dest];

        vector<double> dist(numCities, numeric_limits<double>::infinity());
        vector<int> prev(numCities, -1);
        vector<bool> visited(numCities, false);

        priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;
        dist[src] = 0.0;
        pq.push({0.0, src});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (visited[u]) continue;
            visited[u] = true;

            if (u == dst) break; // early exit once destination is finalized

            for (auto& [v, weight] : adjList[u]) {
                if (!visited[v] && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    prev[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[dst] == numeric_limits<double>::infinity()) {
            cout << "  [result] No path exists between " << source
                 << " and " << dest << ".\n";
            return;
        }

        vector<int> path;
        for (int at = dst; at != -1; at = prev[at]) path.push_back(at);
        reverse(path.begin(), path.end());

        cout << "\n  Shortest path: ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << indexToCity[path[i]];
            if (i + 1 < path.size()) cout << " -> ";
        }
        cout << "\n  Total distance: " << fixed << setprecision(2)
             << dist[dst] << " miles\n\n";
    }

    // Print shortest distance + reconstructed path from source to every
    // other reachable city in the graph.
    void printAllPaths(int src, const vector<double>& dist, const vector<int>& prev) {
        cout << "\n  Shortest paths from " << indexToCity[src] << ":\n";
        cout << "  " << string(50, '-') << "\n";

        for (int i = 0; i < numCities; i++) {
            if (i == src) continue;

            cout << "  -> " << left << setw(20) << indexToCity[i];
            if (dist[i] == numeric_limits<double>::infinity()) {
                cout << "UNREACHABLE\n";
                continue;
            }

            cout << fixed << setprecision(2) << setw(10) << dist[i] << " mi   ";

            // Reconstruct path
            vector<int> path;
            for (int at = i; at != -1; at = prev[at]) path.push_back(at);
            reverse(path.begin(), path.end());

            for (size_t j = 0; j < path.size(); j++) {
                cout << indexToCity[path[j]];
                if (j + 1 < path.size()) cout << " -> ";
            }
            cout << "\n";
        }
        cout << "\n";
    }

    void printGraph() const {
        if (numCities == 0) {
            cout << "  [info] Graph is empty. Add some cities first.\n";
            return;
        }
        cout << "\n  Current Graph (" << numCities << " cities):\n";
        cout << "  " << string(50, '-') << "\n";
        for (int i = 0; i < numCities; i++) {
            cout << "  " << indexToCity[i] << ":\n";
            if (adjList[i].empty()) {
                cout << "      (no roads)\n";
            }
            for (auto& [v, w] : adjList[i]) {
                cout << "      -> " << indexToCity[v] << " (" << w << " mi)\n";
            }
        }
        cout << "\n";
    }

    int cityCount() const { return numCities; }
};

// ---------------------------------------------------------------
// Interactive console menu
// ---------------------------------------------------------------

void printMenu() {
    cout << "\n========================================\n";
    cout << "   GraphMap - City Routing System\n";
    cout << "========================================\n";
    cout << "  1. Add a city\n";
    cout << "  2. Add a road between two cities\n";
    cout << "  3. Find shortest paths from a city to ALL cities\n";
    cout << "  4. Find shortest path between TWO specific cities\n";
    cout << "  5. Print current graph\n";
    cout << "  6. Load demo dataset\n";
    cout << "  0. Exit\n";
    cout << "========================================\n";
    cout << "Choice: ";
}

void loadDemoData(GraphMap& graph) {
    graph.addRoad("New York", "Boston", 215);
    graph.addRoad("New York", "Philadelphia", 95);
    graph.addRoad("Philadelphia", "Washington DC", 140);
    graph.addRoad("Boston", "Albany", 165);
    graph.addRoad("Albany", "Buffalo", 290);
    graph.addRoad("New York", "Albany", 155);
    graph.addRoad("Washington DC", "Richmond", 110);
    graph.addRoad("Philadelphia", "Pittsburgh", 305);
    graph.addRoad("Pittsburgh", "Buffalo", 215);
    cout << "  [ok] Demo dataset loaded (9 roads, multiple cities).\n";
}

int main() {
    GraphMap graph;
    int choice;

    cout << "Welcome to GraphMap!\n";
    cout << "A dynamic city routing system powered by Dijkstra's algorithm.\n";

    while (true) {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [error] Invalid input. Enter a number 0-6.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 0) {
            cout << "\nGoodbye!\n";
            break;
        }
        else if (choice == 1) {
            cout << "Enter city name: ";
            string city;
            getline(cin, city);
            graph.addCity(city);
        }
        else if (choice == 2) {
            cout << "Enter first city: ";
            string a; getline(cin, a);
            cout << "Enter second city: ";
            string b; getline(cin, b);
            cout << "Enter distance (miles): ";
            double dist;
            if (!(cin >> dist)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "  [error] Invalid distance.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            graph.addRoad(a, b, dist);
        }
        else if (choice == 3) {
            cout << "Enter source city: ";
            string src; getline(cin, src);
            graph.shortestPathFromSource(src);
        }
        else if (choice == 4) {
            cout << "Enter source city: ";
            string src; getline(cin, src);
            cout << "Enter destination city: ";
            string dst; getline(cin, dst);
            graph.shortestPathBetween(src, dst);
        }
        else if (choice == 5) {
            graph.printGraph();
        }
        else if (choice == 6) {
            loadDemoData(graph);
        }
        else {
            cout << "  [error] Invalid choice. Try again.\n";
        }
    }

    return 0;
}
