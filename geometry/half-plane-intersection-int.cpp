// 接在二维整数几何核后使用。有向直线保留左侧。
// 交集应为有界、非退化的凸多边形；空集、无界或退化情况返回空数组。
// 方向向量按极角逆时针循环有序时 O(n)，否则 O(n log n)。
vector<rvec> half_plane(vector<line> s)
{
	if(s.size()<3)return {};
	auto hf=[](vec v){return v.y<0||(v.y==0&&v.x<0);};
	auto cmp=[&](const line& a,const line& b)
	{
		return hf(a.v)!=hf(b.v)?!hf(a.v):a.v*b.v>0;
	};
	auto it=is_sorted_until(s.begin(),s.end(),cmp);
	if(it!=s.end())
	{
		if(!cmp(s.front(),s.back())&&is_sorted(it,s.end(),cmp))
			rotate(s.begin(),it,s.end());
		else sort(s.begin(),s.end(),cmp);
	}
	int l=0,r=-1;
	auto trim=[&](const line& t,int& i,int d)
	{
		while(l<r&&(t|(s[i]*s[i+d]))<=0)i+=d;
	};
	for(const auto& t:s)
	{
		if(l<=r&&!dir(s[r].v,t.v)&&(s[r].v^t.v)>0)
		{
			if((t|s[r].s)>=0)continue;
			--r;
		}
		trim(t,r,-1);trim(t,l,1);
		if(l<=r&&!dir(s[r].v,t.v))return {};
		s[++r]=t;
	}
	trim(s[l],r,-1);trim(s[r],l,1);
	if(r-l<2||dir(s[r].v,s[l].v)<=0)return {};
	vector<rvec>a;
	a.reserve(r-l+1);
	for(int i=l;i<=r;++i)a.push_back(s[i]*s[i==r?l:i+1]);
	return a;
}
