#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
int n,k,ans;
string s;
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>n>>k>>s;s=" "+s;
    for(int i=1;i<=k;i++){
        int cnt=0;
        for(int j=i;j<=n;j+=k){
            if(s[j]=='o') cnt++;
            else if(cnt) ans+=1,cnt=0;
        }
        if(cnt) ans++;
    }
    cout<<ans<<"\n";
    return 0;
}