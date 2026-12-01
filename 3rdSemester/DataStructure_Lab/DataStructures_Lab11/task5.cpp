
#include <iostream>
#include <string>
using namespace std;

const int max_villages = 20;
const int max_edges = 200;
const int infinity = 1000000000;

struct edge
{
    int from;
    int to;
    int cost;
};

int n;
int parent[max_villages];

string village_names[max_villages];

edge edges[max_edges];
edge selected_edges[max_edges];

int edge_count = 0;
int selected_count = 0;

int old_from[max_edges];
int old_to[max_edges];
int old_count = 0;

int graph[max_villages][max_villages] = {};
bool has_edge[max_villages][max_villages] = {};

int kruskal_total = 0;
int prim_total = 0;
int budget;

int findParent(int x)
{
    if (parent[x] == x)
    {
        return x;
    }

    return findParent(parent[x]);
}

bool unionSets(int a, int b)
{
    int root_a = findParent(a);
    int root_b = findParent(b);

    if (root_a == root_b)
    {
        return false;
    }

    parent[root_b] = root_a;

    return true;
}

void runKruskal()
{
    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
    }

    kruskal_total = 0;
    selected_count = 0;

    for (int i = 0; i < old_count; i++)
    {
        unionSets(old_from[i], old_to[i]);
    }

    for (int i = 0; i < edge_count - 1; i++)
    {
        for (int j = 0; j < edge_count - i - 1; j++)
        {
            if (edges[j].cost > edges[j + 1].cost)
            {
                edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < edge_count; i++)
    {
        int a = edges[i].from;
        int b = edges[i].to;

        if (unionSets(a, b))
        {
            selected_edges[selected_count++] = edges[i];
            kruskal_total += edges[i].cost;
        }
    }

    cout << "\nKruskal's algorithm:\n";

    if (selected_count == 0)
    {
        cout << "No new links required." << endl;
    }

    for (int i = 0; i < selected_count; i++)
    {
        cout << village_names[selected_edges[i].from]
             << " - " << village_names[selected_edges[i].to]
             << " : " << selected_edges[i].cost << endl;
    }

    cout << "Total extra cost: " << kruskal_total << endl;
}

void runPrim()
{
    bool visited[max_villages] = {};

    int key[max_villages];
    int prim_parent[max_villages];

    prim_total = 0;

    for (int start = 0; start < n; start++)
    {
        if (visited[start])
        {
            continue;
        }

        for (int i = 0; i < n; i++)
        {
            key[i] = infinity;
            prim_parent[i] = -1;
        }

        key[start] = 0;

        while (true)
        {
            int current = -1;

            for (int i = 0; i < n; i++)
            {
                if (!visited[i] &&
                    (current == -1 || key[i] < key[current]))
                {
                    current = i;
                }
            }

            if (current == -1 || key[current] == infinity)
            {
                break;
            }

            visited[current] = true;

            if (prim_parent[current] != -1)
            {
                prim_total += key[current];
            }

            for (int i = 0; i < n; i++)
            {
                if (has_edge[current][i] && !visited[i] &&
                    graph[current][i] < key[i])
                {
                    key[i] = graph[current][i];
                    prim_parent[i] = current;
                }
            }
        }
    }

    cout << "\nPrim's algorithm:\n";
    cout << "Total cost: " << prim_total << endl;

    if (prim_total == kruskal_total)
    {
        cout << "Both algorithms give the same total." << endl;
    }
    else
    {
        cout << "Totals do not match." << endl;
    }
}

void reachDfs(int current, bool visited[])
{
    visited[current] = true;

    for (int i = 0; i < n; i++)
    {
        if (has_edge[current][i] && !visited[i])
        {
            reachDfs(i, visited);
        }
    }
}

void checkUnreachable()
{
    bool visited[max_villages] = {};

    reachDfs(0, visited);

    bool found = false;

    cout << "\nVillages that cannot be connected from village 0:\n";

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            cout << village_names[i] << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "None" << endl;
    }
}

void budgetedPrim()
{
    bool visited[max_villages] = {};
    int key[max_villages];
    int prim_parent[max_villages];

    int used_budget = 0;
    int connected = 0;

    for (int i = 0; i < n; i++)
    {
        key[i] = infinity;
        prim_parent[i] = -1;
    }

    key[0] = 0;

    while (true)
    {
        int current = -1;

        for (int i = 0; i < n; i++)
        {
            if (!visited[i] &&
                (current == -1 || key[i] < key[current]))
            {
                current = i;
            }
        }

        if (current == -1 || key[current] == infinity)
        {
            break;
        }

        if (used_budget + key[current] > budget)
        {
            break;
        }

        visited[current] = true;
        connected++;
        used_budget += key[current];

        for (int i = 0; i < n; i++)
        {
            if (has_edge[current][i] && !visited[i] &&
                graph[current][i] < key[i])
            {
                key[i] = graph[current][i];
                prim_parent[i] = current;
            }
        }
    }

    cout << "\nVillages connected within budget:\n";

    for (int i = 0; i < n; i++)
    {
        if (visited[i])
        {
            cout << village_names[i] << endl;
        }
    }

    cout << "Total villages connected: " << connected << endl;
    cout << "Total cost used: " << used_budget << endl;
    cout << "Remaining budget: " << budget - used_budget << endl;
}

int main()
{
    cout << "Enter number of villages: ";
    cin >> n;

    if (n < 1 || n > max_villages)
    {
        cout << "Invalid number of villages." << endl;
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "Enter village name: ";
        cin >> ws;
        getline(cin, village_names[i]);
    }

    cout << "Enter number of possible cable links: ";
    cin >> edge_count;

    if (edge_count < 0 || edge_count > max_edges)
    {
        cout << "Invalid number of links." << endl;
        return 0;
    }

    for (int i = 0; i < edge_count; i++)
    {
        int a, b, cost;

        cout << "Enter two villages and cost: ";
        cin >> a >> b >> cost;

        a--;
        b--;

        if (a < 0 || a >= n || b < 0 || b >= n ||
            a == b || cost < 0)
        {
            cout << "Invalid link." << endl;
            return 0;
        }

        edges[i].from = a;
        edges[i].to = b;
        edges[i].cost = cost;

        if (!has_edge[a][b] || cost < graph[a][b])
        {
            graph[a][b] = cost;
            graph[b][a] = cost;
        }

        has_edge[a][b] = true;
        has_edge[b][a] = true;
    }

    cout << "Enter number of old links: ";
    cin >> old_count;

    if (old_count < 0 || old_count > max_edges)
    {
        cout << "Invalid number of old links." << endl;
        return 0;
    }

    for (int i = 0; i < old_count; i++)
    {
        int a, b;

        cout << "Enter two connected villages: ";
        cin >> a >> b;

        a--;
        b--;

        if (a < 0 || a >= n || b < 0 || b >= n || a == b)
        {
            cout << "Invalid old link." << endl;
            return 0;
        }

        old_from[i] = a;
        old_to[i] = b;

        graph[a][b] = 0;
        graph[b][a] = 0;

        has_edge[a][b] = true;
        has_edge[b][a] = true;
    }

    cout << "Enter budget: ";
    cin >> budget;

    if (budget < 0)
    {
        cout << "Invalid budget." << endl;
        return 0;
    }

    runKruskal();

    runPrim();

    checkUnreachable();

    if (kruskal_total > budget)
    {
        cout << "\nBudget is insufficient for the complete network." << endl;

        budgetedPrim();
    }
    else
    {
        cout << "\nBudget is sufficient." << endl;
    }

    return 0;
}
