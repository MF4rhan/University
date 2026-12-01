
#include <iostream>
#include <string>
using namespace std;

const int max_steps = 20;

int n;
string step_name[max_steps];
int duration[max_steps];

int graph[max_steps][max_steps] = {};
int indegree[max_steps] = {};

int earliest_start[max_steps] = {};
int earliest_finish[max_steps] = {};
int predecessor[max_steps];

int queue[max_steps];
int order[max_steps];

int main()
{
    cout << "Enter number of steps: ";
    cin >> n;
    cin.ignore(1000, '\n');

    if (n < 1 || n > max_steps)
    {
        cout << "Invalid number of steps." << endl;
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "Enter step name: ";
        getline(cin, step_name[i]);

        cout << "Enter duration in hours: ";
        cin >> duration[i];
        cin.ignore(1000, '\n');

        if (duration[i] < 0)
        {
            cout << "Invalid duration." << endl;
            return 0;
        }

        predecessor[i] = -1;
    }

    int edges;

    cout << "Enter number of dependencies: ";
    cin >> edges;

    for (int i = 0; i < edges; i++)
    {
        int a, b;

        cout << "Enter dependency (a b): ";
        cin >> a >> b;

        a--;
        b--;

        if (a < 0 || a >= n || b < 0 || b >= n)
        {
            cout << "Invalid dependency." << endl;
            return 0;
        }

        if (graph[a][b] == 0)
        {
            graph[a][b] = 1;
            indegree[b]++;
        }
    }

    int front = 0;
    int rear = 0;
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (indegree[i] == 0)
        {
            queue[rear++] = i;
        }
    }

    while (front < rear)
    {
        int current = queue[front++];

        order[count++] = current;

        earliest_finish[current] =
            earliest_start[current] + duration[current];

        for (int i = 0; i < n; i++)
        {
            if (graph[current][i] == 1)
            {
                int new_start = earliest_finish[current];

                if (new_start > earliest_start[i] ||
                    predecessor[i] == -1)
                {
                    earliest_start[i] = new_start;
                    predecessor[i] = current;
                }

                indegree[i]--;

                if (indegree[i] == 0)
                {
                    queue[rear++] = i;
                }
            }
        }
    }

    if (count != n)
    {
        cout << "Invalid production plan." << endl;
        return 0;
    }

    cout << "\nValid production order:\n";

    for (int i = 0; i < n; i++)
    {
        cout << step_name[order[i]] << endl;
    }

    int total_hours = 0;
    int last_step = 0;

    cout << "\nStep\t\tStart\tFinish\n";

    for (int i = 0; i < n; i++)
    {
        int current = order[i];

        cout << step_name[current] << "\t\t"
             << earliest_start[current] << "\t"
             << earliest_finish[current] << endl;

        if (earliest_finish[current] > total_hours)
        {
            total_hours = earliest_finish[current];
            last_step = current;
        }
    }

    int path[max_steps];
    int length = 0;

    int current = last_step;

    while (current != -1)
    {
        path[length++] = current;
        current = predecessor[current];
    }

    cout << "\nMinimum hours: " << total_hours << endl;

    cout << "Critical path: ";

    for (int i = length - 1; i >= 0; i--)
    {
        cout << step_name[path[i]];

        if (i > 0)
        {
            cout << " -> ";
        }
    }

    cout << endl;

    return 0;
}
