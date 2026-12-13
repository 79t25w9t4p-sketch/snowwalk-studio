// Geometry is in metres. +Z looks across the lake towards the dining hall.
constexpr float deck=L+.52f;
const V center={0,deck,18.85f};
const V concrete={123,127,126},snowTint={223,229,232};
V around(float index,float r,float elevation){
 float a=index*kPi/3.f+.142f;
 return center+V{r*sinf(a),elevation,-r*cosf(a)};
}
struct Builder{
 Frame& fr; bool flip;
 V pv(V a){
  if(flip)a.y=2*L-a.y;
  return fr.project(a);
 }
 void face(V a,V b,V c,V d,V color){
   a=pv(a);b=pv(b);c=pv(c);d=pv(d);
   fr.tri(a,b,c,color,color,color);
   fr.tri(a,c,d,color,color,color);
 }
 void beam(V a,V b,float width,float height,V color,float topLight=1.22f){
   V up={0,height,0};V r=unit(cross3(b-a,up))*(width*.5f);
   face(a+r,b+r,b+r+up,a+r+up,color*.9f);
   face(a-r,b-r,b-r+up,a-r+up,color*.81f);
   face(a-r,a+r,a+r+up,a-r+up,color);
   face(b-r,b+r,b+r+up,b-r+up,color);
   face(a-r+up,b-r+up,b+r+up,a+r+up,color*topLight);
   face(a-r,b-r,b+r,a+r,color*.52f);
 }
 void postBox(V a,float w,float height,V color){
   V p={w*.5f,0,0};
   beam(a-p,a+p,w,height,color);
 }
 void stoneRail(V a,V b,int N){
   V up={0,1,0};
   for(int i=0;i<=N;i++){
    V o=mix(a,b,i/(float)N);
    float v=.957f+.04f*sinf(o.x*13);
    postBox(o,.148,.633,concrete*v);
    postBox(o,.181,.113,concrete*.71f);
    postBox(o+.578f*up,.16f,.062,concrete*1.05f);
    postBox(o+.641f*up,.16f,.023,snowTint*.96f);
    if(i==0)continue;
    V p=mix(a,b,(i-1)/(float)N);
    beam(p+up*.135f,o+up*.135f,.077,.071,concrete*.92f);
    beam(p+up*.48f,o+up*.48f,.10,.089,concrete*1.05f);
    beam(p+up*.566f,o+up*.566f,.101,.018,snowTint);
   }
 }
 void span(V a,V b,int n){
  V cross=unit(cross3(b-a,V{0,1,0}));
  V up={0,1,0};
  beam(a-.54f*up,b-.54f*up,1.61,.43,concrete*.51f);
  beam(a-.115f*up,b-.115f*up,1.68,.115,concrete);
  beam(a,b,1.56,.012,concrete*1.17f);
  for(int j=0;j<n;j++){
    V p=mix(a,b,j/float(n)),q=mix(a,b,(j+1)/float(n));
    beam(p-up*.32f,q-up*.32f,1.64,.102,concrete*(.67f+.089f*cosf(j*19)));
  }
  for(float side:{-1.f,1.f}){
    V v=cross*(side*.752f);
    stoneRail(a+v,b+v,n);
    beam(a+v,b+v,.155,.036,snowTint*.91f);}
 }
 void pole(V a){
   for(int k=0;k<22;k++){
    float t=k*kPi/11.f,t1=(k+1)*kPi/11.f;
    V A={cosf(t),0,sinf(t)},B={cosf(t1),0,sinf(t1)};
    V base=a+.167f*A,baseB=a+.167f*B;
    V col=V{185,98,91}*(.806f-.21f*cosf(t)-.059f*sinf(t));
    for(int j=0;j<9;j++){
     V v={0,j*.3f,0},w=v+V{0,.301f,0};
     float g=1-.23f*sm(5,8,j)-.18f*sm(2,0,j);
     face(base+v,baseB+v,baseB+w,base+w,col*g);}
   }
   postBox(a,.306,.139,concrete*.62f);
 }
 V roofPt(int i,float u,float r){
   V p=mix(around(i,3.28f,0),around(i+1,3.28f,0),u);
   float rise=.109f*powf(abs(2*u-1),4)*r*r*r;
   return mix(center,p,r)+V{0,2.891f+1.46f*powf(1-r,1.37f)+rise,0};
 }
 void roofFace(int i){
  V up={0,1,0};V tile={129,59,53};
  V a=around(i,3.03f,2.59f),b=around(i+1,3.03f,2.59f);
  beam(a,b,.105,.23,V{83,164,186});
  beam(a+.201f*up,b+.201f*up,.129,.053,V{56,77,83});
  beam(a-.038f*up,b-.038f*up,.115,.046,V{98,47,37});
  face(center+up*2.737f,a+.147f*up,b+.147f*up,center+up*2.737f,white(52));
  face(a+.147f*up,roofPt(i,0,1),roofPt(i,1,1),b+.147f*up,V{84,50,46});
  for(int j=0;j<27;j++){
    float u=j/27.f,v=(j+1)/27.f;
    for(int k=0;k<16;k++){
      float r=k/16.f,s=(k+1)/16.f;
      V A=roofPt(i,u,r),B=roofPt(i,v,r),C=roofPt(i,v,s),D=roofPt(i,u,s);
      float h=noise(12*u+3*i,9*r)*.5f+.38f*noise(69*u,23*r)+.18f*(1-r);
      float light=.93f+.055f*cosf(i*kPi/3)+.04f*noise(j,k);
      face(A,B,C,D,tile*light);
      float cover=.18f+.78f*sm(-.52f,.29f,h);
      float seam=.043f+.104f*(1-cover);
      if(k<15||h>.14f){
       V e=up*(.016f+.035f*cover);
       face(mix(A,B,seam)+e,mix(B,A,seam)+e,mix(C,D,seam)+e,mix(D,C,seam)+e,
            mix(tile,snowTint,cover)*light);
      }
      V rr=.038f*up;
      if(!flip)fr.line(A+rr,D+rr,.016f,mix(tile,snowTint,sm(.05f,.49f,h))*.975f);
    }
    V lip=roofPt(i,u,1);
    if(!flip)fr.line(lip,lip+up*.036f,.034f,tile*.84f);
  }
  V a0=roofPt(i,0,0);
  for(int k=1;k<=19;k++){
   V a1;
   if(k<=16)a1=roofPt(i,0,k/16.f);
   else a1=roofPt(i,0,1)+unit(around(i,1,0)-center)*(.051f*(k-16))+.018f*sq(float(k-16))*up;
   V p=a0,q=a1;if(flip){p.y=2*L-p.y;q.y=2*L-q.y;}
   fr.line(p,q,.062,tile);
   fr.line(p+up*(flip?-.052f:.052f),q+up*(flip?-.052f:.052f),.027,snowTint*.928f);
   a0=a1;}
 }
 void make(){
   V up={0,1,0};
   for(float side:{-1.f,1.f}){
     V a=center+V{side*2.20f,0,0},b=center+V{side*7.27f,0,.28f},c=center+V{side*10.97f,0,1.40f};
     span(a,b,3);span(b,c,2);span(c,c+V{side*5,0,.47f},3);}
   for(int i=0;i<6;i++){
     V a=around(i,2.95f,0),b=around(i+1,2.95f,0);
     face(a,b,b-.59f*up,a-.59f*up,V{68,72,70});
     beam(a-.148f*up,b-.148f*up,.055,.128,concrete);
     face(center,a,b,center,V{109,110,106});
     if(i!=1&&i!=4){
       beam(a+.074f*up,b+.074f*up,.138,.305,V{136,139,140});
       stoneRail(a,b,2);
       beam(a,b,.095,.021,snowTint*.86f);}
     pole(around(i,2.39f,0));
     V p=around(i,2.22f,0),q=around(i+1,2.22f,0);
     if(i!=1&&i!=4){
       beam(p+up*.396f,q+up*.396f,.39,.076,V{79,49,39});
       for(float d:{.1f,.54f,.9f})postBox(mix(p,q,d),.092,.903,white(49));
       for(int j=0;j<3;j++)beam(p+up*(.64f+.118f*j),q+up*(.64f+.118f*j),.062,.062,V{81,52,45});}
     roofFace(i);}
   V p=center+4.31f*up;if(flip)p.y=2*L-p.y;
   V axis=up*(flip?-1.f:1.f);
   fr.line(p,p+.269f*axis,.087f,V{93,55,55});
   fr.line(p+.262f*axis,p+.285f*axis,.127f,V{119,67,63});
   fr.line(p+.362f*axis,p+.37f*axis,.074f,snowTint);
 }
};
