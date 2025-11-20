#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;

// Define a structure for points. Using long long for coordinates 
// to prevent overflow during cross product calculations (10^6 * 10^6).
struct Point {
    long long x, y;
};

// Calculate cross product of vectors (b-a) and (c-a)
// Formula: (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x)
long long cross_product(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// Monotone Chain algorithm to compute Convex Hull
// Returns a vector of points representing the convex hull in CCW order.
vector<Point> convex_hull(vector<Point>& pts) {
    int n = pts.size();
    if (n <= 2) return pts;
    
    // Sort points by x-coordinate, then y-coordinate
    sort(pts.begin(), pts.end(), [](Point a, Point b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });
    
    vector<Point> h;
    
    // Build lower hull
    for (int i = 0; i < n; ++i) {
        while (h.size() >= 2 && cross_product(h[h.size()-2], h.back(), pts[i]) <= 0) {
            h.pop_back();
        }
        h.push_back(pts[i]);
    }
    
    // Build upper hull
    int t = h.size() + 1;
    for (int i = n - 2; i >= 0; --i) {
        while (h.size() >= t && cross_product(h[h.size()-2], h.back(), pts[i]) <= 0) {
            h.pop_back();
        }
        h.push_back(pts[i]);
    }
    
    // Remove duplicate point (the start point is added at the end by the loop logic)
    h.pop_back();
    return h;
}

int main() {
    // Optimize standard I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    double r;
    if (!(cin >> n >> r)) return 0;

    vector<Point> pts(n);
    for (int i = 0; i < n; ++i) {
        cin >> pts[i].x >> pts[i].y;
    }

    // Step 1: Compute the Convex Hull of the strawberry locations.
    vector<Point> hull = convex_hull(pts);

    // Step 2: Determine if the center of the cake (0,0) is strictly inside the convex hull.
    bool origin_strictly_inside = true;
    
    if (hull.size() < 3) {
        // A single point or a line segment (degenerate hull) has no interior area.
        // Therefore, the origin cannot be strictly inside.
        origin_strictly_inside = false;
    } else {
        // Check all edges of the hull. 
        // Since the hull is CCW, if the origin is strictly to the left of every edge, it is inside.
        // If it lies on an edge (cross product 0) or to the right (cross product < 0), it's not strictly inside.
        for (size_t i = 0; i < hull.size(); ++i) {
            Point p1 = hull[i];
            Point p2 = hull[(i + 1) % hull.size()];
            
            // The cross product of the edge vector (p1 -> p2) and the vector to the origin (p1 -> 0,0)
            // CP = (x2-x1)*(0-y1) - (y2-y1)*(0-x1) = x1*y2 - x2*y1
            long long cp = p1.x * p2.y - p1.y * p2.x;
            
            if (cp <= 0) {
                origin_strictly_inside = false;
                break;
            }
        }
    }

    double max_small_area;
    long double pi = acos(-1.0L);

    if (!origin_strictly_inside) {
        // Case A: The origin is outside the hull or on the boundary.
        // We can make a cut passing directly through the origin that keeps all points on one side (or on the line).
        // The distance from the origin to the cut is d = 0.
        // The area of the smaller piece is exactly half the area of the circle.
        max_small_area = 0.5 * pi * r * r;
    } else {
        // Case B: The origin is strictly inside the hull.
        // The cut cannot enter the hull. To maximize the empty area, the cut line must be as close to the origin as possible.
        // The closest valid lines are the lines extending the edges of the convex hull.
        // We find the minimum distance from the origin to any line defined by a hull edge.
        
        double min_dist = 1e18; // Initialize with a sufficiently large number
        
        for (size_t i = 0; i < hull.size(); ++i) {
            Point p1 = hull[i];
            Point p2 = hull[(i + 1) % hull.size()];
            
            // Calculate perpendicular distance from (0,0) to the line passing through p1 and p2.
            // Distance = |CrossProduct(p1, p2, origin)| / Distance(p1, p2)
            // Note: |CP| is 2 * Area of triangle formed by origin, p1, p2.
            
            double cp = abs(p1.x * p2.y - p1.y * p2.x);
            double dist_p1p2 = sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
            
            double dist = cp / dist_p1p2;
            if (dist < min_dist) {
                min_dist = dist;
            }
        }
        
        // Calculate the area of the circular segment formed by a chord at distance `min_dist` from the center.
        // Formula: Area = r^2 * acos(d/r) - d * sqrt(r^2 - d^2)
        if (min_dist >= r) {
            max_small_area = 0.0;
        } else {
            max_small_area = r * r * acos(min_dist / r) - min_dist * sqrt(r * r - min_dist * min_dist);
        }
    }

    cout << fixed << setprecision(10) << max_small_area << endl;

    return 0;
}