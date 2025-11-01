#include <bits/stdc++.h>
#include <iomanip>
using namespace std;

void solve() {
    // Use long long to be safe, though int works for these constraints
    vector<long long> arr(4);
    for(auto& it : arr){
        double temp;
        cin >> temp;
        // FIX 1: Round correctly by adding 0.5 before casting
        it = (long long)(temp * 100.0 + 0.5); 
    }
    
    double temp_target;
    cin >> temp_target;
    
    // FIX 2: Convert the target average to an integer
    long long target_avg_int = (long long)(temp_target * 100.0 + 0.5);
    
    // FIX 3: Calculate the target *sum* using integers
    long long target_sum = target_avg_int * 3;

    sort(arr.begin(), arr.end());
    
    // All logic now uses integers (100ths of a second)
    long long sum = arr[1] + arr[2]; // Sum of the two middle times
    
    if(sum + arr[3] <= target_sum) {
        cout << "infinite";
    } else if(sum + arr[0] > target_sum) {
        // (arr[0] + arr[1] + arr[2]) is the best possible sum
        cout << "impossible";
    } else {
        // We need: sum + x <= target_sum
        // So, the max x is: target_sum - sum
        long long max_x = target_sum - sum;
        
        // FIX 4: Convert the final integer answer back to double for output
        cout << fixed << setprecision(2) << (double)max_x / 100.0;
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    t = 1;
    while (t--) {
        solve();
    }
    return 0;
}