// 接在二维浮点几何核后使用。ins 插点，chk 判断点是否在凸包内（含边界）。
// 维护凸壳直接比较叉积与 0，查询边界使用 eps。all 按坐标精确去重。
// 插入均摊 O(log n)，查询 O(log n)，空间 O(n)。
struct dynamic_convex
{
	set<vec>u,d,all;
	static bool inside(const set<vec>&h,vec p,int z)
	{
		auto r=h.lower_bound(p);
		if(r==h.end())return !h.empty()&&*h.rbegin()==p;
		if(r==h.begin())return *r==p;
		seg e{*prev(r),*r};
		return z*((e.s-p)*(e.t-p))<=0||(e&p);
	}
	static void add(set<vec>&h,vec p,int z)
	{
		auto r=h.lower_bound(p);
		auto side=[&](vec a,vec b,vec q){return z*((a-q)*(b-q));};
		if(r!=h.begin()&&r!=h.end()&&side(*prev(r),*r,p)<=0)return;
		auto t=h.insert(r,p);
		auto bad=[&](auto i)
		{
			return i!=h.begin()&&next(i)!=h.end()
				&&side(*prev(i),*next(i),*i)<=0;
		};
		while(r!=h.end()&&bad(r))r=h.erase(r);
		while(t!=h.begin()&&bad(prev(t)))h.erase(prev(t));
	}
	void ins(vec p)
	{
		if(!all.insert(p).second)return;
		add(u,p,1);add(d,p,-1);
	}
	bool chk(vec p)const
	{
		return (inside(u,p,1)&&inside(d,p,-1))||all.count(p);
	}
};
