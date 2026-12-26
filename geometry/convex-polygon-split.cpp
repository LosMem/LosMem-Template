// 接在二维浮点几何核后使用。
// 用直线分割凸多边形，顶点按边界顺序排列；返回值分别为 (l|p)>=0 与 <=0 两侧。
// 切线或共边时零面积部分为空，退化或非凸输入不保证正确。
// 保持原多边形的环绕方向，时间和额外空间均为 O(n)。
pair<poly,poly> split(const poly& P,line l)
{
	int n=P.a.size(),fl=0,fr=0;
	vector<int>b(n);
	for(int i=0;i<n;++i)
	{
		b[i]=l|P.a[i];
		fl+=b[i]>0;fr+=b[i]<0;
	}
	if(!fr)return {P,{}};
	if(!fl)return {{},P};
	poly A,B;
	A.a.reserve(n-fr+2);B.a.reserve(n-fl+2);
	for(int i=0,j=n-1;i<n;j=i,++i)
	{
		if(b[i]*b[j]<0)
		{
			vec t=~seg{P.a[j],P.a[i]}*l;
			A.a.push_back(t);B.a.push_back(t);
		}
		if(b[i]>=0)A.a.push_back(P.a[i]);
		if(b[i]<=0)B.a.push_back(P.a[i]);
	}
	return {move(A),move(B)};
}
