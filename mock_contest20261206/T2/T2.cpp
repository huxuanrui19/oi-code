#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10;
const ll inf=1e18,mod=1e9+7;
ll n,k;
struct node{
    ll x,y;
}arr[N];
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cin>>n>>k;
    for(int i=1;i<=n;i++) cin>>arr[i].x>>arr[i].y;
    ll num0=0,num1=0;
    for(int i=1;i<=n;i++){
        if((arr[i].x+arr[i].y)%2==0) num0++;
        else num1++;
    }
    if(num0<num1) swap(num0,num1);
    ll ans=num0+min(num1,k);
    cout<<ans;
    return 0;
}