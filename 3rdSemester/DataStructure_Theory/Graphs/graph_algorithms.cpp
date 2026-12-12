#include <iostream>
#include <string>

using namespace std;

/*
    ALL-IN-ONE GRAPH ALGORITHMS (Adjacency Matrix Implementation)
    -------------------------------------------------------------
    1. BFS              - Works on Directed & Undirected (weighted or unweighted)
    2. DFS              - Works on Directed & Undirected (weighted or unweighted)
    3. Dijkstra's       - Works on Directed & Undirected (non-negative weights)
    4. Prim's (MST)     - For Undirected Weighted Graphs
    5. Kruskal's (MST)  - For Undirected Weighted Graphs
    6. Topological Sort - For Directed Acyclic Graphs (DAGs) only

    HOW DIRECTED vs UNDIRECTED WORKS:
    - Because we use an adjacency matrix, the ONLY change needed between a
      directed and an undirected graph happens inside addEdge():
        * Undirected: set BOTH adj_matrix[u][v] = weight AND adj_matrix[v][u] = weight
        * Directed:   set ONLY adj_matrix[u][v] = weight
    - Everything else in BFS, DFS, and Dijkstra works automatically with zero changes!

    HOW THE ALGORITHMS SHARE THE SAME LOGIC:
    - BFS & DFS:          Same neighbor loop (adj_matrix[u][v] > 0 && !visited[v]).
    - DFS & Topo Sort:    Topo Sort is just DFS that saves each node AFTER visiting
                          all its neighbors, then prints them in reverse.
    - Dijkstra & Prim's:  Almost identical! Both use findMinVertex() and the same loop.
                          The ONLY difference is one line:
                            * Dijkstra: dist[u] + adj_matrix[u][v] < dist[v]  (total distance from start)
                            * Prim's:             adj_matrix[u][v] < key[v]   (just the single edge weight)
*/

class Graph
{
private:
    static const int max_nodes = 10;
    static const int inf = 999999; // Represents infinity (no path yet)

    int num_vertices;
    bool is_directed;
    int adj_matrix[max_nodes][max_nodes]; // 0 = no edge, > 0 = edge weight

    // Shared helper: resets the visited array to false before running an algorithm
    void resetVisited(bool visited[])
    {
        for (int i = 0; i < num_vertices; i++)
        {
            visited[i] = false;
        }
    }

    // Shared helper for BOTH Dijkstra's and Prim's:
    // Finds the unvisited vertex with the smallest value in dist[] / key[]
    int findMinVertex(int values[], bool visited[])
    {
        int min_val = inf;
        int min_index = -1;

        for (int i = 0; i < num_vertices; i++)
        {
            if (!visited[i] && values[i] < min_val)
            {
                min_val = values[i];
                min_index = i;
            }
        }

        return min_index;
    }

    // Helper for Dijkstra's: prints the shortest path from start_node to node
    // Follows parent[] backwards recursively, then prints in forward order
    void printPath(int node, int parent[])
    {
        if (parent[node] == -1)
        {
            cout << node;
            return;
        }

        printPath(parent[node], parent);
        cout << " -> " << node;
    }

    // Helper for Kruskal's (Union-Find):
    // Keeps following parent links to find the root (group leader) of a node.
    // Two nodes with the same root are already connected (adding an edge creates a cycle).
    int findRoot(int node, int parent[])
    {
        while (parent[node] != node)
        {
            node = parent[node];
        }
        return node;
    }

    // Recursive helper for DFS
    void dfsHelper(int current_node, bool visited[])
    {
        visited[current_node] = true;
        cout << current_node << " ";

        // Visit every unvisited neighbor
        for (int neighbor = 0; neighbor < num_vertices; neighbor++)
        {
            if (adj_matrix[current_node][neighbor] > 0 && !visited[neighbor])
            {
                dfsHelper(neighbor, visited);
            }
        }
    }

    // Recursive helper for Topological Sort
    // Exact same as dfsHelper, except we push current_node to the stack AFTER visiting neighbors
    void topoHelper(int current_node, bool visited[], int topo_stack[], int& top_index)
    {
        visited[current_node] = true;

        for (int neighbor = 0; neighbor < num_vertices; neighbor++)
        {
            if (adj_matrix[current_node][neighbor] > 0 && !visited[neighbor])
            {
                topoHelper(neighbor, visited, topo_stack, top_index);
            }
        }

        // All nodes that depend on current_node are finished, so push current_node now
        topo_stack[top_index++] = current_node;
    }

public:
    // Constructor: pass directed = true for directed graphs, false (default) for undirected
    Graph(int vertices, bool directed = false) : num_vertices(vertices), is_directed(directed)
    {
        for (int i = 0; i < max_nodes; i++)
        {
            for (int j = 0; j < max_nodes; j++)
            {
                adj_matrix[i][j] = 0;
            }
        }
    }

