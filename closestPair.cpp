#include <iostream>
#include <cmath>
#include <algorithm>
#include <cfloat>
using namespace std;

struct Point
{
    double x, y;
};

double distanceBetween(Point p1, Point p2)
{
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) +
                (p1.y - p2.y) * (p1.y - p2.y));
}

double bruteForce(Point points[], int n)
{
    double minDist = DBL_MAX;

    for(int i = 0; i < n; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            double dist = distanceBetween(points[i], points[j]);

            if(dist < minDist)
            {
                minDist = dist;
            }
        }
    }

    return minDist;
}

int main()
{
    int n;

    cout << "Enter number of points: ";
    cin >> n;
    Point *points = new Point[n];

    cout << "Enter x and y coordinates:\n";

    for(int i = 0; i < n; i++)
    {
        cout << "Point " << i + 1 << ": ";
        cin >> points[i].x >> points[i].y;
    }

    cout << "\nMinimum Distance = " << bruteForce(points, n);

     delete[] points;
}