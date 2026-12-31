#include<bits/stdc++.h>
using namespace std;
using L=long long;
struct Q{
 L a,b; Q(L a=0,L b=1):a(a/gcd(a,b)),b(b/gcd(a,b)){}
 bool operator<(Q o)const{return a*o.b<o.a*b;}
 Q operator+(Q o)const{return Q(a*o.b+b*o.a,b*o.b);}
 Q operator-(Q o)const{return Q(a*o.b-b*o.a,b*o.b);}
};
ostream& operator<<(ostream& o,Q q){return o<<q.a<<"/"<<q.b;}
int m,k,t;
int G[8][8],In[8],Out[8];
map<Q,Q> C;
void solve(){
 L a[8][8]{}, y[8]{};
 for(int i=1;i<t;i++){
   a[i][i]=In[i]+Out[i];a[i][t]=G[i][t];
   for(int j=1;j<i;j++)a[i][j]=a[j][i]=-G[j][i];
 }
 L p=1;
 for(int i=1;i<m;i++){
  for(int j=i+1;j<=m;j++)for(int l=i+1;l<=t;l++)a[j][l]=(a[i][i]*a[j][l]-a[i][l]*a[j][i])/p;
  p=a[i][i];
 }
 L h=m?a[m][m]:1,w=0;y[t]=h;
 for(int i=m;i>0;i--){
  L x=a[i][t]*h;
  for(int j=i+1;j<t;j++)x-=a[i][j]*y[j];y[i]=x/a[i][i];
  if(y[i]<=0||y[i]>=y[i+1])return;
 }
 for(int i=1;i<=t;i++)w+=G[0][i]*y[i];
 if(!w || w==h)return;
 Q rat(min(w,h),max(w,h)),cost;
 for(int i=0;i<t;i++)for(int j=i+1;j<=t;j++)if(G[i][j]){
   if(y[j]-y[i]>w)return;
   cost=cost+Q(G[i][j]*max(w,h),y[j]-y[i]);
 }
 if(C.find(rat)==C.end()||cost<C[rat])C[rat]=cost;
}
void pick(int i,int j,int count){
 if(count==0){for(int l=1;l<=m;l++)if(!In[l]||!Out[l])return;solve();return;}
 if(!Out[i]&&count<t-i)return;
 for(int u=i;u<t;u++){
  if(u>i&&(!Out[u-1]||!In[u]))break;
  for(int v=u==i?j:u+1;v<=t;v++){
   G[u][v]++;In[v]++;Out[u]++;
   pick(u,v,count-1);
   G[u][v]--;In[v]--;Out[u]--;
  }
 }
}
int main(){
 for(k=2;k<=6;k++)for(m=0;m<=(k-1)/2;m++){t=m+1;pick(0,1,k);}
 for(auto [x,c]:C)if(!(Q(1,2)<x)){
  Q y=Q(1)-x;
  if(C.count(y)&&!(Q(26)<c+C[y]))cout<<x<<" "<<y<<" C="<<(c+C[y])<<" "<<double((c+C[y]).a)/(c+C[y]).b<<endl;
 }
}
