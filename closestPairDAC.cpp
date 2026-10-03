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

bool compareX(Point p1, Point p2)
{
    return p1.x < p2.x;
}

bool compareY(Point p1, Point p2)
{
    return p1.y < p2.y;
}

double stripClosest(Point strip[], int size, double d)
{
    double minDist = d;

    sort(strip, strip + size, compareY);

    for(int i = 0; i < size; i++)
    {
        for(int j = i + 1;
            j < size && (strip[j].y - strip[i].y) < minDist;
            j++)
        {
            double dist = distanceBetween(strip[i], strip[j]);

            if(dist < minDist)
            {
                minDist = dist;
            }
        }
    }

    return minDist;
}

double closestDAC(Point points[], int n)
{
    if(n == 2)
    {
        return distanceBetween(points[0], points[1]);
    }

    if(n == 3)
    {
        double d1 = distanceBetween(points[0], points[1]);
        double d2 = distanceBetween(points[1], points[2]);
        double d3 = distanceBetween(points[0], points[2]);

        return min(d1, min(d2, d3));
    }



    int mid = n / 2;

    Point midPoint = points[mid];

    double dl = closestDAC(points, mid);

    double dr = closestDAC(points + mid, n - mid);

    double d = min(dl, dr);

        Point *strip = new Point[n];

    int j = 0;

    for(int i = 0; i < n; i++)
    {
        if(abs(points[i].x - midPoint.x) < d)
        {
            strip[j] = points[i];
            j++;
        }
    }

    double stripDist = stripClosest(strip, j, d);

    delete[] strip;

    return min(d, stripDist);
}

int main()
{
    int n;

    cout << "Enter number of points: ";
    cin >> n;

    Point points[n];

    cout << "Enter coordinates:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> points[i].x >> points[i].y;
    }


    sort(points, points + n, compareX);


    double ans = closestDAC(points, n);

    cout << "Closest distance = " << ans << endl;

    return 0;
}