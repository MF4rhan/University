
#include <iostream>
#include <string>
using namespace std;

const int max_rows = 10;
const int max_cols = 10;

int n, m;
int people_matrix[max_rows][max_cols];
int rescue_matrix[max_rows][max_cols];

bool row_has_people[max_rows];
bool row_selected[max_rows];

bool selected[max_rows][max_cols];
bool best_selected[max_rows][max_cols];

int capacity;
int high_risk_limit;

int best_people = -1;
int best_units = 0;
int best_high_count = 0;

bool found = false;

bool canStillMeetRows(int pos)
{
    for (int row = 0; row < n; row++)
    {
        if (row_has_people[row] && !row_selected[row])
        {
            bool possible = false;

            for (int index = pos; index < n * m; index++)
            {
                int r = index / m;
                int c = index % m;

                if (r == row && people_matrix[r][c] > 0 && rescue_matrix[r][c] >= 0)
                {
                    possible = true;
                    break;
                }
            }

            if (!possible)
            {
                return false;
            }
        }
    }

    return true;
}

void saveSolution(int rescued_people, int used_units, int high_count)
{
    found = true;
    best_people = rescued_people;
    best_units = used_units;
    best_high_count = high_count;

    for (int row = 0; row < n; row++)
    {
        for (int col = 0; col < m; col++)
        {
            best_selected[row][col] = selected[row][col];
        }
    }
}

void backtrack(int pos, int rescued_people, int used_units, int high_count)
{
    if (used_units > capacity || !canStillMeetRows(pos))
    {
        return;
    }

    if (pos == n * m)
    {
        if (rescued_people > best_people)
        {
            saveSolution(rescued_people, used_units, high_count);
        }

        return;
    }

    int row = pos / m;
    int col = pos % m;

    if (people_matrix[row][col] > 0 && rescue_matrix[row][col] >= 0)
    {
        bool is_high_risk = people_matrix[row][col] >= high_risk_limit;

        int extra_units = 0;

        if (is_high_risk)
        {
            extra_units = high_count;
        }

        int required_units = rescue_matrix[row][col] + extra_units;

        if (used_units + required_units <= capacity)
        {
            bool old_row_selected = row_selected[row];

            selected[row][col] = true;
            row_selected[row] = true;

            backtrack(
                pos + 1,
                rescued_people + people_matrix[row][col],
                used_units + required_units,
                high_count + (is_high_risk ? 1 : 0)
            );

            selected[row][col] = false;
            row_selected[row] = old_row_selected;
        }
    }

    backtrack(pos + 1, rescued_people, used_units, high_count);
}

int main()
{
    cout << "Enter rows and columns: ";
    cin >> n >> m;

    if (n < 1 || n > max_rows || m < 1 || m > max_cols)
    {
        cout << "Invalid matrix dimensions." << endl;
        return 0;
    }

    cout << "Enter people matrix:" << endl;

    for (int row = 0; row < n; row++)
    {
        row_has_people[row] = false;

        for (int col = 0; col < m; col++)
        {
            cin >> people_matrix[row][col];

            if (people_matrix[row][col] > 0)
            {
                row_has_people[row] = true;
            }
        }
    }

    cout << "Enter rescue units matrix:" << endl;

    for (int row = 0; row < n; row++)
    {
        for (int col = 0; col < m; col++)
        {
            cin >> rescue_matrix[row][col];
        }
    }

    cout << "Enter team's rescue unit capacity: ";
    cin >> capacity;

    cout << "Enter minimum people count for a high-risk area: ";
    cin >> high_risk_limit;

    if (capacity < 0 || high_risk_limit < 1)
    {
        cout << "Invalid capacity or high-risk limit." << endl;
        return 0;
    }

    backtrack(0, 0, 0, 0);

    if (!found)
    {
        cout << "No valid allocation exists." << endl;
        return 0;
    }

    cout << endl << "Selected areas (row, column):" << endl;

    for (int row = 0; row < n; row++)
    {
        for (int col = 0; col < m; col++)
        {
            if (best_selected[row][col])
            {
                cout << "(" << row + 1 << ", " << col + 1 << ") - "
                     << people_matrix[row][col] << " people, "
                     << rescue_matrix[row][col] << " rescue units" << endl;
            }
        }
    }

    int additional_units = best_high_count * (best_high_count - 1) / 2;

    cout << endl << "Total people rescued: " << best_people << endl;
    cout << "Additional high-risk units: " << additional_units << endl;
    cout << "Total rescue units used: " << best_units << endl;
    cout << "Remaining rescue units: " << capacity - best_units << endl;

    return 0;
}
