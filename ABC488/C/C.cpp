#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e5+10;
const ll mod=1e9+7,inf=1e18;
int n,num[N];
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    string s;
    cin>>n>>s;
    for(int i=0;i<n;i++){
        if(s[i]=='1') num[i+1]=1;
    }
    for(int i=1;i<=n;i++) num[i]+=num[i-1];
    int x=num[n];
    int ans=1e9;
    for(int i=1;i<=n-x+1;i++) ans=min(ans,x-(num[i+x-1]-num[i-1]));
    cout<<ans;
    return 0;
}