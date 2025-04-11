#include <bits/stdc++.h>
using namespace std;

int main() {
    int h1, m1, h2, m2;
    char c; // to skip ':'

    // Input in hh:mm format
    cin >> h1 >> c >> m1;
    cin >> h2 >> c >> m2;

    // Convert to total minutes since midnight
    int start = h1 * 60 + m1;
    int end = h2 * 60 + m2;

    // Find the midpoint
    int mid = (start + end) / 2;
    int mh = mid / 60;
    int mm = mid % 60;

    // Output in hh:mm with leading zeroes
    cout << setw(2) << setfill('0') << mh << ":"
         << setw(2) << setfill('0') << mm << '\n';

    return 0;
}