    // Adds an edge with an optional weight (default weight = 1 for unweighted graphs)
    void addEdge(int node_u, int node_v, int weight = 1)
    {
        adj_matrix[node_u][node_v] = weight;

        // THIS IS THE ONLY DIFFERENCE BETWEEN DIRECTED AND UNDIRECTED GRAPHS:
        // Undirected edges go both ways; directed edges only go from u -> v.
        if (!is_directed)
        {
            adj_matrix[node_v][node_u] = weight;
        }
    }

    // ---------------------------------------------------------
    // 1. BREADTH-FIRST SEARCH (BFS) - Level by level using queue
    // ---------------------------------------------------------
    void runBfs(int start_node)
    {
        bool visited[max_nodes];
        resetVisited(visited);

        int queue_arr[max_nodes];
        int front_index = 0;
        int rear_index = 0;

        visited[start_node] = true;
        queue_arr[rear_index++] = start_node;

        cout << "BFS Traversal: ";

        while (front_index < rear_index)
        {
            int current_node = queue_arr[front_index++];
            cout << current_node << " ";

            for (int neighbor = 0; neighbor < num_vertices; neighbor++)
            {
                // > 0 works for both unweighted (weight 1) and weighted graphs
                if (adj_matrix[current_node][neighbor] > 0 && !visited[neighbor])
                {
                    visited[neighbor] = true;
                    queue_arr[rear_index++] = neighbor;
                }
            }
        }

        cout << endl;
    }

    // ---------------------------------------------------------
    // 2. DEPTH-FIRST SEARCH (DFS) - Branch by branch using recursion
    // ---------------------------------------------------------
    void runDfs(int start_node)
    {
        bool visited[max_nodes];
        resetVisited(visited);

        cout << "DFS Traversal: ";
        dfsHelper(start_node, visited);
        cout << endl;
    }

    // ---------------------------------------------------------
    // 3. DIJKSTRA'S ALGORITHM - Shortest path from start_node
    // ---------------------------------------------------------
    void runDijkstra(int start_node)
    {
        bool visited[max_nodes];
        int dist[max_nodes];
        int parent[max_nodes]; // Stores the previous node on the shortest path

        resetVisited(visited);
        for (int i = 0; i < num_vertices; i++)
        {
            dist[i] = inf;
            parent[i] = -1;
        }

        // Distance from start_node to itself is 0
        dist[start_node] = 0;

        for (int step = 0; step < num_vertices; step++)
        {
            // Pick the closest unvisited node
            int u = findMinVertex(dist, visited);
            if (u == -1)
            {
                break; // Remaining nodes are unreachable
            }

            visited[u] = true;

            // Check all unvisited neighbors of u
            for (int v = 0; v < num_vertices; v++)
            {
                // DIJKSTRA CONDITION:
                // Is going through u shorter than the best known distance to v?
                if (adj_matrix[u][v] > 0 && !visited[v] && dist[u] + adj_matrix[u][v] < dist[v])
                {
                    dist[v] = dist[u] + adj_matrix[u][v];
                    parent[v] = u;
                }
            }
        }

        cout << "Dijkstra's Shortest Paths from node " << start_node << ":" << endl;
        for (int i = 0; i < num_vertices; i++)
        {
            cout << "  Node " << i << " -> ";
            if (dist[i] == inf)
            {
                cout << "Unreachable" << endl;
            }
            else
            {
                cout << "Distance: " << dist[i] << " | Path: ";
                printPath(i, parent);
                cout << endl;
            }
        }
    }

    // ---------------------------------------------------------
    // 4. PRIM'S ALGORITHM - Minimum Spanning Tree (Undirected)
    //    Notice how it is almost IDENTICAL to Dijkstra's above!
    // ---------------------------------------------------------
    void runPrim(int start_node = 0)
    {
        bool visited[max_nodes]; // Tracks which nodes are already in the MST
        int key[max_nodes];      // Smallest edge weight connecting each node to the MST
        int parent[max_nodes];   // Stores which node connects each node to the MST

        resetVisited(visited);
        for (int i = 0; i < num_vertices; i++)
        {
            key[i] = inf;
            parent[i] = -1;
        }

        // Start building the MST from start_node
        key[start_node] = 0;

        for (int step = 0; step < num_vertices; step++)
        {
            // Pick the unvisited node with the cheapest edge to the MST
            int u = findMinVertex(key, visited);
            if (u == -1)
            {
                break;
            }

            visited[u] = true;

            // Check all unvisited neighbors of u
            for (int v = 0; v < num_vertices; v++)
            {
                // PRIM'S CONDITION (only difference from Dijkstra's!):
                // Compare ONLY the single edge weight adj_matrix[u][v], NOT dist[u] + adj_matrix[u][v]
                if (adj_matrix[u][v] > 0 && !visited[v] && adj_matrix[u][v] < key[v])
                {
                    key[v] = adj_matrix[u][v];
                    parent[v] = u;
                }
            }
        }

        int total_weight = 0;
        cout << "Prim's MST Edges:" << endl;
        for (int i = 0; i < num_vertices; i++)
        {
            if (parent[i] != -1)
            {
                cout << "  " << parent[i] << " - " << i << " (weight: " << key[i] << ")" << endl;
                total_weight += key[i];
            }
        }
        cout << "  Total MST Weight: " << total_weight << endl;
    }

