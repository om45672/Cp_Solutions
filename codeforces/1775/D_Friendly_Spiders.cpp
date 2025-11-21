#include <bits/stdc++.h>
using namespace std;
int n,a,s,t,f[600001],fa[600001];
vector <int> e[600001];
void bfs(int x)
{
	for (auto y:e[x])
	{
		if (f[x]+1 < f[y])
		{
			f[y] = f[x]+1;
			fa[y] = x;
			bfs(y);
		}
	}
}
int main()
{
	cin >> n;
	for (int i = 1;i <= n;i++)
	{
		cin >> a;
		for (int j = 2;j*j <= a;j++)
			if (a%j == 0)
			{
				a /= j;
				e[i].push_back(n+j);
				e[n+j].push_back(i);
			}
		if (a != 1)
		{
			e[i].push_back(n+a);
			e[n+a].push_back(i);
		}
	}
	memset(f,0x3f,sizeof(f));
	cin >> s >> t;
	f[t] = 0;
	bfs(t);
	if (f[s] == 0x3f3f3f3f)
	{
		cout << -1;
		return 0;
	}
	f[s] = (f[s]>>1)+1;
	cout << f[s] << '\n';
	for (;s;s = fa[fa[s]])
		cout << s << ' ';
	return 0;
}