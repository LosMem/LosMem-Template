// 接在二维浮点几何核后使用。有向直线保留左侧。
// 交集应为有界、非退化的凸多边形；空集、无界或退化情况返回空多边形。
// 方向向量按极角逆时针循环有序时 O(n)，否则 O(n log n)。
poly half_plane(vector<line> s)
{
	if(s.size()<3)return {};
	auto key=[](vec v)
	{
		bool h=v.y<0||(v.y==0&&v.x<0);
		return pair{h,v.y?-v.x/v.y:-INFINITY};
	};
	auto cmp=[&](const line& a,const line& b){return key(a.v)<key(b.v);};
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
		for(;l<r;i+=d)
		{
			auto &a=s[i],&b=s[i+d];
			if(!dir(a.v,b.v))return 0;
			if((t|(a*b))>0)break;
		}
		return 1;
	};
	for(const auto& t:s)
	{
		if(l<=r&&!dir(s[r].v,t.v)&&(s[r].v^t.v)>0)
		{
			if((t|s[r].s)>=0)continue;
			--r;
		}
		if(!trim(t,r,-1)||!trim(t,l,1))return {};
		s[++r]=t;
	}
	if(!trim(s[l],r,-1)||!trim(s[r],l,1)
		||r-l<2||dir(s[r].v,s[l].v)<=0)return {};
	vector<vec>a;
	a.reserve(r-l+1);
	for(int i=l;i<=r;++i)a.push_back(s[i]*s[i==r?l:i+1]);
	return {move(a)};
}