    // ---------------------------------------------------------
    // 5. KRUSKAL'S ALGORITHM - Minimum Spanning Tree (Undirected)
    //    Repeatedly picks the smallest edge that does NOT form a cycle
    // ---------------------------------------------------------
    void runKruskal()
    {
        // Initially, every node is in its own group (its own parent)
        int parent[max_nodes];
        for (int i = 0; i < num_vertices; i++)
        {
            parent[i] = i;
        }

        int edges_added = 0;
        int total_weight = 0;

        cout << "Kruskal's MST Edges:" << endl;

        // A spanning tree of V vertices always has exactly V - 1 edges
        while (edges_added < num_vertices - 1)
        {
            int min_weight = inf;
            int best_u = -1;
            int best_v = -1;

            // Scan the matrix for the cheapest edge that does not create a cycle
            for (int u = 0; u < num_vertices; u++)
            {
                for (int v = 0; v < num_vertices; v++)
                {
                    // Different roots = u and v are in different groups = NO cycle!
                    if (adj_matrix[u][v] > 0 && adj_matrix[u][v] < min_weight)
                    {
                        if (findRoot(u, parent) != findRoot(v, parent))
                        {
                            min_weight = adj_matrix[u][v];
                            best_u = u;
                            best_v = v;
                        }
                    }
                }
            }

            if (best_u == -1)
            {
                break; // No more valid edges (graph is disconnected)
            }

            // Merge (union) the two groups so future edges between them are rejected
            int root_u = findRoot(best_u, parent);
            int root_v = findRoot(best_v, parent);
            parent[root_u] = root_v;

            cout << "  " << best_u << " - " << best_v << " (weight: " << min_weight << ")" << endl;
            total_weight += min_weight;
            edges_added++;
        }

        cout << "  Total MST Weight: " << total_weight << endl;
    }

    // ---------------------------------------------------------
    // 6. TOPOLOGICAL SORT - Linear ordering for Directed Acyclic Graphs (DAG)
    //    Uses DFS + a stack (prints tasks in dependency order)
    // ---------------------------------------------------------
    void runTopologicalSort()
    {
        bool visited[max_nodes];
        resetVisited(visited);

        int topo_stack[max_nodes];
        int top_index = 0;

        // Loop over ALL vertices so even disconnected parts of the DAG are included
        for (int i = 0; i < num_vertices; i++)
        {
            if (!visited[i])
            {
                topoHelper(i, visited, topo_stack, top_index);
            }
        }

        // Print the stack in reverse (last finished node comes first)
        cout << "Topological Sort: ";
        for (int i = top_index - 1; i >= 0; i--)
        {
            cout << topo_stack[i] << " ";
        }
        cout << endl;
    }
};

int main()
{
    cout << "=== UNDIRECTED WEIGHTED GRAPH ===" << endl;
    // Pass false (or omit) for an undirected graph
    Graph undirected_graph(5, false);

    undirected_graph.addEdge(0, 1, 2);
    undirected_graph.addEdge(0, 3, 6);
    undirected_graph.addEdge(1, 2, 3);
    undirected_graph.addEdge(1, 3, 8);
    undirected_graph.addEdge(1, 4, 5);
    undirected_graph.addEdge(2, 4, 7);
    undirected_graph.addEdge(3, 4, 9);

    undirected_graph.runBfs(0);
    undirected_graph.runDfs(0);
    cout << endl;

    undirected_graph.runDijkstra(0);
    cout << endl;

    undirected_graph.runPrim(0);
    cout << endl;

    undirected_graph.runKruskal();
    cout << endl;

    cout << "=== DIRECTED ACYCLIC GRAPH (DAG) ===" << endl;
    // Pass true for a directed graph
    Graph dag(6, true);

    dag.addEdge(5, 2);
    dag.addEdge(5, 0);
    dag.addEdge(4, 0);
    dag.addEdge(4, 1);
    dag.addEdge(2, 3);
    dag.addEdge(3, 1);

    dag.runBfs(5);
    dag.runDfs(5);
    dag.runTopologicalSort();

    return 0;
}
