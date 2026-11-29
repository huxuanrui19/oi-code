#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;

int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int n;string s;
    cin>>n>>s;
    for(int i=1;i<=n;i++){
        if(s[i-1]=='A') cout<<"Alpha ";
        else if(s[i-1]=='B') cout<<"Bravo ";
        else cout<<"Charlie ";
    }
    return 0;
}