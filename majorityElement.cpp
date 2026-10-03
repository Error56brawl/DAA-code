#include<iostream>
using namespace std;

int bruteForceMajority(int arr[] , int n){
    for(int i = 0 ; i < n ; i++){
        int count = 0;
        for(int j = 0 ; j < n ; j++){
            if(arr[i] == arr[j]){
                count++;
            }
        }
        if(count > n/2){
            return arr[i];
        }
        count = 0;
    }
    return -1;
}

int DACmajority(int arr[] , int low , int high){

    //base case
    if(low >= high){
        return arr[low];
    }

    int mid = -1;
    if(high > low){
        mid = (high+low)/2;
    }

    int leftMajor = DACmajority(arr,low,mid);
    int rightMajor = DACmajority(arr,mid+1,high);

    //if both sides major are same then that is the majority number 
    if(leftMajor == rightMajor){
        return leftMajor;
    }

    // if they are not equal then we check using array that which element can be major 
    int leftCount = 0 , rightCount = 0;
    for(int i = low ; i < high; i++){
        if(arr[i] == leftMajor){
            leftCount++;
        }
        if(arr[i] == rightMajor){
            rightCount++;
        }
    }

    //we compare the major element from right and left which is greater 
    if(leftCount > rightCount){
        return leftMajor;
    }
    else{
        return rightMajor;
    }

}

int main()
{
    int arr[10] = {8,2,3,4,8,8,5,8,8,8};
    int ans = DACmajority(arr,0,10);
    cout<<"Majority ELement: "<<ans;
}