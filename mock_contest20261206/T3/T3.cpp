#include <bits/stdc++.h>
#define lll __int128
using namespace std;
typedef long long ll;
const int N=1e6+10;
const ll inf=1e18,mod=1e9+7;
ll n,a[N],sum[N],vis1[N],vis2[N];
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=n;i++) sum[i]=sum[i-1]+a[i];
    int ans=0;
    ll minnp=inf,minnq=1;
    for(lll i=1;i<=n;i++){
        if(i!=1&&((lll)minnp)*i<((lll)minnq)*((lll)sum[i])) vis1[i]=1;
        if(((lll)minnp)*i>(lll)(minnq)*(lll)(sum[i])) minnp=sum[i],minnq=i;
    }
    minnp=inf,minnq=1;
    for(lll i=n;i>=1;i--){
        if(i!=n&&((lll)minnp)*(n-i+1)<((lll)minnq)*((lll)sum[n]-sum[i-1])) vis2[i]=1;
        if(((lll)minnp)*(n-i+1)>(lll)(minnq)*(lll)(sum[n]-sum[i-1])) minnp=sum[n]-sum[i-1],minnq=n-i+1;
    }
    for(int i=1;i<=n;i++){
        if(vis1[i]&&vis2[i+1]) ans++;
    }
    cout<<ans<<"\n";
    for(int i=1;i<=n;i++){
        if(vis1[i]&&vis2[i+1]) cout<<i<<" ";
    }
    return 0;
}