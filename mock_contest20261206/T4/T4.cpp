#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10;
const ll inf=1e18,mod=1e9+7;
int t;
ll n,m,from[N],to[N];
string s;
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
    cin>>t;
    while(t--){
        cin>>n>>m;
        cin>>s;
        s=" "+s;
        ll ans=1;
        stack<int> st;
        for(int i=1;i<=n;i++){
            if(s[i]=='(') st.push(i);
            else from[i]=st.top(),to[st.top()]=i,st.pop();
        }
        //
    }
    return 0;
}