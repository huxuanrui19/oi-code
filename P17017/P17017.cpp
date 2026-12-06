#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
const ll inf=1e18,mod=1e9+7;
int n,m,dp[N];
ll qp(ll n,ll k){
    ll sum=1;
    while(k){
        if(k&1) sum=sum*n%mod;
        n=n*n%mod;
        k>>=1;
    }
    return sum;
}
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cin>>m>>n;
    if(m>n){
        cout<<"0";
        return 0;
    }
    ll f1=1,f2=1,f3=1;
    for(int i=1;i<n;i++) f1=f1*i%mod;
    for(int i=1;i<m;i++) f2=f2*i%mod;
    for(int i=1;i<=n-m;i++) f3=f3*i%mod;
    cout<<(f1*qp(f2,mod-2)%mod*qp(f3,mod-2)%mod);
    return 0;
}