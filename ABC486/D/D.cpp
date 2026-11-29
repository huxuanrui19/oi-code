#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=6e3+10;
const ll inf=1e18;
ll n,a[N],p[N],dp[N][N][2];
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i]>>p[i];
    for(int i=0;i<=n;i++){
        for(int j=0;j<=n+1;j++) dp[i][j][0]=dp[i][j][1]=inf;
    }
    dp[0][1][0]=0;
    for(int i=1;i<=n;i++){
        for(int k=0;k<=n;k++){
            dp[i][k][0]=min(dp[i][k][0],min(dp[i-1][k][0],dp[i-1][k][1]));
            if(k>=a[i]){
                dp[i][k+1][1]=min(dp[i][k+1][1],min(dp[i-1][k][0],dp[i-1][k][1])+p[i]);
            }
        }
    }
    ll ans=inf;
    for(int i=0;i<=n+1;i++) ans=min(ans,dp[n][i][1]);
    if(ans==inf) cout<<"-1\n";
    else cout<<ans<<"\n";
    return 0;
}