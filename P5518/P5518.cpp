#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
const ll inf=1e18;
ll mod;
ll cnt,pri[N],vis[N],mu[N],phi[N],sumphi[N],f[N],fprod[N],finv[N],g[N],gprod[N],ginv[N],h[N],hprod[N],hinv[N];
inline ll sum1(ll n,ll p){
    return n*(n+1)/2%p;
}
ll qp(ll n,ll k){
    ll sum=1;
    while(k){
        if(k&1) sum=sum*n%mod;
        n=n*n%mod;
        k>>=1;
    }
    return sum;
}
ll fac[N],invi[N],pw[N],pwprod[N];
void init(){
    //getfac and invi and pw(prod)
    fac[0]=1;for(int i=1;i<N;i++) fac[i]=fac[i-1]*i%mod;
    invi[1]=1;for(int i=2;i<N;i++) invi[i]=(-invi[mod%i]*(mod/i)%mod+mod)%mod;
    for(int i=1;i<N;i++) pw[i]=qp(i,i);
    pwprod[1]=pw[1];
    for(int i=2;i<N;i++) pwprod[i]=pwprod[i-1]*pw[i]%mod;
    //getmu
    vis[1]=mu[1]=phi[1]=1;
    for(int i=2;i<N;i++){
        if(vis[i]==0){
            pri[++cnt]=i;
            mu[i]=mod-1;
            phi[i]=i-1;
        }
        for(int j=1;j<=cnt&&i*pri[j]<N;j++){
            vis[i*pri[j]]=1;
            if(i%pri[j]==0){
                mu[i*pri[j]]=0;
                phi[i*pri[j]]=phi[i]*pri[j];
                break;
            }
            mu[i*pri[j]]=(mod-mu[i])%mod;
            phi[i*pri[j]]=phi[i]*(pri[j]-1);
        }
    }
    //getsumphi
    for(int i=1;i<N;i++) sumphi[i]=(sumphi[i-1]+phi[i])%(mod-1);
    //getf
    for(int i=1;i<N;i++) f[i]=1;
    for(int d=1;d<N;d++){
        for(ll T=d;T<N;T+=d){
            if(mu[T/d]==1) f[T]=(f[T]*d)%mod;
            else if(mu[T/d]==mod-1) f[T]=(f[T]*invi[d])%mod;
        }
    }
    //getfprod and inv
    fprod[0]=1;
    for(int i=1;i<N;i++) fprod[i]=(fprod[i-1]*f[i])%mod;
    finv[N-1]=qp(fprod[N-1],mod-2);
    for(int i=N-2;i>=0;i--) finv[i]=(finv[i+1]*f[i+1])%mod;
    //get g
    for(ll i=1;i<N;i++) g[i]=qp(f[i],i*i%(mod-1));
    gprod[0]=1;
    for(int i=1;i<N;i++) gprod[i]=gprod[i-1]*g[i]%mod;
    ginv[N-1]=qp(gprod[N-1],mod-2);
    for(int i=N-2;i>=0;i--) ginv[i]=ginv[i+1]*g[i+1]%mod;
    //get h
    for(ll i=1;i<N;i++) h[i]=qp(i,phi[i]);
    hprod[0]=1;
    for(ll i=1;i<N;i++) hprod[i]=hprod[i-1]*h[i]%mod;
    hinv[N-1]=qp(hprod[N-1],mod-2);
    for(int i=N-2;i>=0;i--) hinv[i]=hinv[i+1]*h[i+1]%mod;
}
inline ll getprod1(ll a,ll b,ll c){
    return qp(fac[a],(b*c)%(mod-1));
}
inline ll getgcd1(ll a,ll b,ll c){
    ll ans=1,up=min(a,b);
    for(ll l=1,r;l<=up;l=r+1){
        r=min(a/(a/l),b/(b/l));
        ans=ans*qp((fprod[r]*finv[l-1])%mod,(a/l)*(b/l)%(mod-1))%mod;
    }
    return qp(ans,c);
}
inline ll solve1(ll a,ll b,ll c){
    ll ans0=1;
    ans0=ans0*getprod1(a,b,c)%mod*getprod1(b,a,c)%mod;
    ans0=ans0*qp(getgcd1(a,b,c),mod-2)%mod*qp(getgcd1(a,c,b),mod-2)%mod;
    return ans0;
}
inline ll getprod2(ll a,ll b,ll c){
    return qp(pwprod[a],sum1(b,mod-1)*sum1(c,mod-1)%(mod-1));
}
inline ll getgcd2(ll a,ll b,ll c){
    ll ans=1,up=min(a,b);
    for(ll l=1,r;l<=up;l=r+1){
        r=min(a/(a/l),b/(b/l));
        ans=ans*qp((gprod[r]*ginv[l-1]%mod)%mod,sum1(a/l,mod-1)*sum1(b/l,mod-1)%(mod-1))%mod;
    }
    return qp(ans,sum1(c,mod-1));
}
inline ll solve2(ll a,ll b,ll c){
    ll ans0=1;
    ans0=ans0*getprod2(a,b,c)%mod*getprod2(b,a,c)%mod;
    ans0=ans0*qp(getgcd2(a,b,c),mod-2)%mod*qp(getgcd2(a,c,b),mod-2)%mod;
    return ans0;
}
inline ll getprod3(ll a,ll b,ll c){
    ll ans=1,up=min(min(a,b),c);
    for(ll l=1,r;l<=a;l=r+1){
        r=min(a/(a/l),b/(b/l),c/(c/l));
        ll now=qp(hprod[r]*hinv[l-1]%mod,(a/l))*qp(fac[a/l],(sumphi[r]-sumphi[l-1]+mod-1)%(mod-1))%mod;
        ans=ans*qp(now,(b/l)*(c/l)%(mod-1))%mod;
    }
    return ans;
}
inline ll getgcd3(ll a,ll b,ll c){
    //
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
        cout<<solve1(a,b,c)<<" "<<solve2(a,b,c)<<" 1 "<<"\n";
    }
    return 0;
}