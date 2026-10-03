#include<iostream>
using namespace std;

int fractionalKnackSack(int weight[],int profit[],int n , int capacity){

    //finding the ratio of profit by weight
    float ratio[n];
    for(int i = 0; i<n ; i++){
       ratio[i] = float(profit[i]/weight[i]); 
    }

    //sorting in decreasing order using ratio 
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (ratio[j] < ratio[j + 1]) {

                // Swap ratip
                double temp = ratio[j];
                ratio[j] = ratio[j + 1];
                ratio[j + 1] = temp;

                // Swap porfit
                int tempProfit = profit[j];
                profit[j] = profit[j + 1];
                profit[j + 1] = tempProfit;

                // Swap weight
                int tempWeight = weight[j];
                weight[j] = weight[j + 1];
                weight[j + 1] = tempWeight;
            }
        }
    }

    double maxValue = 0;
    for (int i = 0; i < n; i++) {

        if (weight[i] <= capacity) {
            capacity -= weight[i];
            maxValue += profit[i];
        }
        else {
            maxValue += ratio[i] * capacity;
            capacity = 0;
            break;
        }
    }
    return maxValue;
}

int main()
{
    int weight[5];
    int profit[5];

    int n = 5;
    int capacity;
    cin>>capacity;
    for(int i=0;i<5;i++){
        cout<<"Enter the weight and profit:";
        cin>>weight[i]>>profit[i];
    }
    int ans = fractionalKnackSack(weight,profit,n,capacity);
    cout<<ans;
}

