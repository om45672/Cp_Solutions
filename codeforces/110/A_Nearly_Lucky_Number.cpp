#include <bits/stdc++.h>
using namespace std;

#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define yes cout << "YES\n"
#define no cout << "NO\n"

void solve() {
    long long n;
    cin >> n;

    int countLucky = 0;
    long long temp = n;

    while (temp > 0) {
        int digit = temp % 10;
        if (digit == 4 || digit == 7) countLucky++;
        temp /= 10;
    }

    // Check if countLucky itself is a lucky number
    if (countLucky == 0) {
        no;
        return;
    }

    temp = countLucky;
    while (temp > 0) {
        int digit = temp % 10;
        if (digit != 4 && digit != 7) {
            no;
            return;
        }
        temp /= 10;
    }

    yes;
}

int main() {
    fastio();
    solve();
    return 0;
}
