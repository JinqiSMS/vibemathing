#include <array>
// Exact certificate for bimatrix approximation. C++17, with signed __int128.
// Each closed endpoint is an integer multiple of 10^-13. Every operation
// below rounds outwards. The proof covers full closed boxes.
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <cstdint>
#include <cstdlib>
using namespace std;
using Z=__int128_t;
const Z S=10000000000000LL, LIM=100000*S;
struct Split{};
Z down(Z a,Z b){ if(b<=0) throw Split{}; return a/b-((a%b)<0); }
Z up(Z a,Z b){return -down(-a,b);}
Z root(Z n){
 if(n<0)throw Split{};
 // An estimate followed by exact integer checks.
 Z i=(Z)sqrtl((long double)n);
 if(i<0 || i>LIM) throw Split{};
 while(i*i>n)--i;
 while((i+1)*(i+1)<=n)++i;
 return i;
}
struct I {
 Z l,h;
 I(Z a,Z b):l(a),h(b){if(a>b || a< -LIM || b>LIM)throw Split{};}
 I(int n=0):I(S*n,S*n){}
};
I rat(int a,int b){return I(down(S*a,b),up(S*a,b));}
I operator+(I a,I b){return I(a.l+b.l,a.h+b.h);}
I operator-(I a,I b){return I(a.l-b.h,a.h-b.l);}
I operator*(I a,I b){
 Z p=a.l*b.l,q=a.l*b.h,r=a.h*b.l,s=a.h*b.h;
 return I(down(min({p,q,r,s}),S),up(max({p,q,r,s}),S));
}
I operator/(I a,I b){
 if(b.l<=0)throw Split{};
 return I(down(a.l*S,a.l<0?b.l:b.h),up(a.h*S,a.h<0?b.h:b.l));
}
I sq(I a){return a*a;}
I rt(I a){Z t=root(a.h*S);return I(root(a.l*S),t+(t*t<a.h*S));}
I Max(I a,I b){return I(max(a.l,b.l),max(a.h,b.h));}
I Min(I a,I b){return I(min(a.l,b.l),min(a.h,b.h));}
I mid(I a){Z m=(a.l+a.h)/2;return I(m,m);}
double val(I a){return double(a.l+a.h)/(2*double(S));}

const I e=I(1710700000000LL,1710700000000LL);
const I w=1-e, k=1-2*e;
struct Knot{int b,r,z;};
constexpr Knot knots[]={{450,-1,4900},
 {650,670,4130},
 {700,660,4000},
 {750,635,3820},
 {800,617,3710},
 {825,610,3690},
 {850,600,3720},
 {900,590,3850},
 {950,596,3960},
 {1000,600,4100},
 {1050,610,4240},
 {1100,620,4350},
 {1150,630,4470},
 {1200,645,4570},
 {1250,665,4655},
 {1300,730,4675},
 {1325,753,4682},
 {1350,762,4699},
 {1400,765,4770},
 {1450,755,4830},
 {1500,746,4890},
 {1550,680,4890},
 {1600,580,4900},
 {1650,510,4880},
 {1750,444,4900},
 {1900,369,4950},
 {2200,280,5200},
 {2500,200,5500},
 {3000,100,6000},
 {4000,40,7000},
 {5000,20,8000}};
