#include<iostream>
using namespace std;
void bruteInversionCount(int arr[] , int n , int count){
    for(int i = 0 ; i < n-1 ; i++){
        int first = arr[i];
        for(int j = i+1 ; j < n ; j++){
            int second = arr[j];
            if(first > second){
                cout<<"("<<first<<","<<second<<")"<<" ";
                count++;
            }
        }
    }
    cout<<endl;
    cout<<"Iverseion count: "<<count;
}

int main()
{
    int arr[5];
    cout<<"Enter Elements"<<endl;
    for(int i = 0 ; i<5;i++){
        cin>>arr[i];
    }
    bruteInversionCount(arr,5,0);
}