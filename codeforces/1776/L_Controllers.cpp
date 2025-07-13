#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int main()
{
    ll t;
    // cin>>t;
    t=1;
    while (t--)
    {
        ll n;
        cin>>n;
        string str;
        cin>>str;
        str='T'+str;
        ll po=0;
        ll ne=0;
        for (ll i=1;i<=n;i++)
        {
            if (str[i]=='+')
            {
                po++;
            } else 
            {
                ne++;
            }
        }
        ll q;
        cin>>q;
        while (q--)
        {
            ll a,b;
            cin>>a>>b;
            if (a==b && po != ne)
            {
                cout<<"NO"<<"\n";
                continue;
            } else if (a==b && po == ne)
            {
                cout<<"YES"<<"\n";
                continue;
            }
            if ((b*(ne-po))%(a-b) != 0)
            {
                cout<<"NO"<<"\n";
                continue;
            }
            if ((b*(ne-po))/(a-b)>=(-1)*ne && (b*(ne-po))/(a-b)<=po)
            {
                cout<<"YES"<<"\n";
            } else 
            {
                cout<<"NO"<<"\n";
            }
        }
    }

    return 0;
}