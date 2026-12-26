// 接在任一二维几何核后使用。
// 要求 P、Q 均为非退化凸多边形，顶点按逆时针排列且首尾不重复。
// 从字典序最小点开始逆时针输出，保留共线点。时间 O(n+m)，额外空间 O(1)。
poly minkowski(const poly& P,const poly& Q)
{
	const auto &a=P.a,&b=Q.a;
	int n=a.size(),m=b.size();
	if(!n||!m)return {};
	int i=min_element(a.begin(),a.end())-a.begin();
	int j=min_element(b.begin(),b.end())-b.begin();
	poly c;
	c.a.reserve(n+m);
	for(int x=n,y=m;x||y;)
	{
		c.a.push_back(a[i]+b[j]);
		int u=i+1==n?0:i+1,v=j+1==m?0:j+1;
		if(!y||(x&&(a[u]-a[i])*(b[v]-b[j])>=0))i=u,--x;
		else j=v,--y;
	}
	return c;
}
