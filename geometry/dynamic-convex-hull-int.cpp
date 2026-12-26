// 接在二维整数几何核后使用。ins 插点，chk 判断点是否在凸包内（含边界）。
// 仅保留上下凸壳，重复插入无影响。坐标差、叉积及其中间乘积须在 ll 范围内。
// h 为凸包点数，插入均摊 O(log(h+1))，查询 O(log(h+1))，空间 O(h)。
struct dynamic_convex
{
	set<vec>u,d;
	static bool inside(const set<vec>&h,vec p,int z)
	{
		auto r=h.lower_bound(p);
		if(r==h.end())return 0;
		if(r==h.begin())return *r==p;
		return z*ori(*prev(r),*r,p)<=0;
	}
	static void add(set<vec>&h,vec p,int z)
	{
		auto r=h.lower_bound(p);
		if(r!=h.end()&&*r==p)return;
		if(r!=h.begin()&&r!=h.end()&&z*ori(*prev(r),*r,p)<=0)return;
		auto t=h.insert(r,p);
		auto bad=[&](auto i)
		{
			return i!=h.begin()&&next(i)!=h.end()
				&&z*ori(*prev(i),*next(i),*i)<=0;
		};
		while(r!=h.end()&&bad(r))r=h.erase(r);
		while(t!=h.begin()&&bad(prev(t)))h.erase(prev(t));
	}
	void ins(vec p)
	{
		add(u,p,1);add(d,p,-1);
	}
	bool chk(vec p)const
	{
		return inside(u,p,1)&&inside(d,p,-1);
	}
};
