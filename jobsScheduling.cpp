#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cout << "Enter number of jobs: ";
    cin >> n;

    int profit[n], deadline[n];
    char job[n];

    for (int i = 0; i < n; i++) {
        job[i] = 'A' + i;

        cout << "Enter deadline and profit for Job "
             << job[i] << ": ";
        cin >> deadline[i] >> profit[i];
    }

    //Find maximum deadline
    int maxDeadline = 0;

    for (int i = 0; i < n; i++) {
        if (deadline[i] > maxDeadline) {
            maxDeadline = deadline[i];
        }
    }

    //Sort jobs by decreasing order of the profit
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (profit[j] < profit[j + 1]) {
                swap(profit[j], profit[j + 1]);
                swap(deadline[j], deadline[j + 1]);
                swap(job[j], job[j + 1]);
            }
        }
    }

    // Create slots 
    char slot[maxDeadline + 1];

    for (int i = 0; i <= maxDeadline; i++) {
        slot[i] = '-';
    }

    int totalProfit = 0;

    //check for slot in the left side 
    for (int i = 0; i < n; i++) {
        for (int j = deadline[i]; j >= 1; j--) {
            if (slot[j] == '-') {
                slot[j] = job[i];
                totalProfit += profit[i];
                break;
            }
        }
    }

    cout << "\nJob sequence: ";

    for (int i = 1; i <= maxDeadline; i++) {
        if (slot[i] != '-') {
            cout << slot[i] << " ";
        }
    }

    cout << "\nMaximum Profit: " << totalProfit << endl;

    return 0;
}