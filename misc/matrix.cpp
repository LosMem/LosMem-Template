#include <bits/stdc++.h>
#include <cassert>

typedef long long ll;

using namespace std;

/*
取模矩阵：using mat=matrix<998244353>;mat a(n,m);方阵可写mat a(n)。
使用0下标，元素须在[0,P)内；P>1，不要求为质数。
a*b要求a.m==b.n；pow(k)要求方阵且k>=0，零次幂返回单位阵。
n*m乘m*p时间O(nmp)；方阵快速幂O(n^3 log k)，零次幂O(n^2)。
*/
template<int P>
struct matrix
{
	int n,m;
	vector<vector<int>>a;
	matrix(int n,int m):n(n),m(m),a(n,vector<int>(m)){}
	matrix(int n):matrix(n,n){}
	vector<int>& operator[](int i){return a[i];}
	const vector<int>& operator[](int i)const{return a[i];}

	matrix operator*(const matrix& b)const
	{
		assert(m==b.n);
		matrix c(n,b.m);
		for(int i=0;i<n;++i)
			for(int k=0;k<m;++k)
				if(a[i][k])
					for(int j=0;j<b.m;++j)
						c[i][j]=(c[i][j]+1ll*a[i][k]*b[k][j])%P;
		return c;
	}
	matrix pow(ll k)const
	{
		assert(n==m&&k>=0);
		matrix x=*this,r(n);
		for(int i=0;i<n;++i)r[i][i]=1;
		while(k)
		{
			if(k&1)r=r*x;
			k>>=1;
			if(k)x=x*x;
		}
		return r;
	}
};
