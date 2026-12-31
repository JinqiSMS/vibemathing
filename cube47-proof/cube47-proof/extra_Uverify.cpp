#include "extra_Usolver.hpp"
int main(int argc,char**argv){
  maxk=12;limitN=1LL<<27;
  for(L y:{2,3}){
    if(argc>=2&&y!=atoi(argv[1]))continue;
    idx=y;
    Boxes a={{0,0,0,12,12,6}};
    subtractBox(a,{0,y,0,6,y+6,6});
    deep(a,42,Restrict{6,{},8});
    cout<<"complete "<<y<<" "<<nnode<<" "<<ncall<<" "<<clock()/1.e6<<endl;
  }
}
