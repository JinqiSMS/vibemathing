struct Restrict {
 L n;
 int w[6]={};
 int corners=6;
 void place(const B &b){
    int mask=0;
    for(int i=0;i<3;i++){
        if(!b[i])mask|=1<<(2*i);
        if(b[i+3]==n*(2-(i==2)))mask|=2<<(2*i);
    }
    int pop=__builtin_popcount(mask);
    corners-=pop==3;
    while(mask){
       int i=__builtin_ctz(mask);mask&=mask-1;
       w[i]=max(0,w[i]-(pop==1?2:1));
    }
 }
 int limit(int k)const{
   return k*2+corners-accumulate(w,w+6,0);
 }
 bool impossible(const T&lo,const T&hi,int k)const{
    if(limit(k)<0)return true;
    for(int i=0;i<3;i++)if((w[2*i]&&lo[i]>0)||(w[2*i+1]&&hi[i]<n*(2-(i==2))))return true;
    return false;
 }
};
