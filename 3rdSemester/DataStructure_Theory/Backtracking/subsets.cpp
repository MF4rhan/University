#include <iostream>
#include <string>
using namespace std;


void subset_unqiue(int length, int array[], int ans[], int i, int sub_size) 
{
    if (i == length) //here, 2^length = number of subsets
    {
        for (int j = 0; j < sub_size; j++)
        {
            cout << ans[j] << " ";
        }
        cout << endl;
        return;
    }
    ans[sub_size] = array[i]; //add element

    subset_unqiue(length, array, ans, i+1, sub_size+1); //include
    subset_unqiue(length, array, ans, i+1, sub_size); //exclude

}

void subset_duplicate(int length, int array[], int ans[], int i , int sub_size) //for this to work, the array MUST be sorted initially.
{
    if (i == length) //here, we are assuming we have 3 elements in the array. 2^3 = 8.
    {
        for (int j = 0; j < sub_size; j++)
        {
            cout << ans[j] << " ";
        }
        cout << endl;
        return;
    }
    ans[sub_size] = array[i]; //add element

    subset_duplicate(length, array, ans, i+1, sub_size+1); //include

    int k = i+1;
    while (k < length && array[i] == array[k]) //here we will skip the duplicate elements until unique element found
    {
        k++;
    }
    
    subset_duplicate(length, array, ans, k, sub_size); //exclude
}

int main()
{
    int unique_arr[3] = {1, 2, 3};
    int ans_unique[3];

    cout << "Unique Subsets (8 total):" << endl;
    subset_unqiue(3, unique_arr, ans_unique, 0, 0);

    int dup_arr[3] = {1, 2, 2}; // Must be sorted
    int ans_dup[3];

    cout << "Duplicate Subsets (6 total):" << endl;
    subset_duplicate(3, dup_arr, ans_dup, 0, 0);

    return 0;
}