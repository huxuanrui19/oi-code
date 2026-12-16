#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
const ll inf=1e18,mod=1e9+7;
struct pt{
    ll x,y;
};
pt operator - (pt a,pt b){
    return (pt){a.x-b.x,a.y-b.y};
}
pt operator + (pt a,pt b){
    return (pt){a.x+b.x,a.y+b.y};
}
pt operator * (pt a,ll x){
    return (pt){a.x*x,a.y*x};
}
bool operator ==(const pt &a,const pt &b){
    return (a.x==b.x)&&(a.y==b.y);
}
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    int t;cin>>t;
    while(t--){
        pt p1,p2,p3;
        cin>>p1.x>>p1.y>>p2.x>>p2.y>>p3.x>>p3.y;
        pt q1,q2,q3;
        cin>>q1.x>>q1.y>>q2.x>>q2.y>>q3.x>>q3.y;
        pt p11=p2+p3-p1;
        pt p111=p3*2-p2;
        pt v1=p11-p1,v2=p111-p1,v3=q1-p1;
        ll a=v1.x,b=v2.x,c=v3.x;
        ll d=v1.y,e=v2.y,f=v3.y;
        bool flag=0;
        if((f*b-c*e)%(b*d-a*e)==0&&(f*a-c*d)%(b*d-a*e)==0){
            flag=1;
        }
        if(flag==0){
            cout<<"No\n";
            continue;
        }
        p2=p2-p1;p3=p3-p1;p1=p1-p1;
        q2=q2-q1;q3=q3-q1;q1=q1-q1;
        if(p2==q2&&p3==q3) cout<<"Yes\n";
        else if((p1+p3-p2)==q2&&p3==q3) cout<<"Yes\n";
        else if((p1+p2-p3)==q3&&p2==q2) cout<<"Yes\n";
        else if((p1+p2-p3)==q3&&(q2==p1*2-p3)) cout<<"Yes\n";
        else if((p1+p3-p2)==q2&&(q3==p1*2-p2)) cout<<"Yes\n";
        else if((q2==p1*2-p3)&&(q3==p1*2-p2)) cout<<"Yes\n";
        else cout<<"No\n";
    }
    return 0;
}