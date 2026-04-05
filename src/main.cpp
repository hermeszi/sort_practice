#include <iostream>
#include <sstream>
#include <exception>

static void bubble_sort(int arr[], int n)
{
    for (int i = 0; i < n - 1; ++i) // n-1 passes are needed
    {
        for (int j = 0; j < n - i - 1; ++j)    // last i elements are already in place
        {
            if (arr[j] > arr[j + 1]) // swap if the element found is greater than the next element
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

static void selection_sort(int arr[], int n)
{
    for (int i = 0; i < n - 1; ++i) // n-1 passes are needed
    {
        int min_idx = i; // find the minimum element in unsorted array
        for (int j = i + 1; j < n; ++j) // first i elements are already in place
        {
            if (arr[j] < arr[min_idx]) // update min_idx if the element at j is smaller than the current minimum
            {
                min_idx = j;
            }
        }
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

static void insertion_sort(int arr[], int n)
{
    for (int i = 1; i < n; ++i) // start at 1 since the first element is considered sorted
    {
        int temp_key = arr[i]; // the current element to be compared
        int last_sorted_idx = i - 1; // index of the last element in the sorted portion
 
        while (last_sorted_idx >= 0 && arr[last_sorted_idx] > temp_key)
        {
            arr[last_sorted_idx + 1] = arr[last_sorted_idx]; // shift elements to the right to make space for temp_key
            --last_sorted_idx;
        }
        arr[last_sorted_idx + 1] = temp_key; // place temp_key in its correct position
    }
}

int main()
{
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    try
    {
        std::cout << "Original array: ";
        for (int i = 0; i < n; ++i)
        {
            std::cout << arr[i] << " ";
        }
        insertion_sort(arr, n);
        std::cout << "\nSorted array: ";
        for (int i = 0; i < n; ++i)
        {
            std::cout << arr[i] << " ";
        }
        std::cout << std::endl;
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}