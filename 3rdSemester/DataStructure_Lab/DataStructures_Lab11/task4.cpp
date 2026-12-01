
#include <iostream>
#include <string>
using namespace std;

const int max_areas = 20;
const int infinity = 1000000000;

int n;
int graph[max_areas][max_areas] = {};
string area_names[max_areas];

void dijkstra(int source, int dist[], int parent[])
{
    bool visited[max_areas] = {};

    for (int i = 0; i < n; i++)
    {
        dist[i] = infinity;
        parent[i] = -1;
    }

    dist[source] = 0;

    for (int i = 0; i < n; i++)
    {
        int current = -1;

        for (int j = 0; j < n; j++)
        {
            if (!visited[j] &&
                (current == -1 || dist[j] < dist[current]))
            {
                current = j;
            }
        }

        if (current == -1 || dist[current] == infinity)
        {
            break;
        }

        visited[current] = true;

        for (int j = 0; j < n; j++)
        {
            if (graph[current][j] > 0 && !visited[j])
            {
                int new_dist = dist[current] + graph[current][j];

                if (new_dist < dist[j])
                {
                    dist[j] = new_dist;
                    parent[j] = current;
                }
            }
        }
    }
}

int buildPath(int source, int destination, int parent[], int path[])
{
    int reverse_path[max_areas];
    int length = 0;

    int current = destination;

    while (current != -1)
    {
        reverse_path[length++] = current;

        if (current == source)
        {
            break;
        }

        current = parent[current];
    }

    if (reverse_path[length - 1] != source)
    {
        return 0;
    }

    for (int i = 0; i < length; i++)
    {
        path[i] = reverse_path[length - 1 - i];
    }

    return length;
}

void printPath(int path[], int length)
{
    for (int i = 0; i < length; i++)
    {
        cout << area_names[path[i]];

        if (i < length - 1)
        {
            cout << " -> ";
        }
    }

    cout << endl;
}

int main()
{
    cout << "Enter number of areas: ";
    cin >> n;

    if (n < 1 || n > max_areas)
    {
        cout << "Invalid number of areas." << endl;
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "Enter area name: ";
        cin >> ws;
        getline(cin, area_names[i]);
    }

    int roads;

    cout << "Enter number of roads: ";
    cin >> roads;

    for (int i = 0; i < roads; i++)
    {
        int a, b, time;

        cout << "Enter two areas and travel time: ";
        cin >> a >> b >> time;

        a--;
        b--;

        if (a < 0 || a >= n || b < 0 || b >= n ||
            a == b || time <= 0)
        {
            cout << "Invalid road." << endl;
            return 0;
        }

        graph[a][b] = time;
        graph[b][a] = time;
    }

    int restaurant, customer;

    cout << "Enter restaurant area number: ";
    cin >> restaurant;

    cout << "Enter customer area number: ";
    cin >> customer;

    restaurant--;
    customer--;

    if (restaurant < 0 || restaurant >= n ||
        customer < 0 || customer >= n)
    {
        cout << "Invalid area numbers." << endl;
        return 0;
    }

    int dist[max_areas], parent[max_areas];

    dijkstra(restaurant, dist, parent);

    if (dist[customer] == infinity)
    {
        cout << "Delivery not possible to this area." << endl;
        return 0;
    }

    int original_time = dist[customer];

    int customer_path[max_areas];

    int customer_length = buildPath(
        restaurant, customer, parent, customer_path
    );

    cout << "\nFastest route: ";
    printPath(customer_path, customer_length);

    cout << "Travel time: " << original_time << " minutes" << endl;

    int rider_area[3];
    int best_rider = -1;
    int best_time = infinity;

    for (int i = 0; i < 3; i++)
    {
        cout << "Enter area of rider " << i + 1 << ": ";
        cin >> rider_area[i];

        rider_area[i]--;

        if (rider_area[i] < 0 || rider_area[i] >= n)
        {
            cout << "Invalid rider area." << endl;
            return 0;
        }

        int rider_dist[max_areas];
        int rider_parent[max_areas];

        dijkstra(rider_area[i], rider_dist, rider_parent);

        if (rider_dist[restaurant] < best_time)
        {
            best_time = rider_dist[restaurant];
            best_rider = i;
        }
    }

    if (best_rider == -1 || best_time == infinity)
    {
        cout << "No rider can reach the restaurant." << endl;
        return 0;
    }

    int rider_parent[max_areas];
    int rider_dist[max_areas];

    dijkstra(rider_area[best_rider], rider_dist, rider_parent);

    int rider_path[max_areas];

    int rider_length = buildPath(
        rider_area[best_rider],
        restaurant,
        rider_parent,
        rider_path
    );

    cout << "\nFastest rider: Rider " << best_rider + 1 << endl;

    cout << "Full trip: ";

    for (int i = 0; i < rider_length; i++)
    {
        cout << area_names[rider_path[i]] << " -> ";
    }

    for (int i = 1; i < customer_length; i++)
    {
        cout << area_names[customer_path[i]];

        if (i < customer_length - 1)
        {
            cout << " -> ";
        }
    }

    cout << endl;

    cout << "Total time: "
         << best_time + original_time << " minutes" << endl;

    int choice;

    cout << "\nChange a road for rush hour? (1 = Yes, 0 = No): ";
    cin >> choice;

    if (choice == 1)
    {
        int a, b, action;

        cout << "Enter two area numbers: ";
        cin >> a >> b;

        a--;
        b--;

        if (a < 0 || a >= n || b < 0 || b >= n ||
            a == b || graph[a][b] == 0)
        {
            cout << "Invalid road." << endl;
        }
        else
        {
            cout << "1. Double travel time" << endl;
            cout << "2. Block road" << endl;
            cout << "Enter choice: ";
            cin >> action;

            if (action == 1)
            {
                graph[a][b] *= 2;
                graph[b][a] *= 2;
            }
            else if (action == 2)
            {
                graph[a][b] = 0;
                graph[b][a] = 0;
            }
            else
            {
                cout << "Invalid choice." << endl;
            }
        }
    }

    dijkstra(restaurant, dist, parent);

    if (dist[customer] == infinity)
    {
        cout << "Delivery not possible to this area." << endl;
    }
    else
    {
        int new_path[max_areas];

        int new_length = buildPath(
            restaurant, customer, parent, new_path
        );

        cout << "\nNew fastest route: ";
        printPath(new_path, new_length);

        cout << "New travel time: " << dist[customer] << " minutes" << endl;

        cout << "Minutes added: "
             << dist[customer] - original_time << endl;
    }

    return 0;
}
