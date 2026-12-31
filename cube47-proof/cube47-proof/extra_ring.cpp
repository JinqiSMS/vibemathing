#include "extra_L.hpp"
int main(int argc,char**argv){
    maxk=atoi(argv[1]);limitN=1LL<<25;
    for(L s:{2,3})for(L t:{2,3})if(t>=s){
       L W=6;Rects rects={{0,0,s,12},{s+6,0,12,12},{s,0,s+6,t},{s,t+6,s+6,12}};
       for(int k=1;k<=11;k++)plane(rects,k,[&](auto g,auto p){throw -1;});
       int all=0,fail=0;
       for(int file=15;file<=17;file++){
         ifstream in("bxrect"+to_string(file)+".txt"); assert(in.good());
         int n,k;
         while(in>>n>>k){
           Tiles p(k);int w=k;for(auto &[x,y,d]:p){in>>x>>y>>d;w+=x&&y&&x+d<2*n&&y+d<n;}
           for(int side=0;side<4;side++)for(int rot=0;rot<2;rot++){
             if(s==t && side>=2)continue;
             if((side<2?s:t)==3&&(side&1))continue;
             if((side<2?t:s)==3&&rot)continue;
             L U=W*n;Boxes a={{0,0,0,2*U,2*U,U}};
             subtractBox(a,{n*s,n*t,0,n*(s+6),n*(t+6),U});
             Restrict R{U,{w,w,w,w,12,12},8};
             bool ok=true;
             for(auto [x,y,d]:p){
                 if(rot)x=2*n-x-d;
                 x*=W;y*=W;d*=W;
                 L z=side&1?2*U-d:0;
                 B b=side<2?B{z,x,y,z+d,x+d,y+d}:B{x,z,y,x+d,z+d,y+d};
                 if(!inside(a,b)){ok=false;break;}
                 R.place(b);subtractBox(a,b);
             }
             if(!ok)continue;all++;idx++;
             try{deep(a,42-k,R);}catch(int z){
               cout<<s<<" "<<t<<" "<<side<<" "<<rot<<" "<<n<<" "<<k<<" "<<w<<" "<<z<<endl;
               ++fail;
             }
           }
         }
       }
       cerr<<"done "<<s<<" "<<t<<" "<<all<<" "<<fail<<" "<<ncall<<" "<<nnode<<" "<<clock()*1e-6<<endl;
    }
}
