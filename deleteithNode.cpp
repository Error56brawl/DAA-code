#include <iostream>
using namespace std;
const int INF = 2147483647; // Max value for a 32-bit signed int
void manualSwap(int &a, int &b) {
int temp = a;
a = b;
b = temp;
}

void minHeapify(int heap[], int n, int i) {
int smallest = i;
int left = 2 * i + 1;
int right = 2 * i + 2;
if (left < n && heap[left] < heap[smallest]) smallest = left;
if (right < n && heap[right] < heap[smallest]) smallest = right;
if (smallest != i) {
manualSwap(heap[i], heap[smallest]);
minHeapify(heap, n, smallest);
}

}
void decreaseKey(int heap[], int i, int newVal) {
heap[i] = newVal;
while (i != 0 && heap[(i - 1) / 2] > heap[i]) {
manualSwap(heap[i], heap[(i - 1) / 2]);
i = (i - 1) / 2;
}
}
void extractMin(int heap[], int &n) {
if (n <= 0) return;
heap[0] = heap[n - 1];
n--;
minHeapify(heap, n, 0);
}
void deleteNodeMinHeap(int heap[], int &n, int i) {
if (i < 0 || i >= n) {
cout << "Invalid index!\n";
return;
}
decreaseKey(heap, i, -INF); 
extractMin(heap, n);
}

void maxHeapify(int heap[], int n, int i) {
int largest = i;
int left = 2 * i + 1;
int right = 2 * i + 2;
if (left < n && heap[left] > heap[largest]) largest = left;
if (right < n && heap[right] > heap[largest]) largest = right;
if (largest != i) {
manualSwap(heap[i], heap[largest]);
maxHeapify(heap, n, largest);
}
}
void increaseKey(int heap[], int i, int newVal) {
heap[i] = newVal;

while (i != 0 && heap[(i - 1) / 2] < heap[i]) {
manualSwap(heap[i], heap[(i - 1) / 2]);
i = (i - 1) / 2;
}
}
void extractMax(int heap[], int &n) {
if (n <= 0) return;
heap[0] = heap[n - 1];
n--;
maxHeapify(heap, n, 0);
}
void deleteNodeMaxHeap(int heap[], int &n, int i) {
if (i < 0 || i >= n) {
cout << "Invalid index!\n";
return;
}
increaseKey(heap, i, INF); 
extractMax(heap, n); 
}
int main() {
int n;
cout << "Enter number of elements in Min-Heap: ";
cin >> n;
int minHeap[100];
cout << "Enter " << n << " elements of a valid Min-Heap:\n";
for (int i = 0; i < n; i++) {
cin >> minHeap[i];
}
int delIndex;
cout << "Enter index to delete: ";
cin >> delIndex;
deleteNodeMinHeap(minHeap, n, delIndex);
cout << "Min-Heap after deletion: ";
for (int i = 0; i < n; i++) {
cout << minHeap[i] << " ";
}

cout << "\n";
return 0;
}