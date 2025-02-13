#include <bits/stdc++.h>
using namespace std;

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--)
    {
        int n, d;
        cin>>n>>d;
        vector<int> arr(n);
        for (int i = 0; i < n; i++)
            cin >> arr[i];
        int first = -1;
        int last = -1;
        for (int i = 0; i < n; i++)
        {
            if (arr[i] == d){
                first = i;
            break;
            }
        }
        for (int i = n - 1; i >= 0; i--)
        {
            if (arr[i] == d){

                last = i;
            break;
            }
        }
        cout<<first<<" "<<last<<endl;
    }
    return 0;
}