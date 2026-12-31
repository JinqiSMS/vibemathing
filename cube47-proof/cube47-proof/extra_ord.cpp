#include <vector>
#include <array>
#include <iostream>
#include "fast.hpp"
int main(){
    for(int c=0;c<3;c++){
       std::vector<std::array<long long,4>> rects={{0,0,c?2:1,1}};
       if(c==2)rects.push_back({0,1,1,2});
       for(int k=1;k<4*(c+1);k++){
          plane(rects,k,[&](long long n,const auto& t){
             for(auto b:t)if(b[2]>=n)return;
             throw 1;
          });
       }
       std::cout<<"lower bound "<<4*(c+1)<<std::endl;
    }
}