long long checks=0;
const int MAXDEPTH=55;
// A jet encloses the value, the value at the box center, and the two
// partial derivatives. We intersect with the mean-value enclosure.
struct J {
 I r,m,u,b;
 J(I a):r(a),m(a),u(0),b(0){}
 J(int n=0):J(I(n)){}
 J(I a,I o,I p,I q):r(a),m(o),u(p),b(q){}
};
J operator+(J a,J b){return {a.r+b.r,a.m+b.m,a.u+b.u,a.b+b.b};}
J operator-(J a,J b){return {a.r-b.r,a.m-b.m,a.u-b.u,a.b-b.b};}
J operator*(J a,J b){
 return {a.r*b.r,a.m*b.m,a.u*b.r+a.r*b.u,a.b*b.r+a.r*b.b};
}
J operator/(J a,J b){
 I r=a.r/b.r;
 return {r,a.m/b.m,(a.u-r*b.u)/b.r,(a.b-r*b.b)/b.r};
}
J rt(J a){I h=rt(a.r);return {h,rt(a.m),a.u/(2*h),a.b/(2*h)};}
J sq(J a){return a*a;}
I hull(I a,I b){return I(min(a.l,b.l),max(a.h,b.h));}
J positive(J a){
 if(a.r.l>=0)return a;
 if(a.r.h<=0)return 0;
 return {Max(0,a.r),Max(0,a.m),hull(0,a.u),hull(0,a.b)};
}
J Max(J a,J b){
 if(a.r.l>=b.r.h)return a;
 if(a.r.h<=b.r.l)return b;
 return {Max(a.r,b.r),Max(a.m,b.m),hull(a.u,b.u),hull(a.b,b.b)};
}
J Min(J a,J b){return 0-Max(0-a,0-b);}
I point(Z n){return {n,n};}
// Enclose the solution of 1/v^2 - L/(1-v)^2 = D on (0,1).
I rootbox(I L,I D){
 if(L.l<=0 || D.l<=0)throw Split{};
 auto search=[&](I l,I d,bool upper){
  Z left=0,right=S;
  for(int i=0;i<42;++i){
   Z m=(left+right)/2;
   I x=point(m),y=sq(1-x);
   I val=sq(x)*(d*y+l)-y;
   if(upper?val.l>0:val.h>=0)right=m;else left=m;
  }
  return upper?right:left;
 };
 return {search(point(L.h),point(D.h),false),search(point(L.l),point(D.l),true)};
}
struct Box{
 I du,db;
 I range(J x)const{
  I t=x.m+x.u*du+x.b*db;
  return {max(t.l,x.r.l),min(t.h,x.r.h)};
 }
 J narrow(J v)const{v.r=range(v);return v;}
 bool pass(int i,I U,I B){
  du=U-mid(U);db=B-mid(B);
  J a(U,mid(U),1,0),b(B,mid(B),0,1),u=narrow(rt(a/b));

  if(a.r.l>5*S)return true;

  Knot lo=knots[i],hi=knots[i+1];
  J t=(1000*b-lo.b)/(hi.b-lo.b);
  J r0=lo.r<0?rat(2,3):rat(lo.r,1000);
  J ramp=i==0?t:J(1);
  J sig=r0+(rat(hi.r,1000)-r0)*t;
  J c=narrow(u*sig/(1+rat(95,100)*ramp*positive(a-1)));
  J z=narrow(Max(b*(1+c)+rat(1,5),(lo.z+(hi.z-lo.z)*t)/1000
           +rat(22,10)*positive(a-rat(11,10))));
  J L=narrow(b*sq(rt(sq(u)+c)+rt(1+c)));
  J ell=narrow(2*(rt(1+c)-1)/(rt(sq(u)+c)+rt(1+c)));
  J f=narrow((1+c)*ell),Z0=narrow(1/((1-ell)*sq(1+u)));
  J gap=narrow(sq(u)*(b/L+(1+c)/sq(1+u)*(b*w-e))
       +f*Z0*(b*k-e)-e*(1+a*(1+Z0)));
  J ag=narrow(a*(1+c-f)+f*b);

  if(range(gap+rat(9,10)*ramp*ag*Z0/b).h<0)return true;

  J g=narrow(ag/a),W=narrow(gap/(a*Z0));
  J d=1/(1+c),al=c/(1+c),x=a-b,psi=narrow(a*d+b*al);
  J pi=narrow(sq((z*d-b)/(rt(b*(z+x))+rt(z*psi))));
  J p=narrow(pi*L);
  J v0=narrow(rt(b*z*(1+pi))-b);
  J Y=narrow(b*pi/v0);
  J F=narrow(sq(v0)/(b*pi)-z);
  J cp=narrow((F-x)/L),P=narrow(cp*p);
  J Y2=narrow(rt(b*pi/(z+x)));
  J primaryZ=z, primaryPi=pi;
  auto evaluate=[&](J z,J pi,bool extra){
  J p=pi*L, P=cp*p;
  // Peak value of B. The derivative in v vanishes at its maximum.
  J lam=narrow(al*sq(b/psi)),xi=narrow(z*a*d*sq(d)/(sq(psi)*pi));
  J v(rootbox(lam.r,xi.r),rootbox(lam.m,xi.m),0,0);
  J l=v*d/psi;
  J Bf;
  bool line=extra && (v.r-range(psi*Y2/(d*(b+x*Y2)))).l<0;
  if(line){
   J j=narrow(b-primaryPi*x);
   J V=narrow(primaryZ*pi*b/j), U=narrow(z+primaryZ*pi*x/j);
   J ww=narrow(rt(V*(j+a*primaryPi)/(a*U)));
   J r=narrow((ww-primaryPi)/j);
   J peak=narrow(b*r/(1-x*r));
   if(range(peak-Y).l<0 || range(peak-Y2).h>0)throw Split{};
   Bf=narrow((U-V/ww)*(1-a*r)/b);
  }else Bf=narrow(z*(1-a*l)/b-pi/d*((1-x*l)/(b*l)+al*(1-x*l)/(d-psi*l)));
  J h=narrow(z-b*Bf);
  J A=narrow(L*(h*d+pi*x-2*rt(h*psi*pi))/(a*b));
  J C=narrow(h-A*a*(1+c-f)),Cp=positive(C);
  J G=narrow(1+p+P-z+A*(a*e-f*(b*k-e)+a*W)+Bf*(b*w-e)+Cp*W/g);
  if(line && range(h*primaryPi-pi*primaryZ).h>=0)throw Split{};
  return std::array<J,4>{G,A,Bf,C};
  };
  auto main=evaluate(z,pi,false);
  J G=main[0],A=main[1],C=main[3],Cp=positive(C);

  if(range(G-e*(1+P)).h>=0)return false;
  // On the support of the bump, use a separate high-branch parameter.
  J bump=narrow(positive(Min(1,Min(10*(b-rat(65,100)),10*(rat(145,100)-b))))*
                positive(Min(1,Min(10*(a-rat(75,100)),10*(rat(12,10)-a)))));
  if(G.r.h>=e.l||bump.r.h>0){
  J OrigG=G,zo=z,pio=pi,Yo=Y;
  J nu=narrow(zo-5*(zo-b)*bump/100);
  J newpi=bump.r.h>0?narrow(sq((nu-b)/(rt(b*(nu+F))+rt(nu*(b+F))))):pio;
  J z=nu,pi=newpi;
  J Y=bump.r.h>0?narrow(rt(b*pi/(z+F))):Yo;
  J UY=0;
  if(bump.r.h>0){
    J delta=narrow(z*pio/zo-pi);
    UY=narrow(1-z/zo-delta/Yo);
    for(J Q:{Yo,Y2}){
      J D=narrow(b+x*Q),hp=L/zo,H=narrow(hp*(Q+pio));
      J dp=narrow((pi*L*((1-Q)*D*hp/sq(H)+a/H)-z*a)/sq(D));
      if(range(rat(113,1000)*sq(Q)*dp-delta).l<=0)return false;
    }
  }
  auto main=evaluate(z,pi,false);
  J A=main[1],Cp=positive(main[3]),C=main[3],G=main[0];
  J R=narrow((z+positive(0-C))/b-(A*a+Cp/g)/(L*Z0));
  // Simultaneous use of the raw and mixed response inequalities.
  J cap=rat(113,1000);
  J lh=narrow(ell/(1+cap*(1+c)));
  J qh=narrow((1-lh)/(1+rt(1+x*(1-lh)/b)));
  J Mf=narrow((1+c)/(b*sq(1+u))-(1+c)*(1-qh)*qh/(b+x*qh)
             +(1/L-(1-qh-ell)*qh/(b+x*qh))/cap);
  J lr=narrow(al*sq(b/psi)*cap/(cap+d)),cr=narrow(z*d*sq(d)*(cap*a+psi)/(sq(psi)*pi*(cap+d)));
  J vr(rootbox(lr.r,cr.r),rootbox(lr.m,cr.m),0,0);
  J rv=vr*d/psi;
  J Bs=z*(1-a*rv)/b-pi/d*((1-x*rv)/(b*rv)+al*(1-x*rv)/(d-psi*rv));
  J Us=1-z*(d-psi*rv)/b+pi*(1-x*rv)/(b*rv);
  J Ms=narrow(main[2]-Bs+(Us-UY)/cap);
  R=narrow(R-(a*A+Cp/g)*Mf/Z0-Ms);
  J g1=narrow(w*R-e*Cp*f/ag);
  J y=rat(95,100)*Y;
  J J0=narrow(1+cp*L*y/(b+x*y));
  J P0=narrow(cp*L*y*(z*(1-y)/(b+F*y)-1));
  J ker=narrow(L*(z*(b-2*b*y-F*sq(y))/sq(b+F*y)-1));
  J Ap=narrow(L*b/sq(b+x*y));
  J aa=narrow((g1-J0)/e),gg=narrow(Max(rat(1,100),aa+9/(4*P0))),hh=narrow(Max(rat(1,100),aa+J0));
  J s=narrow(ramp*Min(Min(rat(113,1000),2/(gg+rt(sq(gg)+4*hh))),
                       Min(Min(4*P0/sq(P0+3),1/(P0+3)),Min(ker*6/(5*P0*Ap),1/(5*J0)))));
  J D0=narrow(Min(rat(83,100)*P0,s*R+(P0+2-s*J0)*s/(1+s)));
  if(range(G-e*(1+D0)).h>=0||range(D0).l<0||range(OrigG-e*(1+rat(5,6)*P0)).h>=0)return false;
  }
  if(W.r.h<0)return true;
  J bf=main[2],k0=narrow(1+c-f),m0=narrow(W/g),delta=narrow(a*e-f*(b*k-e-b*m0));
  J d0=0;
  if(range(bf*(b*ell+a*(1-ell))-z*ell).l>=0)
    d0=narrow(Min(positive(m0),positive(0-delta)/(a*k0)));
  J mc=narrow(m0-d0),dp=positive(delta);
  G=narrow(G-Cp*d0);
  auto low=[&](J b,J T,J rise=0,J vl=0,J vh=1){
   J ee=narrow(e-P*rise);
   if(ee.r.l<=0)return false;
   J val=narrow(P*(1+b)*(e+T-rise*b)/ee);
   auto at=[&](J v){return e*v+P*(e+(e+T+rise*v)*(1-v)/(b+v));};
   J cost=range(val-sq(b+vl)).h<=0?at(vl):
          range(val-sq(vh+b)).l>=0?at(vh):ee*(2*rt(val)-b)-P*(T-rise*(1+b));
   return range(G-cost).h<0;
  };
  if(low(b,0))return true;
  J M=narrow(Min(rat(8,5),P*e/Max(rat(1,1000000),G-P*e)));
  J scale=narrow(Min(1,pi/Y));
  J Ts=narrow((scale*e*(1+M)-G)/z);
  if(range(M*z*b-scale*(1+M)*(M+cp*L*Y)).l>=0 && Ts.r.l>0 && low(b,Ts))return true;
  Z width=max(U.h-U.l,B.h-B.l);
  if(width>S/90)return false;
  J h=narrow(z-b*bf),qa=narrow(b/(rt(h*psi/pi)-x)),q0=narrow(rt(b*d/L));
  J sd=narrow(Min(rat(1,2),positive(M*(M/P-1)))),dd=narrow(G/e-P);
  J Mbase=M;
  auto trial=[&](int num,int damp,int grid,int mode=0){
   try{
    J vl=0,vh=1;
    int cuts[]={0,15,205,25,29,100};
    if(mode>=6){
      int ext[]={205,242,272,290,305,320,340,1000};
      vl=rat(ext[mode-6],1000);vh=rat(ext[mode-5],1000);
    }else if(mode){auto cut=[](int t){return rat(t,t>100?1000:100);};vl=cut(cuts[mode-1]);vh=cut(cuts[mode]);}
    J M=mode>=2?narrow(Min(rat(8,5),P*(1-vl)/Max(rat(1,1000000),dd-vl))):Mbase;
    J n=narrow(z*rat(num,num>=500?1000:100));if(range(n-b).l<=0)return false;
    J pn=narrow(sq((n-b)/(rt(b*(n+F))+rt(n*(b+F)))));
    auto oth=evaluate(n,pn,true);
    int shift=grid>=1000?grid%1000:(grid==4?375:grid==5?370:380);
    if(mode>=6)shift-=600;else if(mode==3)shift-=150;else if(mode==4)shift-=300;else if(mode==5)shift-=440;
    J bm=narrow(b-rat(damp?shift:180,1000));
    J beta=narrow(rat(damp,2)*L*pn/n),rho=narrow(P/(bm*M)),phi=narrow(rho*beta);
    J B1=bf,A1=A,h1=h,C1=C,charge=0;
    if(damp){
     if(range(rho*rat(damp,2)-1).h>0)return false;
     J lam=narrow((al-a*d*phi/p)*sq(b/psi)),cc=narrow(z*a*d*sq(d)/(sq(psi)*pi));
     J v(rootbox(lam.r,cc.r),rootbox(lam.m,cc.m),0,0);
     if((v.r-range(psi*qa/(d*(b+x*qa)))).h>=0)return false;
     J l=v*d/psi;
     B1=narrow(z*(1-a*l)/b-pi/d*((1-x*l)/(b*l)+al*(1-x*l)/(d-psi*l))
               +a*phi*(1-x*l)/(L*(d-psi*l)));
     h1=narrow(z-b*B1);
     A1=narrow(L*(h1*d+pi*x-2*rt(h1*psi*pi))/(a*b));
     C1=narrow(h1-A1*a*k0);
     if(Min(C,C1).r.l<0)return false;
     J qr=narrow(Y2+rat(12,100)*(qa-Y2));
     for(int frac:{40,43,45,47,50,52,55,60,65,70,75,80,90,100,120,160,200,1000}){
      if(grid<1000 && frac<60)continue;
      qr=narrow(Y2+rat(frac,1000)*(qa-Y2));
      if(frac==1000){qr=qa;break;}
      if(range(z*psi/sq(Max(b+x*qr,b+x*qa))-pi/sq(qr)-phi*psi/(L*sq(d-qa))).l>=0)break;
     }
     charge=narrow(psi/(L*(d-qr))+((B1-bf)*(b*w-e-b*mc)+(A1-A)*(delta+a*k0*d0))/phi);
     // A saving from the increasing part of the original fourth primitive.
     if(x.r.h<=0 && (range(psi*qr/(d*(b+x*qr)))-v.r).h<=0){
       J diff=narrow(qr-Y2);
       if(i<13) charge=narrow(charge-sq(diff)*Min(2*pi/(qr*sq(qr)*phi),psi/(L*sq(d-Y2)*diff))/2);
       else charge=narrow(charge-Min(sq(diff)*pi/(qr*sq(qr)*phi),diff*psi/(2*L*sq(d-Y2))));
     }
    }
    // Prices for retaining the actual column payoff on the initial
    // interval and the straight segment. A failed guard discards the test.
    J dc=0,De=0,Hc=0,chiS=0,saving=0;
    bool save=grid>=1000 && damp && F.r.l>=0;
    auto cube=[](J t){return t*t*t;};
    auto ker=[&](J t){return narrow(L*(z*(b-2*b*t-F*sq(t))/sq(b+F*t)-1));};
    auto price=[&](J t){return narrow((x+(b+F*t)/(1-t))/L);};
    if(save){
      J Yn=narrow(rt(b*pn/(n+F))),cut=narrow(rat(95,100)*Y),den=narrow(bm/(2*p));
      J dpmax=narrow((b+F)/(L*sq(1-Y)));
      if(range(cut-Yn).l>=0 && range(den*(z-n)-price(Yn)-beta*dpmax*n/L).l>=0 &&
          range(den*ker(cut)-beta*dpmax).l>=0 && range(den*z-price(Y)).l>=0)
        De=narrow(beta*price(cut));
      if(x.r.h<=0){
       J y=narrow(Y+rat(34,1000)*(Y2-Y)),Dy=narrow(b+x*y),Dr=narrow(b+x*Y2);
       J H=narrow(L*(y+pi)/z),Ky=narrow(1-y-Dy*H/(L*y));
       J tr=narrow(al*Y2*z/(L*(Y2+pi))),xi=narrow(p/(z*sq(H)));
       J Kp=narrow((b*pi/sq(y)-z-x)/z);
       J kk=narrow(2*z*b*L*(b+F)/cube(b+F*Y));
       J cand=narrow(z/L*(Y2/(Y2+pi)-y/(y+pi)));
       J HC=narrow(phi*cand*L);
       if(range(2*y-Y2).l>=0 && range(Ky-(y+pi)*Kp-phi*tr).l>=0 &&
          range(b*(L+x*phi)-phi*xi*L*Y2*Dy).l>=0 &&
          range(z*pi*Ky/(Dy*sq(Y2+pi))-phi*xi*(1+L*tr/Dr)).l>=0 &&
          range(kk*Y/100-HC).l>=0) {
         dc=cand; Hc=HC;
         J bcap=narrow(L*y/(H*Dy*rho*(1+L*tr/Dr)));
         J acap=narrow((b*(L+x*phi)/(L*Y2*Dy)-phi*xi)/rho);
         J sum=0,prevEta=0,prevK=0,qpr=y;
         std::array<J,15> mass{},budget{};
         int qidx=0;
         int finer[]={5,6,8,10,12,14,16,18,20,22,25,28,31,36},coarse[]={9,16,23,31};
         int pieces=mode>=6?14:4;
         for(int num=0;num<pieces;num++){
           int part=mode>=6?finer[num]:coarse[num];
           J ts=narrow(Y+rat(part,100)*(Y2-Y));
           J ds=narrow(b+x*ts),hs=narrow(L*(ts+pi)/z);
           J ks=narrow(1-ts-ds*hs/(L*ts)),kp=narrow((b*pi/sq(ts)-z-x)/z);
           J xis=narrow(p/(z*sq(hs)));
           J ucap=narrow(xis*(ks-(ts+pi)*kp-phi*tr)/(rho*(tr+M/L)*kp));
           J eta=narrow(positive(Min(1,Min(bcap,Min(ucap,acap/kp)))));
           sum=narrow(sum+prevEta*(ks-prevK));
           mass[qidx]=narrow(ts-qpr);
           budget[qidx++]=narrow(prevEta*ts*kp);
           prevEta=eta;prevK=ks;qpr=ts;
         }
         chiS=narrow(sum+prevEta*(al-prevK));
         J deficit=narrow(chiS-beta*(y*xi-dc)),penalty=0;
         for(int j=0;j<pieces;j++) penalty=narrow(penalty+mass[j]*positive(deficit-budget[j]));
         Hc=narrow(rho*L*(beta*dc+chiS));
         saving=narrow((beta*dc+chiS)*L*((1+cp)*(Y-Hc/kk)-y-cp*Y*G/P)-e*chiS-L*penalty);
       }
      }
    }

    J rr=0,rd=0;
    auto H2=[&](J t){return narrow(L*t*(d-t)/(b+x*t));};
    int step=grid>=4000?1:grid>=3000?3:grid>=2000?6:grid>=1000?22:grid>=3?3:grid==2?6:22;
    if(grid)for(int i=1;i*step<=132;i++){
     J t=narrow(qa-rat(step*i,200)*(q0-qa)),right=i==1?q0:narrow(qa-rat(step*(i-1),200)*(q0-qa));
     if(range(t-Y2).l<0)break;
     J H=H2(t),Hp=narrow(L*(b*d-2*b*t-x*sq(t))/sq(b+x*t));
     if(Hp.r.l<=0)break;
     J gamma=narrow(B1+(h1*H-p)/(a*sq(t)*Hp)-h1*(1-t)/(a*t));
     if(gamma.r.h<=0)break;
     J am=narrow(Min(1,positive(gamma)*bm/(P*(1/M+(1-t)/(a*t)))));
     J mass=narrow(am*(H2(right)-H));
     rr=narrow(rr+mass);rd=narrow(rd+mass/t);
    }
    J b0=narrow(b-(w*rr+beta*(w-charge)+saving)/e);
    J Dt=narrow(De+(beta*dc+chiS)*(1+Y/pi));
    if(Dt.r.h>=S || b0.r.l<=0)return false;
    J eff=narrow((b0+(1-Dt)*vl)/(1-vl));
    if(range(eff-bm).l<0)return false;
    J Cmin=positive(Min(C,C1)),expense=narrow(P/bm*(rr/M+rd/a));
    if(d0.r.h>0&&range(a*k0*(d*bf-ell*A-phi-expense)-ell*positive(Max(C,C1))).l<0)return false;
    J room=narrow(Cmin*eff/P-rd*k0);
    if(room.r.l<0)return false;
    J off=narrow(e*(rr+beta+chiS)+rd*dp/a);
    if(!damp && grid && low(b0,0-off,0,vl,vh))return true;
    // A positive derivative for the auxiliary row on [Yn,t].
    J factor=1,GV=0;
    if(x.r.h<=0 && grid>=1000)for(int pct:{92,90,88,85}){
     J r=narrow(rt(b*pn/(n+F))),t=narrow(rat(pct,100)*Y);
     J ht=narrow(L*t*(1-t)/(b+F*t)),hp=narrow(L*(b-2*b*t-F*sq(t))/sq(b+F*t));
     J Dn=narrow(b+x*r),Dt1=narrow(b+x*t),Ap=narrow(L*b/sq(Dt1));
     J jv=narrow(1-(n*ht-L*pn)/(L*t));
     J td=narrow((n*(ht-t*hp)-L*pn)/r);
     J sv=narrow(positive(w-a*r/(1-r))/M-e),gu=narrow(jv*L*t/(M*(1-t)));
     if(range(t-r).l>=0 && sv.r.l>=0 && range(n*hp/Dn-jv*Ap).l>=0 &&
       range(L*pn*((1-t)*Dt1*hp/sq(ht)+a/ht)-n*a-jv*cp*Ap*sq(Dn)).l>=0 &&
       range((ker(t)-Hc)*M/(M+cp*L*t)-P*td/(eff*n)*(1+a*t/(M*(1-t)))).l>=0 &&
       range(room-gu*a*k0/n).l>=0){
       room=narrow(room-gu*a*k0/n);factor=narrow(1-jv);
       GV=narrow(gu*dp-jv*(1-L*t*sv));break;
     }
    }
    J H=narrow(Min(positive(0-oth[3]),n*room));
    J G2=narrow(GV+oth[0]-positive(oth[3])*d0-H*mc);
    if(d0.r.h>0 && range(a*k0*(d*oth[2]-ell*oth[1])-ell*positive(oth[3])).l<0)return false;
    J T=narrow((factor*e*(1+M)-G2)/n);
    if(T.r.l<=0)return false;

    J bc=narrow(b0/(1-Dt));
    auto cost=[&](J t,J rise=0){return low(bc,(e+t)/(1-Dt)-e,rise/(1-Dt),vl,vh);};
    bool basic=cost(T-off);
    if(!basic && (mode>=2 || !cost(T-off,factor*sd*e/n))){
     bool tangent=false;
     for(int t0:{280,260,300,240,150,450,325}){
      J v=rat(t0,1000);
      if(dd.r.h>=S||range(dd-v).l<=0)continue;
      J slope=narrow(P*(1-dd)/sq(dd-v));
      J m1=narrow(P*(1-v)/(dd-v)-slope*v);
      if(m1.r.l<=0)continue;
      if(cost((factor*e*(1+m1)-G2)/n-off,factor*slope*e/n)){tangent=true;break;}
     }
     if(!tangent)return false;
    }
    for(int frac:{24,28,32,36,20,18,14,16,12}){
     J t=narrow(Y*rat(frac,100));
     J der=narrow(L*(b-2*b*t-F*sq(t))/sq(b+F*t));
     J N=narrow(L*t*(z*(1-t)/(b+F*t)-1));
     if(range(N*(n*der-L)-L*t*(z*der-L)).l<0)continue;
     J kt=narrow(z*der-L);
     if(range(kt-Hc).l<=0)continue;
     if(De.r.h>0){
       J mder=narrow(2*b*L*(b+F)/cube(b+F*t));
       if(range(bm*z/(2*p)-price(t)*(1+2*L*ker(0)/(n*N*mder))).l<0)continue;
     }
     J md=narrow((1-Hc/kt)*n*N*eff/p-M-cp*L*t);
     if(md.r.l<0)continue;
     J Jcap=narrow(e*b*N*M/(p*(M+cp*L*t)));
     if(!low(b,Jcap,0,vl,vh))continue;
     if(basic||cost(narrow(T+factor*e*md/n-off)))return true;
    }
   }catch(Split&){}
   return false;
  };

  static int last=70,ld=0,lg=0,prev=-1;
  if(prev!=i){prev=i;last=70;ld=lg=0;}
  auto go=[&](int m,int d,int g){
   if(!trial(m,d,g))return false;
   last=m;ld=d;lg=g;return true;
  };
  if(width>S/65)return false;
  if(lg<2000||width<=S/1100)if(trial(last,ld,lg))return true;
  if(width>S/350)return false;
  int ms[]={82,82,82,82,82,82,82,82,78,74,72,70,70,70,70,70,70,70,70,72,72,74,76,80,84,86,86,86,86,86};
  int m=ms[i],dam0=i<12?1:2;
  if((i==17 || i==18 || i==16) && U.h>=S){
    if(go(74,2,1550)||go(74,2,1600)||go(74,2,1640)||go(77,2,1610)||go(74,1,1910)||go(74,1,1870))return true;
    if(width<=S/900){
      for(int m:{74,77,75,76,78,73,72,79,80,82}){
        for(int g:{1670,1650,1630,1620,1600,1590,1570,1690,1710})if(go(m,2,g))return true;
        for(int g:{1830,1860,1880,1900,1920,1940})if(go(m,1,g))return true;
      }
    }
  }
  if(i==22 && width<=S/750){
    if(go(75,2,1490)||go(77,2,1550)||go(78,2,1550)||go(79,2,1570)||go(80,2,1600))return true;
    auto part22=[&](int mode){
     if(mode==1){
      for(int mm:{77,78,79,80,81,82,76,83,84,85})
       for(int g:{1525,1550,1575,1600})if(trial(mm,2,g,mode))return true;
     }else{
      for(int mm:{76,78,75,80,77,74,82,83,84})
       for(int g:{1150,1230,1310,1400,1500})if(trial(mm,2,g,mode))return true;
     }
     return false;
    };
    if(part22(1)&&part22(2)&&part22(3)&&part22(4)&&part22(5))return true;
    if(width>S/5500)return false;
  }
  if(i==22){
    if(go(77,2,1540)||go(78,2,1560)||go(79,2,1580)||go(80,2,1590)||go(76,2,1540))return true;
    if(width<=S/950){
      for(int m:{77,78,79,80,81,82,76,75,83,84,85,86})
       for(int g:{1550,1560,1570,1540,1530,1590,1610,1630,1650})if(go(m,2,g))return true;
    }
    if(width<=S/5500){
      for(int m=750;m<=860;m+=2)
       for(int g=1500;g<1660;g+=3)if(go(m,2,g))return true;
    }
  }
  if(i==6 && U.h>=S){
    if(go(74,1,0)||go(78,1,0)||go(82,1,0)||go(84,1,1)||go(86,1,1)||go(80,1,1)||go(76,1,1))return true;
    if(width>S/700)return false;
    if((trial(71,1,1350,1)||trial(69,1,1350,1)) && trial(71,1,1060,2)
        && (trial(71,2,1215,3)||trial(71,2,1225,3))
        && (trial(71,2,1290,4)||trial(71,2,1305,4))
        && (trial(69,2,1345,5)||trial(67,2,1345,5)||trial(65,2,1345,5)))return true;
    if(width>S/2000)return false;
    if(go(80,2,1320)||go(82,2,1330)||go(84,1,1280)||go(82,1,1270)||go(80,1,1280))return true;
    if(width>S/9000)return false;
    if(go(78,1,1300)||go(81,1,1300)||go(84,1,1280)||go(80,2,1320)||go(82,1,1360))return true;
    if(width<=S/1250){
      for(int mm:{78,80,82,83,84,81,79,85,86,87,88,76,74,89,90}){
        for(int g:{1270,1280,1320,1350,1400,1430,1450})if(go(mm,1,g))return true;
        for(int g:{1320,1330,1340,1350,1360,1310,1300})if(go(mm,2,g))return true;
      }
    }
    if(width<=S/6500){
     for(int mm=755;mm<921;mm+=5)
      for(int g=1250;g<1380;g+=3)
       for(int d:{1,2})if(go(mm,d,g)||go(mm,d,g+1000))return true;
    }
  }
  if(i==22 || i==23){
   if(go(80,2,1580)||go(78,2,1540)||go(81,2,1550)||go(82,1,1380))return true;
   if(width<=S/1500){
    for(int m:{77,76,79,80,83,81,84,85,86,87,88})
     for(int shift:{500,530,560,595,615})if(go(m,2,1000+shift))return true;
   }
  }
  if(i>=6 && i<=10){
   if((i==7 || i==8) && U.h>=S && (go(74,1,1380)||go(73,1,1380)||go(73,1,1)))return true;
   if(go(74,1,0)||go(78,1,0)||go(82,1,0)||go(72,1,1380)||go(76,1,1380))return true;
   if(width<=S/700 && (U.h<S || (i>=6 && i<=8))){
    auto ok=[&](int mode){
     int shifts[]={0,345,155,210,280,345};
     for(int m:{71,67,65,69,73,75,63})
      if(trial(m,mode==1?1:2,1000+shifts[mode],mode))return true;
     if(width>S/1800)return false;
     for(int m:{71,65,68,74,76,78,80,63,61})for(int d:{2,1})
      for(int h:{0,-20,20,-40,40,65,-65,95,-95,120,-120})
       if(trial(m,d,1000+shifts[mode]+h,mode))return true;
     return false;
    };
    if(ok(1)&&ok(5)&&ok(2)&&ok(3)&&ok(4))return true;
   }
  }
  if(i>=9 && i<=21){
   if(U.h>=S && (go(74,2,0)||go(74,1,0)||go(76,2,0)||go(72,2,0)||go(78,1,0)))return true;
   if(go(m,dam0,1))return true;
   if(go(70,2,1460)||go(72,2,1480)||go(70,1,1350)||go(68,2,1420))return true;
   if(U.l>=S && (go(75,2,1490)||go(76,2,1510)||go(72,1,1390)))return true;
   if(width>S/700)return false;
   static int pidx=-1,keep[13][3];
   if(pidx!=i){pidx=i;for(auto &ar:keep)ar[0]=0;}
   int first[]={0,440,150,155,180,190};
   auto local=[&](int mode){
    auto test=[&](int m,int d,int g){
     if(!trial(m,d,g,mode))return false;
     keep[mode][0]=m;keep[mode][1]=d;keep[mode][2]=g;
     return true;
    };
    auto &c=keep[mode];
    if(c[0] && (c[2]<2000||width<=S/1400) && trial(c[0],c[1],c[2],mode))return true;
    if(mode>=6){
     int center[]={606,508,420,363,313,261,187};
     int sh=center[mode-6]+(i==14?6:i==15?-2:-8);
     if(test(71,2,1000+sh)||test(71,2,1009+sh))return true;
     if(width>S/1700)return false;
     if(test(71,2,2000+sh)||test(71,2,2008+sh)||test(705,2,1995+sh))return true;
     if(width>S/4300)return false;
     for(int dd:{0,5,10,-5,15,-10,20,-15,25,35,-25,50,65}){
      if(test(71,2,3000+sh+dd)||test(705,2,2995+sh+dd))return true;
     }
     if(width>S/16000)return false;
     for(int mm:{710,705,700,695,715,720,690,730,740,680})
      for(int dd=-45;dd<=80;dd+=2)if(test(mm,2,4000+sh+dd))return true;
     return false;
    }
    int sh=first[mode],ad=i<13?50:i==13?35:i==14?15:i==15?0:i==16?-5:i==17?-15:-25;
    if(mode==1)ad=i<14?-20:-5;
    if(test(71,2,1000+sh+ad)||test(71,2,1020+sh+ad))return true;
    if(mode==1&&(test(68,2,1420)||test(68,1,1330)||test(67,1,1300)))return true;
    if(width>S/1400)return false;
    if(test(71,2,2010+sh+ad)||test(72,2,2020+sh+ad)||test(71,2,2000+sh+ad))return true;
    if(width>S/2500)return false;
    if(i>=14 && i<=16 && mode>=3)return false;
    for(int dd:{0,10,-10,20,-20,30,45,65,80,100,-30,-50,-70,-90})
       if(test(71,2,1000+sh+ad+dd))return true;
    if(width>S/4800)return false;
    for(int mm:{70,72,71,69,68,73,74,66,76,78})
     for(int dd:{5,10,-5,0,15,20,-15,25,30,-25,40,-40,60,-60,80})
       if(test(mm,2,2000+sh+ad+dd))return true;
    if(width>S/18000)return false;
    for(int mm:{71,72,70,73,69,68,74,67,66,64,76,78,80,82})
     for(int h:{2,1,0})for(int sh2=20;sh2<620;sh2+=10)
      if(test(mm,h,1000+sh2))return true;
    if(width>S/50000)return false;
    for(int mm:{710,715,705,720,700,730,690,740,680,750,660,780,800,820,840,850,620})
     for(int sh2=20;sh2<=600;sh2+=4)if(test(mm,2,4000+sh2))return true;
    return false;
   };
   if(i>=14 && i<=16){
    if(local(1)&&local(2)){
     if(local(4)&&local(3)&&local(5))return true;
     if(width<=S/1400 && local(10)&&local(9)&&local(8)&&local(11)&&local(7)&&local(6)&&local(12))return true;
    }
   }else if(local(1)&&local(4)&&local(3)&&local(2)&&local(5))return true;
   if(width>S/20000)return false;
  }
  if((m!=last||dam0!=ld||lg!=1)&&go(m,dam0,1))return true;
  if(width>S/1800)return false;
  if(go(m-2,dam0,1)||go(m+2,dam0,1)||go(m,3-dam0,1)||go(m,dam0,0))return true;
  if(width>S/10000)return false;
  if(i>=10 && i<=20){
    if(go(706,2,4407)||go(704,2,4401)||go(706,2,4398))return true;
    if(go(70,2,1450)||go(72,2,1440)||go(74,1,1370)||go(70,1,1370))return true;
    if(width>S/67000)return false;
    for(int num:{706,704,702,708,710,690,700,720,730,740})
     for(int sh:{401,404,407,395,410,420,440,460,480,385})if(go(num,2,4000+sh))return true;
  }
  if(width>S/20000)return false;
  for(int j:{0,-1,1,2,-2,4,-4,6,-6})for(int dam:{1,2,0})
     if(go(m+j,dam,1)||go(m+j,dam,0)||go(m+j,dam,1380))return true;
  if(width>S/160000)return false;
  for(int mm=54;mm<=90;mm++)for(int dam:{0,1,2})for(int grid:{0,1,2,3,1380,1410,1440,1470})
     if(go(mm,dam,grid))return true;
  return false;

 }
};
// First argument after the index is now the actual slope a.
void check(int i,I u,I b,int n=0){
 if(++checks%5000==0)cerr<<checks<<" nodes, center "<<val(b)<<", "<<val(u)<<endl;
 try{
  if(u.l==0){
   I u0=rt(u/b);I c=u0;
   // Use a direct interval [0,u] here.
   c=I(0,c.h);
   I ell=2*(rt(1+c)-1);
   I f=(1+c)*ell,Z0=1/(1-ell);
   I upgap=sq(u0)*(1+(1+c)*b)+f*Z0*b-e;
   if((upgap+rat(9,10)*(sq(u0)*(1+c)+f)*Z0).h<0)return;
  }
  Box box;if(box.pass(i,u,b))return;
 }catch(Split&){}
 if(n>=MAXDEPTH){
  cerr.precision(13);cerr<<"unresolved  b="<<val(b)<<" a="<<val(u)<<" n="<<n<<"\n";
  throw runtime_error("no certificate");
 }
 if(u.h-u.l>b.h-b.l){Z m=(u.h+u.l)/2;check(i,I(u.l,m),b,n+1);check(i,I(m,u.h),b,n+1);}
 else{Z m=(b.h+b.l)/2;check(i,u,I(b.l,m),n+1);check(i,u,I(m,b.h),n+1);}
}

