#include<iostream>
#include<cmath>
using namespace std;

long long multiply(long long x , long long y){

    //base case
    if(x<10 || y<10){
        return x*y;
    }

    int n = max(to_string(x).length(),to_string(y).length());
    int m = n/2;

    long long power = pow(10,m);

    // divide x
    long long x1 = x/power;
    long long x0 = x%power;

    //divide y
    long long y1 = y/power;
    long long y0 = y%power;

    long long p1 = multiply(x1,y1);
    long long p2 = multiply(x1,y0);
    long long p3 = multiply(x0,y1);
    long long p4 = multiply(x0,y0);

    return p1*power*power + (p2+p3)*power+p4;
}

int main()
{
    long long x,y;
    cin>>x>>y;

    int product = multiply(x,y);
    cout<<"Product: "<<product<<endl;
}