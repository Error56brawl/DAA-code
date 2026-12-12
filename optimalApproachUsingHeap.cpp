#include <iostream>
#include <queue>
using namespace std;


int optimalMerge(int files[], int n) {


    priority_queue<int, vector<int>, greater<int>> minHeap;


    for (int i = 0; i < n; i++) {
        minHeap.push(files[i]);
    }


    int totalCost = 0;


    while (minHeap.size() > 1) {


        int first = minHeap.top();
        minHeap.pop();


        int second = minHeap.top();
        minHeap.pop();


        int merged = first + second;


        totalCost += merged;


        minHeap.push(merged);


    }


    return totalCost;
}


int main() {


    int files[] = {10, 20, 30, 40};


    int n = 4;


    int cost = optimalMerge(files, n);


    cout << "\nMinimum Total Merge Cost = "
         << cost << endl;


    return 0;
}
