#include<iostream>
using namespace std;

int merge(int arr[],int n,int p,int mid,int r){

    int i = p, j = mid + 1;
    int temp[10] ;int index =0;
    int count = 0;
    while (i <= mid && j <= r) {
        if (arr[i] <= arr[j]) {
            temp[index] = arr[i];
            index++;i++;
        } else {
            temp[index] = arr[j];
            j++;index++;
            count += (mid - i + 1);
        }
    }
    while (i <= mid){
        temp[index] = arr[i];
        i++;index++;
    }
    while (j <= r){
        temp[index] = arr[j];
        j++;index++;
    }
    for (int k = p; k <= r; k++)
        arr[k] = temp[k - p];

    return count;
}
int DACinversionCount(int arr[] , int n , int p , int r){

    int mid = -1;
    if (p >= r) return 0;
    if(p<r){
        mid = (p+r)/2;
    }
    //left side array
    int leftCount = DACinversionCount(arr,n,p,mid);
    //right side array
    int rightCount = DACinversionCount(arr,n,mid+1,r);
    //merge the array
    int count = merge(arr,n,p,mid,r);

    return leftCount+rightCount+count;
}

int main()
{
    int arr[5];
    cout<<"Enter Elements"<<endl;
    for(int i = 0 ; i<5;i++){
        cin>>arr[i];
    }
    
    int count = DACinversionCount(arr,5,0,4);
    cout<<"Count: "<<count<<endl;
}