
#include <iostream>
#include <string>
using namespace std;

const int max_junctions = 20;

int n;
int old_graph[max_junctions][max_junctions] = {};
int new_graph[max_junctions][max_junctions] = {};

bool visited[max_junctions];
int state[max_junctions];
int parent[max_junctions];

int cycle_start, cycle_end;
int removed_count = 0;

bool oldDfs(int current)
{
    visited[current] = true;

    for (int i = 0; i < n; i++)
    {
        if (old_graph[current][i] == 1)
        {
            if (!visited[i])
            {
                parent[i] = current;

                if (oldDfs(i))
                {
                    return true;
                }
            }
            else if (i != parent[current])
            {
                cycle_start = i;
                cycle_end = current;
                return true;
            }
        }
    }

    return false;
}

bool findOldCycle()
{
    for (int i = 0; i < n; i++)
    {
        visited[i] = false;
        parent[i] = -1;
    }

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            if (oldDfs(i))
            {
                return true;
            }
        }
    }

    return false;
}

void removeOldCycles()
{
    while (findOldCycle())
    {
        int path[max_junctions];
        int length = 0;

        int current = cycle_end;

        while (current != cycle_start)
        {
            path[length++] = current;
            current = parent[current];
        }

        path[length++] = cycle_start;

        cout << "Old network cycle: ";

        for (int i = length - 1; i >= 0; i--)
        {
            cout << path[i] + 1 << " -> ";
        }

        cout << cycle_start + 1 << endl;

        old_graph[cycle_start][cycle_end] = 0;
        old_graph[cycle_end][cycle_start] = 0;

        cout << "Removed pipe: " << cycle_start + 1
             << " - " << cycle_end + 1 << endl;

        removed_count++;
    }
}

bool newDfs(int current)
{
    state[current] = 1;

    for (int i = 0; i < n; i++)
    {
        if (new_graph[current][i] == 1)
        {
            if (state[i] == 0)
            {
                parent[i] = current;

                if (newDfs(i))
                {
                    return true;
                }
            }
            else if (state[i] == 1)
            {
                cycle_start = i;
                cycle_end = current;
                return true;
            }
        }
    }

    state[current] = 2;

    return false;
}

bool findNewCycle()
{
    for (int i = 0; i < n; i++)
    {
        state[i] = 0;
        parent[i] = -1;
    }

    for (int i = 0; i < n; i++)
    {
        if (state[i] == 0)
        {
            if (newDfs(i))
            {
                return true;
            }
        }
    }

    return false;
}

void removeNewCycles()
{
    while (findNewCycle())
    {
        int path[max_junctions];
        int length = 0;

        int current = cycle_end;

        while (current != cycle_start)
        {
            path[length++] = current;
            current = parent[current];
        }

        path[length++] = cycle_start;

        cout << "New network cycle: ";

        for (int i = length - 1; i >= 0; i--)
        {
            cout << path[i] + 1 << " -> ";
        }

        cout << cycle_start + 1 << endl;

        new_graph[cycle_end][cycle_start] = 0;

        cout << "Removed pipe: " << cycle_end + 1
             << " -> " << cycle_start + 1 << endl;

        removed_count++;
    }
}

int main()
{
    cout << "Enter number of junctions: ";
    cin >> n;

    if (n < 1 || n > max_junctions)
    {
        cout << "Invalid number of junctions." << endl;
        return 0;
    }

    int edges;

    cout << "Enter number of old network pipes: ";
    cin >> edges;

    for (int i = 0; i < edges; i++)
    {
        int a, b;

        cout << "Enter two junctions: ";
        cin >> a >> b;

        a--;
        b--;

        if (a >= 0 && a < n && b >= 0 && b < n)
        {
            old_graph[a][b] = 1;
            old_graph[b][a] = 1;
        }
    }

    cout << "Enter number of new network pipes: ";
    cin >> edges;

    for (int i = 0; i < edges; i++)
    {
        int a, b;

        cout << "Enter starting and ending junctions: ";
        cin >> a >> b;

        a--;
        b--;

        if (a >= 0 && a < n && b >= 0 && b < n)
        {
            new_graph[a][b] = 1;
        }
    }

    cout << "\nChecking old network:" << endl;

    removeOldCycles();

    cout << "\nChecking new network:" << endl;

    removeNewCycles();

    cout << "\nNetwork is safe" << endl;
    cout << "Total pipes removed: " << removed_count << endl;

    return 0;
}
