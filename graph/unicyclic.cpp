#include <bits/stdc++.h>

using namespace std;

/*
无向基环森林，unicyclic t(n);t.adde(u,v);auto cyc=t.build();
点编号0..n或1..n，后者用build(1)。每个连通块恰有一个环，允许自环和重边。
每条边只加一次，最后只build一次。cyc按环序存点，不重复起点。
剥叶时fa存负的剩余度数，处理后指向父亲，环上点指向自身。
ord按子先父后存放非环点，可直接做树形DP。时间和空间均为O(n)。
*/
struct unicyclic
{
	int n;
	vector<vector<int>>g;
	vector<int>fa,ord;
	unicyclic(int n):n(n),g(n+1),fa(n+1){}
	void adde(int u,int v)
	{
		g[u].push_back(v);--fa[u];
		g[v].push_back(u);--fa[v];
	}
	void dfs(int u,vector<int>& c)
	{
		fa[u]=u;c.push_back(u);
		for(int v:g[u])if(fa[v]<0)return dfs(v,c);
	}
	auto build(int l=0)
	{
		vector<vector<int>>cyc;
		for(int u=l;u<=n;++u)if(fa[u]==-1)ord.push_back(u);
		for(size_t i=0;i<ord.size();++i)
		{
			int u=ord[i],&p=fa[u];
			for(int v:g[u])if(fa[v]<0){p=v;break;}
			if(++fa[p]==-1)ord.push_back(p);
		}
		for(int u=l;u<=n;++u)if(fa[u]<0)dfs(u,cyc.emplace_back());
		return cyc;
	}
};
