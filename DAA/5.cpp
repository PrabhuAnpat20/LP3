#include <iostream>
#include <vector>
#include <cstdlib> // for rand()
#include <ctime>   // for srand(time(0))
using namespace std;

int quickSwaps = 0;
int randomSwaps = 0;

int partition(int arr[], int low, int high, int &swapCount)
{
    int pivot = arr[low];
    int i = low;
    int j = high;

    while (i < j)
    {
        while (arr[i] <= pivot && i < high)
            i++;
        while (arr[j] > pivot && j > 0)
            j--;
        if (i < j)
        {
            swap(arr[i], arr[j]);
            swapCount++;
        }
    }

    swap(arr[low], arr[j]);
    swapCount++;
    return j;
}

void quickSort(int arr[], int low, int high, int &swapCount)
{
    if (low < high)
    {
        int p = partition(arr, low, high, swapCount);
        quickSort(arr, low, p - 1, swapCount);
        quickSort(arr, p + 1, high, swapCount);
    }
}

void randomisedQuickSort(int arr[], int low, int high, int &swapCount)
{
    if (low < high)
    {
        int randomIndex = low + rand() % (high - low + 1);
        swap(arr[low], arr[randomIndex]);
        swapCount++;

        int p = partition(arr, low, high, swapCount);
        randomisedQuickSort(arr, low, p - 1, swapCount);
        randomisedQuickSort(arr, p + 1, high, swapCount);
    }
}

int main()
{
    srand(time(0)); // seed random number generator

    int arr1[] = {54, 14, 5, 74};
    int arr2[] = {54, 14, 5, 74};
    int n = 4;

    // Normal QuickSort
    quickSort(arr1, 0, n - 1, quickSwaps);

    // Randomized QuickSort
    randomisedQuickSort(arr2, 0, n - 1, randomSwaps);

    // Output
    cout << "\nNormal QuickSort result: ";
    for (int i = 0; i < n; i++)
        cout << arr1[i] << " ";

    cout << "\nRandomized QuickSort result: ";
    for (int i = 0; i < n; i++)
        cout << arr2[i] << " ";

    cout << "\n\n--- Comparison Table ---";
    cout << "\nAlgorithm\t\tNo. of Swaps";
    cout << "\nQuickSort\t\t" << quickSwaps;
    cout << "\nRandomized QuickSort\t" << randomSwaps << endl;

    return 0;
}