// For b<=.45 the necessary scaled gap is affine in b. Check its two
// endpoints using v=1/(1+u) to cover the entire half-line u>=0.
void small(I v,int depth=0){
 ++checks;
 try{
  I h=1-v, r=rat(2,3)*h, Y=sq(v)+v*r, d=rt(sq(h)+v*r)+rt(Y);
  I el=2*(rt(Y)-v)/d;
  auto head=[&](I b){
    return sq(h)/sq(d)-b*e*sq(h)/(1-el)+(k*b-e)*Y*el/(1-el)-e;
  };
  I b=rat(45,100);
  I left=v*head(0)-e*sq(h)*(v+r);
  I right=sq(v)*head(b)+sq(h)*((w*b-e)*Y-b*e);
  if(left.h<0 && right.h<0)return;
 }catch(Split&){}
 if(depth>=MAXDEPTH)throw runtime_error("small slopes unresolved");
 Z mid=(v.l+v.h)/2;
 small(I(v.l,mid),depth+1); small(I(mid,v.h),depth+1);
}

int main(int argc,char** argv){


 small(I(0,S));
 cout<<"Small slopes passed, "<<checks<<" boxes"<<endl;
 for(int i=0;i+1<int(sizeof(knots)/sizeof(Knot));++i){
  if(argc>1 && i!=atoi(argv[1]))continue;
  long long old=checks;
  I b(S*knots[i].b/1000,S*knots[i+1].b/1000);
  check(i,I(0,S),b);
  check(i,I(S,11*S/10),b);
  check(i,I(11*S/10,5*S),b);
  cout<<i<<" passed, "<<checks-old<<" boxes"<<endl;
 }
 cout<<(argc>1?"Single interval finished.":"All parameter intervals certified.")<<" Total boxes: "<<checks<<endl;
}
