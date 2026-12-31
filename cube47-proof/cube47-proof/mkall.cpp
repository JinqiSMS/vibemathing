#include "first19.hpp"
#include <iostream>
int main(){
first([](int n,const auto&s){std::cout<<n<<' '<<s.size();for(auto t:s) for(auto v:t)std::cout<<' '<<v;std::cout<<'\n';});
}
