bool opposite(const Ex&a,const Ex&b,int&k,Boxes&r){
 L l=lcm(a.n,b.n),g=l/a.n,h=l/b.n;
 k=47-a.face.size()-b.face.size();
 for(auto [x,y,s]:a.face)for(auto [X,Y,S]:b.face){
    L x0=max(g*x,h*X),x1=min(g*(x+s),h*(X+S)),y0=max(g*y,h*Y),y1=min(g*(y+s),h*(Y+S));
    if(x0>=x1||y0>=y1)continue;
    if(g*s+h*S>l)return false;
    if(g*s+h*S<l)r.push_back({x0,y0,g*s,x1,y1,l-h*S});
 }
 return true;
}
