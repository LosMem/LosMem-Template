#include <bits/stdc++.h>

using namespace std;

/*
Tarjan边双连通分量：EBCC t(n);t.adde(u,v);auto bel=t.ebcc();
点编号0..n，n为最大编号；使用1..n时调用ebcc(1)。
每条无向边只adde一次，内部双向加边；支持重边、自环和非连通图。
DFS只跳过一次父点，其余重边正常参与low更新。
先完成加边，再调用一次ebcc。
返回bel数组，bel[u]为u所属分量，编号1..tot，tot为分量数。
删除所有桥后得到各分量，孤立点单独成分；原边u-v为桥当且仅当bel[u]!=bel[v]。
时间O(n+m)，空间O(n+m)。
*/
struct EBCC
{
	int n,cnt=0,tot=0;
	vector<vector<int>>g;
	vector<int>dfn,low,bel,st;
	EBCC(int n):n(n),g(n+1),dfn(n+1),low(n+1),bel(n+1){}
	void adde(int u,int v)
	{
		g[u].push_back(v);
		g[v].push_back(u);
	}
	void dfs(int u,int p)
	{
		dfn[u]=low[u]=++cnt;
		st.push_back(u);
		for(auto v:g[u])
			if(!dfn[v])
			{
				dfs(v,u);
				low[u]=min(low[u],low[v]);
			}
			else if(v==p)p=-1;
			else low[u]=min(low[u],dfn[v]);
		if(low[u]==dfn[u])
		{
			++tot;
			int v;
			do
			{
				v=st.back();st.pop_back();
				bel[v]=tot;
			}while(v!=u);
		}
	}
	vector<int> ebcc(int l=0)
	{
		for(int u=l;u<=n;++u)
			if(!dfn[u])dfs(u,-1);
		return bel;
	}
};
