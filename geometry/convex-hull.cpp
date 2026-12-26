// 接在任一二维几何核后使用。
// fl = 0 只保留极点，fl = 1 保留边界上的所有不同点。
// 结果按逆时针排列，首尾不重复。全共线时按字典序返回两端点或全部不同点。
// 输入已按字典序升序排列时 O(n)，否则 O(n log n)。
poly convex_hull(vector<vec> s,int fl=0)
{
	if(!is_sorted(s.begin(),s.end()))sort(s.begin(),s.end());
	s.erase(unique(s.begin(),s.end(),
		[](vec a, vec b){return a.x==b.x&&a.y==b.y;}),s.end());
	vector<vec>d,u;
	auto add=[&](vector<vec>& q,vec t)
	{
		while(q.size()>1&&ori(q[q.size()-2],q.back(),t)<=-fl)q.pop_back();
		q.push_back(t);
	};
	for(auto t:s)add(d,t);
	for(int i=(int)s.size()-1;i>=0;--i)add(u,s[i]);
	if(d.size()==s.size()&&u.size()==s.size())return {move(d)};
	d.insert(d.end(),u.begin()+1,u.end()-1);
	return {move(d)};
}
