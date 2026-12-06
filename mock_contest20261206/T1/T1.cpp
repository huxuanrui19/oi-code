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
    int t;cin>>t;
    while(t--){
        string s;cin>>s;
        if(s.size()<=5) cout<<"0\n";
        else{
            ll num=0,flag1=0,flag2=0,flag3=0,flag4=0;
            for(auto d:s){
                if(d>='A'&&d<='Z') flag1=1;
                if(d>='a'&&d<='z') flag2=1;
                if(d>='0'&&d<='9') flag3=1;
                if(d=='!') flag4=1;
                if(d=='?') num++;
            }
            if(flag4==1){
                if((!flag1)||(!flag2)||!(flag3)){
                    if(num>=3-(flag1+flag2+flag3)) cout<<"4\n";
                    else cout<<"3\n";
                }
                else cout<<"4\n";
            }
            else{
                if(num>0){
                    num--;
                    if((!flag1)||(!flag2)||!(flag3)){
                        if(num>=3-(flag1+flag2+flag3)) cout<<"4\n";
                        else cout<<"3\n";
                    }
                    else cout<<"4\n";
                }
                else{
                    ll flag=(flag1||flag2);
                    if(flag&&flag3) cout<<"2\n";
                    else cout<<"1\n";
                }
            }
        }
    }
    return 0;
}