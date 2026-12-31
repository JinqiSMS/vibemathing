#include <bits/stdc++.h>
using namespace std;
using L=long long;
using T=array<L,3>;
using P=array<L,4>;
using Tiles=vector<T>;
#include "fast.hpp"
int main(){
  for(int k=1;k<=6;k++)plane({P{0,0,2,2}},k,[&](L g,Tiles const&t){
    int u=0,four=0,two=0;
    for(auto[x,y,s]:t){
      if(s==2*g)return;
      u+=s==g;four+=3*s==4*g;two+=3*s==2*g;
    }
    assert((k==4&&u==4)||(k==6&&four==1&&two==5));
  });
  for(int k=1;k<=12;k++){
    int n=0;
    plane({P{0,0,4,2}},k,[&](L g,Tiles const& t){
      int u=0,big=0,four=0,two=0;
      L d=1;
      for(auto [x,y,s]:t){
        if(s==2*g)return;
        if(s==g)u++;
        if(s>g)big++;
        if(3*s==4*g)four++;
        if(3*s==2*g)two++;
        d=lcm(d,s);
      }
      n++;
      if(k<=8)assert(k==8&&u==8);
      if(u==k){assert(k==8);return;}
      L C=0;for(auto [x,y,s]:t)C+=g*(d/s);
      assert(4*C>=45*d);
      if(u>=2){
        assert(4*C>=49*d);
        if(C<15*d)assert(four==1&&two==5&&u==4&&k==10);
        if(two&&!big)assert(C>16*d);
      }
    });
    cout<<k<<" "<<n<<endl;
  }
}
