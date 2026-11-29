#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e2+10;
int n,m,a[N];
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        int num;cin>>num;
        a[num]=1;
    }
    for(int i=1;i<=m;i++){
        int x,y;cin>>x>>y;
        a[x]=0,a[y]=1;
    }
    for(int i=1;i<N;i++){
        if(a[i]==1) cout<<i<<" ";
    }
    return 0;
}