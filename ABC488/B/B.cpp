#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
const ll mod=1e9+7,inf=1e18;

int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    string s;
    cin>>s;
    sort(s.begin(),s.end());
    int num=unique(s.begin(),s.end())-s.begin();
    for(int i=0;i<num;i++) cout<<s[i];
    return 0;
}