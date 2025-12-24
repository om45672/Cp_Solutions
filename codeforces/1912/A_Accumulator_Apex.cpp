#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX_LEN = 1e5 + 10;

int initialValue, numSequences, segmentLength, value;
int prefixSum[MAX_LEN], minPrefix, intervalCount;
pair<int,int> intervals[MAX_LEN];

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> initialValue >> numSequences;

    for(int seq = 1; seq <= numSequences; seq++) {
        cin >> segmentLength;
        minPrefix = 2147483647;

        for(int i = 1; i <= segmentLength; i++) {
            cin >> value;
            prefixSum[i] = prefixSum[i-1] + value;

            if(prefixSum[i] > 0) {
                intervals[++intervalCount] = {-minPrefix, prefixSum[i]};
                prefixSum[i] = 0;
            } else {
                minPrefix = min(minPrefix, prefixSum[i]);
            }
        }
    }

    sort(intervals + 1, intervals + intervalCount + 1);

    for(int i = 1; i <= intervalCount; i++) {
        int requiredValue = intervals[i].first;
        int increment = intervals[i].second;

        if(initialValue >= requiredValue) initialValue += increment;
        else break;
    }

    cout << initialValue;

    return 0;
}