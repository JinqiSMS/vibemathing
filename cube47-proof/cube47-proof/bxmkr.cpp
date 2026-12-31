#include<bits/stdc++.h>
using namespace std;
int LIMIT=15,LOW=4;
#include "bxrect.h"
int main(int argc,char**argv){
 if(argc>1)LIMIT=atoi(argv[1]);
 if(argc>2)LOW=atoi(argv[2]);
 first([](int n,const auto&t){cout<<n<<" "<<t.size();for(auto [x,y,s]:t)cout<<" "<<x<<" "<<y<<" "<<s;cout<<endl;});
}
