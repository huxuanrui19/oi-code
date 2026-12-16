#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
const ll inf=1e18,mod=1e9+7;

int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    int n;cin>>n;int m=(n+1)/2;
    cout<<m<<"\n";
    cout.flush();
    for(int i=1;i<=m;i++){
        cout<<i<<" "<<(i+m-1)<<"\n";
        cout.flush();
    }
    string s;
    cin>>s;s=" "+s;
    ll num=0;
    for(int i=1;i<=m;i++) num+=(s[i]=='1'); 
    if(s[1]=='1'){
        cout<<num;
        cout.flush();
    }
    else{
        cout<<(n-num+(n%2==1));
        cout.flush();
    }
    return 0;
}