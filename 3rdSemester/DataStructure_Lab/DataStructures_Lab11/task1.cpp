#include <iostream>
#include <string>
using namespace std;

const int max_buildings = 20;

struct Node
{
    int building_index;
    Node* next;
};

int n;
int graph[max_buildings][max_buildings] = {};
string building_names[max_buildings];

Node* adj_list[max_buildings];

int main_gate;

void clearAdjList()
{
    for (int i = 0; i < n; i++)
    {
        Node* current = adj_list[i];

        while (current != nullptr)
        {
            Node* temp = current;
            current = current->next;
            delete temp;
        }

        adj_list[i] = nullptr;
    }
}

void buildAdjList()
{
    clearAdjList();

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (graph[i][j] == 1)
            {
                Node* new_node = new Node;
                new_node->building_index = j;
                new_node->next = adj_list[i];
                adj_list[i] = new_node;
            }
        }
    }
}

void showMap()
{
    cout << "\nBuildings:\n";

    for (int i = 0; i < n; i++)
    {
        cout << i + 1 << ". " << building_names[i] << endl;
    }

    cout << "\nAdjacency Matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << graph[i][j] << " ";
        }

        cout << endl;
    }

    cout << "\nAdjacency List:\n";

    for (int i = 0; i < n; i++)
    {
        cout << building_names[i] << " -> ";

        Node* current = adj_list[i];

        while (current != nullptr)
        {
            cout << building_names[current->building_index] << " -> ";
            current = current->next;
        }

        cout << "NULL" << endl;
    }
}

void addWalkway()
{
    int a, b;

    cout << "Enter two building numbers: ";
    cin >> a >> b;

    a--;
    b--;

    if (a < 0 || a >= n || b < 0 || b >= n || a == b)
    {
        cout << "Invalid building numbers." << endl;
        return;
    }

    if (graph[a][b] == 1)
    {
        cout << "Walkway already exists." << endl;
        return;
    }

    graph[a][b] = 1;
    graph[b][a] = 1;

    buildAdjList();

    cout << "Walkway added." << endl;
}

void dfs(int current, bool visited[])
{
    visited[current] = true;

    Node* temp = adj_list[current];

    while (temp != nullptr)
    {
        int next = temp->building_index;

        if (!visited[next])
        {
            dfs(next, visited);
        }

        temp = temp->next;
    }
}

void checkReachability()
{
    bool visited[max_buildings] = {};

    dfs(main_gate, visited);

    bool unreachable = false;

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            cout << "Warning: " << building_names[i]
                 << " is unreachable from the main gate." << endl;

            unreachable = true;
        }
    }

    if (!unreachable)
    {
        cout << "All buildings are reachable." << endl;
    }
}

void closeWalkway()
{
    int a, b;

    cout << "Enter two building numbers: ";
    cin >> a >> b;

    a--;
    b--;

    if (a < 0 || a >= n || b < 0 || b >= n || a == b)
    {
        cout << "Invalid building numbers." << endl;
        return;
    }

    if (graph[a][b] == 0)
    {
        cout << "Walkway does not exist." << endl;
        return;
    }

    graph[a][b] = 0;
    graph[b][a] = 0;

    buildAdjList();

    cout << "Walkway closed." << endl;

    checkReachability();
}

void findRoute()
{
    int source, destination;

    cout << "Enter starting building number: ";
    cin >> source;

    cout << "Enter destination building number: ";
    cin >> destination;

    source--;
    destination--;

    if (source < 0 || source >= n ||
        destination < 0 || destination >= n)
    {
        cout << "Invalid building numbers." << endl;
        return;
    }

    bool visited[max_buildings] = {};
    int parent[max_buildings];

    for (int i = 0; i < n; i++)
    {
        parent[i] = -1;
    }

    int queue[max_buildings];
    int front = 0, rear = 0;

    queue[rear++] = source;
    visited[source] = true;

    while (front < rear)
    {
        int current = queue[front++];

        if (current == destination)
        {
            break;
        }

        for (int i = 0; i < n; i++)
        {
            if (graph[current][i] == 1 && !visited[i])
            {
                visited[i] = true;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if (!visited[destination])
    {
        cout << "No route exists." << endl;
        return;
    }

    int path[max_buildings];
    int length = 0;

    int current = destination;

    while (current != -1)
    {
        path[length++] = current;
        current = parent[current];
    }

    cout << "Shortest route: ";

    for (int i = length - 1; i >= 0; i--)
    {
        cout << building_names[path[i]];

        if (i > 0)
        {
            cout << " -> ";
        }
    }

    cout << "\nTotal walkways: " << length - 1 << endl;
}

void showNearbyBuildings()
{
    int distance[max_buildings];
    int queue[max_buildings];

    for (int i = 0; i < n; i++)
    {
        distance[i] = -1;
    }

    int front = 0, rear = 0;

    queue[rear++] = main_gate;
    distance[main_gate] = 0;

    while (front < rear)
    {
        int current = queue[front++];

        for (int i = 0; i < n; i++)
        {
            if (graph[current][i] == 1 && distance[i] == -1)
            {
                distance[i] = distance[current] + 1;
                queue[rear++] = i;
            }
        }
    }

    for (int level = 1; level <= 3; level++)
    {
        cout << "\nBuildings " << level << " walkway(s) away:\n";

        bool found = false;

        for (int i = 0; i < n; i++)
        {
            if (distance[i] == level)
            {
                cout << building_names[i] << endl;
                found = true;
            }
        }

        if (!found)
        {
            cout << "None" << endl;
        }
    }
}

int main()
{
    cout << "Enter number of buildings (maximum 20): ";
    cin >> n;

    if (n < 1 || n > max_buildings)
    {
        cout << "Invalid number of buildings." << endl;
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        adj_list[i] = nullptr;

        cout << "Enter building " << i + 1 << " name: ";
        cin >> ws;
        getline(cin, building_names[i]);
    }

    cout << "Enter main gate building number: ";
    cin >> main_gate;

    if (main_gate < 1 || main_gate > n)
    {
        cout << "Invalid main gate." << endl;
        return 0;
    }

    main_gate--;

    int edges;

    cout << "Enter number of initial walkways: ";
    cin >> edges;

    for (int i = 0; i < edges; i++)
    {
        int a, b;

        cout << "Enter building numbers: ";
        cin >> a >> b;

        a--;
        b--;

        if (a >= 0 && a < n && b >= 0 && b < n && a != b)
        {
            graph[a][b] = 1;
            graph[b][a] = 1;
        }
    }

    buildAdjList();

    int choice;

    do
    {
        cout << "\n1. Add Walkway\n";
        cout << "2. Close Walkway\n";
        cout << "3. Show Map\n";
        cout << "4. Find Route\n";
        cout << "5. Show Nearby Buildings\n";
        cout << "6. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addWalkway();
                break;

            case 2:
                closeWalkway();
                break;

            case 3:
                showMap();
                break;

            case 4:
                findRoute();
                break;

            case 5:
                showNearbyBuildings();
                break;

            case 6:
                cout << "Exiting." << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
        }

    }
    while (choice != 6);

    clearAdjList();

    return 0;
}