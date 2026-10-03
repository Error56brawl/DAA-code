#include <iostream>
using namespace std;
void decreaseKey(int arr[], int size, int index, int newValue)
{
if (newValue > arr[index])
{
cout << "New value must be smaller!\n";
return;
}
arr[index] = newValue;
// Heapify Up
while (index > 0)
{
int parent = (index - 1) / 2;
if (arr[parent] <= arr[index])
break;
swap(arr[parent], arr[index]);
index = parent;
}
}
void increaseKey(int arr[], int size, int index, int newValue)
{
if (newValue < arr[index])
{
cout << "New value must be larger!\n";
return;
}
arr[index] = newValue;
// Heapify Down
while (true)
{
int left = 2 * index + 1;

int right = 2 * index + 2;
int smallest = index;
if (left < size && arr[left] < arr[smallest])
smallest = left;
if (right < size && arr[right] < arr[smallest])
smallest = right;
if (smallest == index)
break;
swap(arr[index], arr[smallest]);
index = smallest;
}
}
void display(int arr[], int size)
{
for (int i = 0; i < size; i++)
cout << arr[i] << " ";
cout << endl;
}
int main()
{
int arr[] = {10, 20, 30, 40, 50, 60};
int size = 6;
cout << "Original Min Heap: ";
display(arr, size);

decreaseKey(arr, size, 4, 5);
cout << "After Decrease-Key: ";
display(arr, size);

increaseKey(arr, size, 1, 45);

cout << "After Increase-Key: ";
display(arr, size);
return 0;
}