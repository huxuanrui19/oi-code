#include<bits/stdc++.h>
#define lll __int128
using namespace std;
typedef long long ll;
const int N=1e5+10;
const ll mod=1e9+7,inf=1e18,epsinv=1e3;
ll n,k,len,a[N],sum[N],tree[N];
lll num[N],lis[N];
ll lowbit(ll x){
    return x&(-x);
}
void update(ll pos,ll d){
    while(pos<N){
        tree[pos]+=d;
        pos+=lowbit(pos);
    }
}
ll query(ll pos){
    ll ans=0;
    while(pos){
        ans+=tree[pos];
        pos-=lowbit(pos);
    }
    return ans;
}
ll check(lll p,lll q){
    for(int i=1;i<=n;i++) num[i]=q*sum[i]-p*i,lis[i]=num[i];
    sort(lis+1,lis+n+1);
    ll len=unique(lis+1,lis+n+1)-lis-1;
    ll ans=0;
    for(int i=1;i<=n;i++){
        ll pos=lower_bound(lis+1,lis+len+1,num[i])-lis;
        ans+=query(len)-query(pos);
        update(pos,1);
    }
    for(int i=1;i<=n;i++) tree[i]=0;
    return ans;
}
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>n>>k;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=n;i++) sum[i]=sum[i-1]+a[i];
    lll lp=1,lq=1,rp=1e9+1,rq=1,ansp=1,ansq=1;
    while(epsinv*(rp*lq-rq*lp)>=(lq*rq)){
        ll midp=(rp*lq+rq*lp),midq=(lq*rq*2);
        if(check(midp,midq)>=k){
            rp=midp;rq=midq;
            ansp=midp,ansq=midq;
        }
        else{
            lp=midp,lq=midq;
        }
    }
    ll ans=0,l=1,r=1e9;
    while(l<=r){
        ll mid=(l+r)>>1;
        if(mid*ansq>ansp){
            r=mid-1;
        }
        else l=mid+1,ans=mid;
    }
    cout<<ans;
    return 0;
}