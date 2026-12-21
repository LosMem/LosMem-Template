#include <bits/stdc++.h>

using namespace std;
using ll=long long;
using ull=unsigned long long;

/*
异或线性基，basis<T>默认使用ull。int、uint、ll、ull分别可用31、32、63、64位。
使用int或ll时，插入值和查询参数均须非负。
秩r=t.b.size()。add(x)返回秩是否增加，merge(a)合并同类型的线性基。
has(x)判断能否异或出x，允许空集。mn(x)、mx(x)求x异或任意子集后的最小、最大值。
kth(k,x)返回x异或子集后的第k小不同值，0<=k<2^r，不检查越界，x默认为0。
mask()返回主元位掩码。kth按从低到高的顺序把k的各位填入主元位。
查询保留插入顺序，可用b.resize(原秩)回滚。插入和查询O(r+1)，合并最坏O(B²)，B为位数。
b中每个基向量在此前所有基向量的主元位（最高置位）上均为0，勿随意重排。
*/
template<class T=ull>
struct basis
{
	vector<T>b;

	T mn(T x)const
	{
		for(T v:b)x=min<T>(x,x^v);
		return x;
	}
	T mx(T x=0)const{return ~mn(~x);}
	bool has(T x)const{return !mn(x);}
	bool add(T x)
	{
		x=mn(x);
		if(x)b.push_back(x);
		return x!=0;
	}
	void merge(const basis& a)
	{
		for(T v:a.b)add(v);
	}
	T mask()const
	{
		T m=0;
		for(T v:b)m|=T(1)<<__lg(v);
		return m;
	}
	T kth(T k,T x=0)const
	{
		T p=0;
		for(T m=mask();m&&k;m&=m-1,k>>=1)
			if(k&1)p|=m&-m;
		return mn(x^p)^p;
	}
};
