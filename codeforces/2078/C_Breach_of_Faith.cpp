// Online C++ compiler to run C++ program online
#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
 int t;
 cin>> t;
    while (t--)
    {
   int n;
   cin>>n;
   vector<int>vec(2*n);
        for (int i = 0; i < n * 2; i++)
            cin >> vec[i];
        sort(vec.begin(), vec.end());
        int s = 0;
        vector<int>ans;
        for (int i = 1; i < n; i++)
        {
            ans.push_back(vec[i]);
            ans.push_back(vec[i + n - 1]);
            s += vec[i + n - 1] - vec[i];
        }
        ans.push_back(s + vec[n * 2 - 1] + vec[0]);
        ans.push_back(vec[0]);
        cout << vec[n * 2 - 1]<<" ";
        for (int i = 0; i < n * 2; i++)
            cout<<ans[i]<<" ";
            cout<<endl;
       
    }
}