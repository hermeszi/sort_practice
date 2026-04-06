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

static void merge_halfs(int arr[], int left_half[], int left_size, int right_half[], int right_size);
static void merge_sort(int arr[], int n)
{
    if (n <= 1) // base case: an array of size 0 or 1 is already sorted
    {
        return;
    }
    int mid = n / 2;
    int *left_half = new int[mid];
    int *right_half = new int[n - mid];

    for (int i = 0; i < mid; ++i) // copy the left half of the array
    {
        left_half[i] = arr[i];
    }
    for (int i = mid; i < n; ++i) // copy the right half of the array
    {
        right_half[i - mid] = arr[i];
    }
    merge_sort(left_half, mid); // recursively sort the left half
    merge_sort(right_half, n - mid); // recursively sort the right half  
    
    // merge the sorted halves back into arr
    merge_halfs(arr, left_half, mid, right_half, n - mid);

    delete[] left_half;
    delete[] right_half;
}

static void merge_halfs(int arr[], int left_half[], int left_size, int right_half[], int right_size)
{
    int l = 0, r = 0, m = 0; // l for left_half, r for right_half, m for merged array

    while (l < left_size && r < right_size) // merge until one half is exhausted
    {
        if (left_half[l] <= right_half[r]) // if the current element in left_half is smaller or equal
        {
            arr[m] = left_half[l]; // add it to the merged array and move to the next element in left_half
            l++;
            m++;
        }
        else
        {
            arr[m] = right_half[r]; // add the current element in right_half to the merged array and move to the next element in right_half
            r++;
            m++;
        }
    }
    while (l < left_size) // if there are remaining elements in left_half, add them to the merged array
    {
        arr[m++] = left_half[l++];
    }
    while (r < right_size) // if there are remaining elements in right_half, add them to the merged array
    {
        arr[m++] = right_half[r++];
    }
}

// static int binary_search(int arr[], int low, int high, int target)
// {
//      if (low > high) return -1; // base case: target is not found
//      int mid = low + (high - low) / 2;
//      if (arr[mid] == target) return mid;
//      else if (arr[mid] > target) return binary_search(arr, low, mid - 1, target);
//      else if (arr[mid] < target) return binary_search(arr, mid + 1, high, target);
//      else return -2; // this case should never be reached, but we return -2 to indicate an unexpected error
// }

static int binary_search(int arr[], int target, int n)
{
    int low = 0;
    int high = n - 1;
    while (low <= high)
    {
        int mid = low + ((high - low) / 2);
        if (arr[mid] == target) return mid;
        else if (arr[mid] > target) high = mid - 1;
        else if (arr[mid] < target) low = mid + 1;
        else return -2; // this case should never be reached, but we return -2 to indicate an unexpected error
    }
    return -1;
}

static int lower_bound(int arr[], int n, int target)
{
    int low = 0;
    int high = n; // high is set to n instead of n-1 to allow for the case where target is greater than all elements in the array

    while (low < high) // loop until low is no longer less than high
    {
        int mid = low + (high - low) / 2; // calculate the middle index to avoid potential overflow 
        if (arr[mid] < target)  // if the middle element is less than the target, we need to search in the right half of the array
            low = mid + 1; // if the middle element is less than the target, we need to search in the right half of the array (excluding mid)
        else
            high = mid; // if the middle element is greater than or equal to the target, we need to search in the left half of the array (including mid)
    }
    return low;// low is the index of the first element that is greater than or equal to the target, or n if all elements are less than the target
}

static void binary_insertion_sort(int arr[], int n)
{
    for (int i = 1; i < n; ++i) // start at 1 since the first element is considered sorted
    {
        int temp_key = arr[i]; // the current element to be compared
        int last_sorted_idx = i - 1; // index of the last element in the sorted portion

        // find the position where temp_key should be inserted in the sorted portion using binary search
        int insert_pos = lower_bound(arr, last_sorted_idx + 1, temp_key);
        // shift elements to the right to make space for temp_key
        for (int j = last_sorted_idx; j >= insert_pos; --j)
        {            arr[j + 1] = arr[j];
        }
        arr[insert_pos] = temp_key; // place temp_key in its correct position
    }
}

int main()
{
    int arr[] = {64, 34, 25, 12, 22, 11, 90, 4, 8, 15, 42};
    int n = sizeof(arr) / sizeof(arr[0]);

    try
    {
        std::cout << "Original array: ";
        for (int i = 0; i < n; ++i)
        {
            std::cout << arr[i] << " ";
        }
        binary_insertion_sort(arr, n);
        std::cout << "\nSorted array: ";
        for (int i = 0; i < n; ++i)
        {
            std::cout << arr[i] << " ";
        }
        std::cout << std::endl;

        if (binary_search(arr, 42, n) == -1)
        {
            std::cout << "Element not found in the array." << std::endl;
        }
        else
        {
            std::cout << "Found at index: " << binary_search(arr, 42, n) << std::endl;
        }
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}