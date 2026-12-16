#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10;
const ll mod=1e9+7,inf=1e18;
ll n,m,top,f[N],st[N];
string s;
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t;cin>>t;
    while(t--){
        cin>>n>>m>>s;
        s=" "+s;
        ll pw=1;
        for(int i=1;i<=n;i++){
            pw=pw*(m-1)%mod;
            f[i]=(pw-f[i-1]+mod)%mod;
        }
        top=0;
        ll ans=1;
        for(int i=1;i<=n;i++){
            if(s[i]=='('){
                st[top]++;
                st[++top]=0;
            }
            else{
                if(st[top]) ans=ans*f[st[top]]%mod;
                top--;
            }
        }
        ans=ans*m%mod;
        for(int i=1;i<st[0];i++) ans=ans*(m-1)%mod;
        cout<<ans<<"\n";
        st[0]=0;
    }
    return 0;
}