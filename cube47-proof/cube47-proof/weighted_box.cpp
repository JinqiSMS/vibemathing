// Standalone unrestricted 2:1:1 test. Build with
// g++ -O3 -std=c++20 weighted_box.cpp -o weighted_box
// Arguments, if any: maximum order of a support tiling, cube count, x, y, z.
#include "attempt/force.hpp"
int main(int argc,char**argv){
    L X=argc>3?atoll(argv[3]):2,Y=argc>4?atoll(argv[4]):1,Z=argc>5?atoll(argv[5]):1;
    Restrict R;R.n=max({X,Y,Z})+2;limitN=LLONG_MAX;
    maxk=argc>1?atoi(argv[1]):13;
    int goal=argc>2?atoi(argv[2]):34;
    Boxes a={{1,1,1,1+X,1+Y,1+Z}};
    int status=0;
    try{deep(a,goal,R);cerr<<"complete";}catch(int t){status=t;cerr<<"error "<<t;}
    cerr<<" nnode "<<nnode<<" ncall "<<ncall<<" t "<<clock()/1e6<<endl;
    return status;
}
