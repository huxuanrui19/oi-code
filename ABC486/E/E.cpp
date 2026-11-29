#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10;
const ll mod=1e9+7,inf=1e18;
vector<pair<ll,pair<int,int> > > g[N];
struct edge{
    int u,v;ll w;int idx;
    bool operator <(const edge &x) const{
        return w<x.w;
    }
}e[N];
int n,m;
ll maxn[N],ans[N][2];
int main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t;cin>>t;
    while(t--){
        int n,m;
        cin>>n>>m;
        for(int i=1;i<=m;i++){
            int u,v,w;cin>>u>>v>>w;
            g[u].push_back({w,{v,i}});
            g[v].push_back({w,{u,i}});
            e[i]={min(u,v),max(u,v),w,i};
        }
        sort(e+1,e+m+1);
        stack<int> st;
        for(int i=1;i<=m;i++){
            int pos=e[i].idx;st.push(i);
            int u=e[i].u,v=e[i].v;ll w=e[i].w;
            ans[pos][1]=ans[pos][0]=w;
            ans[pos][1]=max(ans[pos][1],maxn[u]+w);
            ans[pos][0]=max(ans[pos][0],maxn[v]+w);
            if(e[i].w!=e[i+1].w){
                while(!st.empty()){
                    int pos=e[st.top()].idx,u=e[st.top()].u,v=e[st.top()].v;
                    st.pop();
                    maxn[u]=max(maxn[u],ans[pos][u>v]);
                    maxn[v]=max(maxn[v],ans[pos][v>u]);
                }
            }
        }
        ll res=0;
        for(int i=1;i<=m;i++){
            res=max(res,max(ans[i][0],ans[i][1]));
        }
        cout<<res<<"\n";
        for(int i=1;i<=n;i++) g[i].clear(),maxn[i]=0;
    }
    return 0;
}