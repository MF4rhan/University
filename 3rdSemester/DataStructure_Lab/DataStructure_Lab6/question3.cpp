
#include <iostream>
#include <string>
using namespace std;

const int max_students = 20;

int n, threshold;
string name[max_students];
int meal[max_students];
int priority[max_students];
int min_tokens[max_students], max_tokens[max_students];
int allocation[max_students];
int final_allocation[max_students];

int base_tokens[3];
int category_limit[3];
int category_total[3];
int current_budget[3];
int extra_tokens[3];

int final_category_total[3];
int final_extra[3];

bool restricted[max_students][max_students] = {};
bool found = false;

int emergency_used = 0;
int final_emergency_used = 0;

string meal_names[3] = {"Breakfast", "Lunch", "Dinner"};

void saveSolution()
{
    found = true;

    for (int i = 0; i < n; i++)
    {
        final_allocation[i] = allocation[i];
    }

    for (int i = 0; i < 3; i++)
    {
        final_category_total[i] = category_total[i];
        final_extra[i] = extra_tokens[i];

        if (category_total[i] > base_tokens[i])
        {
            final_emergency_used += category_total[i] - base_tokens[i];
        }
    }
}

void backtrack(int pos, int high_total, int low_total, bool has_min, bool has_max)
{
    if (found)
    {
        return;
    }

    if (pos == n)
    {
        if (has_min && has_max && high_total >= low_total + threshold)
        {
            saveSolution();
        }

        return;
    }

    int c = meal[pos];

    for (int tokens = min_tokens[pos]; tokens <= max_tokens[pos]; tokens++)
    {
        if (category_total[c] + tokens > current_budget[c])
        {
            continue;
        }

        if (category_total[c] + tokens > category_limit[c])
        {
            continue;
        }

        bool valid = true;

        for (int j = 0; j < pos; j++)
        {
            if (meal[pos] == meal[j] && tokens == allocation[j])
            {
                valid = false;
                break;
            }

            if (restricted[pos][j] && tokens == allocation[j])
            {
                valid = false;
                break;
            }

            if (priority[pos] > priority[j] && tokens < allocation[j])
            {
                valid = false;
                break;
            }

            if (priority[pos] < priority[j] && tokens > allocation[j])
            {
                valid = false;
                break;
            }
        }

        if (!valid)
        {
            continue;
        }

        allocation[pos] = tokens;
        category_total[c] += tokens;

        int next_high = high_total;
        int next_low = low_total;

        if (priority[pos] == 1)
        {
            next_high += tokens;
        }
        else
        {
            next_low += tokens;
        }

        backtrack(
            pos + 1,
            next_high,
            next_low,
            has_min || tokens == min_tokens[pos],
            has_max || tokens == max_tokens[pos]
        );

        category_total[c] -= tokens;

        if (found)
        {
            return;
        }
    }
}

int main()
{
    cout << "Enter number of students (maximum 20): ";
    cin >> n;

    if (n < 1 || n > max_students)
    {
        cout << "Invalid number of students." << endl;
        return 0;
    }

    for (int i = 0; i < 3; i++)
    {
        cout << "Enter available and maximum allowed tokens for "
             << meal_names[i] << ": ";
        cin >> base_tokens[i] >> category_limit[i];

        if (base_tokens[i] < 0 || category_limit[i] < 0)
        {
            cout << "Invalid token limits." << endl;
            return 0;
        }
    }

    int total_max = 0;

    for (int i = 0; i < n; i++)
    {
        int category;

        cout << "\nEnter student name, meal category (1-3), priority (1=High, 0=Low), minimum and maximum tokens: ";
        cin >> name[i] >> category >> priority[i]
            >> min_tokens[i] >> max_tokens[i];

        if (category < 1 || category > 3 ||
            (priority[i] != 0 && priority[i] != 1) ||
            min_tokens[i] < 0 || max_tokens[i] < min_tokens[i])
        {
            cout << "Invalid student information." << endl;
            return 0;
        }

        meal[i] = category - 1;
        total_max += max_tokens[i];
    }

    cout << "\nEnter priority difference threshold: ";
    cin >> threshold;

    if (threshold < 0)
    {
        cout << "Invalid threshold." << endl;
        return 0;
    }

    int pairs;

    cout << "\nEnter number of restricted student pairs: ";
    cin >> pairs;

    if (pairs < 0 || pairs > n * (n - 1) / 2)
    {
        cout << "Invalid number of pairs." << endl;
        return 0;
    }

    for (int i = 0; i < pairs; i++)
    {
        int a, b;

        cout << "Enter restricted student IDs: ";
        cin >> a >> b;

        if (a < 1 || a > n || b < 1 || b > n || a == b)
        {
            cout << "Invalid student IDs." << endl;
            return 0;
        }

        restricted[a - 1][b - 1] = true;
        restricted[b - 1][a - 1] = true;
    }

    for (int emergency = 0; emergency <= total_max && !found; emergency++)
    {
        for (int extra_b = 0; extra_b <= emergency && !found; extra_b++)
        {
            for (int extra_l = 0; extra_l <= emergency - extra_b && !found; extra_l++)
            {
                int extra_d = emergency - extra_b - extra_l;

                extra_tokens[0] = extra_b;
                extra_tokens[1] = extra_l;
                extra_tokens[2] = extra_d;

                for (int i = 0; i < 3; i++)
                {
                    current_budget[i] = base_tokens[i] + extra_tokens[i];
                    category_total[i] = 0;
                }

                backtrack(0, 0, 0, false, false);
            }
        }
    }

    if (!found)
    {
        cout << "\nNo valid allocation found." << endl;
        return 0;
    }

    cout << "\n===== FINAL TOKEN ALLOCATION =====\n";

    for (int i = 0; i < n; i++)
    {
        cout << name[i] << " (" << meal_names[meal[i]] << ", ";

        if (priority[i] == 1)
        {
            cout << "High Priority";
        }
        else
        {
            cout << "Low Priority";
        }

        cout << "): " << final_allocation[i] << " tokens" << endl;
    }

    cout << "\n===== CATEGORY TOTALS =====\n";

    for (int i = 0; i < 3; i++)
    {
        cout << meal_names[i] << ": "
             << final_category_total[i] << " allocated, "
             << base_tokens[i] + final_extra[i] << " available, "
             << base_tokens[i] + final_extra[i] - final_category_total[i]
             << " unused" << endl;
    }

    cout << "\nEmergency tokens used: " << final_emergency_used << endl;

    cout << "Unused tokens: ";

    int unused = 0;

    for (int i = 0; i < 3; i++)
    {
        unused += base_tokens[i] + final_extra[i] - final_category_total[i];
    }

    cout << unused << endl;

    return 0;
}
