#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
const ll inf=1e18;
ll mod;
ll cnt,pri[N],vis[N],mu[N],f[N],fprod[N],finv[N];
ll qp(ll n,ll k){
    ll sum=1;
    while(k){
        if(k&1) sum=sum*n%mod;
        n=n*n%mod;
        k>>=1;
    }
    return sum;
}
ll fac[N],invi[N];
void init(){
    //getfac and invi
    fac[0]=1;for(int i=1;i<N;i++) fac[i]=fac[i-1]*i%mod;
    invi[1]=1;for(int i=2;i<N;i++) invi[i]=(-invi[mod%i]*(mod/i)%mod+mod)%mod;
    //getmu
    vis[1]=mu[1]=1;
    for(int i=2;i<N;i++){
        if(vis[i]==0){
            pri[++cnt]=i;
            mu[i]=mod-1;
        }
        for(int j=1;j<=cnt&&i*pri[j]<N;j++){
            vis[i*pri[j]]=0;
            if(i%pri[j]==0){
                mu[i*pri[j]]=0;
                break;
            }
            mu[i*pri[j]]=(mod-mu[i])%mod;
        }
    }
    //getf
    for(int i=1;i<N;i++) f[i]=1;
    for(int d=1;d<N;d++){
        for(ll T=d;T<N;T+=d){
            if(mu[T/d]==1) f[T]=(f[T]*d)%mod;
            else if(mu[T/d]==mod-1) f[T]=(f[T]*invi[d])%mod;
        }
    }
    //getfprod
    fprod[0]=1;
    for(int i=1;i<N;i++) fprod[i]=(fprod[i-1]*f[i])%mod;
    finv[N-1]=qp(fprod[N-1],mod-2);
    for(int i=N-2;i>=0;i--) finv[i]=(finv[i+1]*f[i+1])%mod;
}
inline ll getprod1(ll a,ll b,ll c){
    return qp(fac[a],(b*c)%(mod-1));
}
inline ll getgcd1(ll a,ll b,ll c){
    ll ans=1,up=min(a,b);
    for(ll l=1,r;l<=up;l=r+1){
        r=min(a/(a/l),b/(b/l));
        ans=ans*qp((fprod[r]*finv[l-1])%mod,a/l*b/l)%mod;
    }
    return qp(ans,c);
}
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    int t;cin>>t>>mod;
    init();
    while(t--){
        ll a,b,c;
        cin>>a>>b>>c;
        ll ans=1;
        ans=ans*getprod1(a,b,c)%mod*getprod1(b,a,c)%mod;
        ans=ans*qp(getgcd1(a,b,c),mod-2)%mod*qp(getgcd1(a,c,b),mod-2)%mod;
        cout<<ans<<" 1 1 "<<"\n";
    }
    return 0;
}