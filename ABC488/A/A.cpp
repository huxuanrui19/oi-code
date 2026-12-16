#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
const ll mod=1e9+7,inf=1e18;

int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    string a,b,c;
    cin>>a>>b>>c;
    for(int i=0;i<2;i++){
        for(int j=0;j<2;j++){
            string t;
            t+=a[i];t+=b[j];
            if(t==c){
                cout<<"Yes";
                return 0;
            }
        }
    }
    cout<<"No";
    return 0;
}