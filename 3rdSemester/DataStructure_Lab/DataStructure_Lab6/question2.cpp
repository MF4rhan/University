#include <iostream>
#include <string>
using namespace std;

int n;
int stamina[20], speed[20];
int order[20];
bool used[20];
double avg;
int count = 0;

bool canRun(int a, int b)
{
    return speed[a] >= stamina[b] - stamina[a];
}

void printOrder()
{
    count++;

    for (int i = 0; i < n; i++)
    {
        cout << order[i] + 1 << " ";
    }
    cout << endl;
}

void backtrack(int pos)
{
    if (pos == n)
    {
        if (stamina[order[n - 1]] < avg || stamina[order[n - 2]] < avg)
        {
            return;
        }

        printOrder();
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (used[i])
        {
            continue;
        }

        if (pos > 0 && !canRun(order[pos - 1], i))
        {
        continue;
        }

        if (pos == n - 2 && stamina[i] < avg)
        {
            continue;
        }

        if (pos == n - 1 && stamina[i] < avg)
        {
            continue;
        }

        if (pos > 0 && canRun(i, order[pos - 1]))
        {
            continue;
        }

        order[pos] = i;
        used[i] = true;

        backtrack(pos + 1);

        used[i] = false;
    }
}

int main()
{
    cout << "Enter number of runners: ";
    cin >> n;

    int total = 0;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter stamina and speed of runner " << i + 1 << ": ";
        cin >> stamina[i] >> speed[i];
        total += stamina[i];
    }

    avg = (double)total / n;

    cout << "\nValid running orders:\n";

    backtrack(0);

    if (count == 0)
    {
        cout << "No valid running orders found." << endl;
    }

    return 0;
}