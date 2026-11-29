#include <iostream>
#include <string>
using namespace std;

void combination_sum_1(int length, int array[], int ans[], int i, int sub_size, int target)
{
    if (target == 0)
    {
        for (int j = 0; j < sub_size; j++)
        {
            cout << ans[j] << " ";
        }
        cout << endl;
        return;
    }

    if (target < 0 || i == length)
    {
        return;
    }

    ans[sub_size] = array[i];
    combination_sum_1(length, array, ans, i, sub_size + 1, target - array[i]); // include


    combination_sum_1(length, array, ans, i+1, sub_size, target); // exclude
}

void combination_sum_2(int length, int array[], int ans[], int i, int sub_size, int target)
{
    if (target == 0)
    {
        for (int j = 0; j < sub_size; j++)
        {
            cout << ans[j] << " ";
        }
        cout << endl;
        return;
    }

    if (target < 0 || i == length)
    {
        return;
    }

    ans[sub_size] = array[i];
    combination_sum_2(length, array, ans, i + 1, sub_size + 1, target - array[i]); // include

    int k = i + 1;
    while (k < length && array[i] == array[k])
    {
        k++;
    }

    combination_sum_2(length, array, ans, k, sub_size, target); // exclude
}