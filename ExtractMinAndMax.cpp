#include <iostream>
using namespace std;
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
int extractMin(int heap[], int &n) {
if (n <= 0) return -1;
if (n == 1) {
n--;
return heap[0];
}
int root = heap[0];
heap[0] = heap[n - 1];
n--;
minHeapify(heap, n, 0);
return root;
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
int extractMax(int heap[], int &n) {
if (n <= 0) return -1;
if (n == 1) {
n--;
return heap[0];
}
int root = heap[0];
heap[0] = heap[n - 1];
n--;
maxHeapify(heap, n, 0);
return root;
}
int main() {
int minHeap[] = {4, 10, 8, 15, 20, 12};
int minSize = 6;
cout << "Extracted Min: " << extractMin(minHeap, minSize) << "\n";
int maxHeap[] = {20, 15, 12, 10, 8, 4};
int maxSize = 6;
cout << "Extracted Max: " << extractMax(maxHeap, maxSize) << "\n";
return 0;
}