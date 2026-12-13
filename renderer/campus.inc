
const V front={-.8944272f,0,.4472136f},across={.4472136f,0,.8944272f};
const V hall={-32.7f,0,24.1f},libpos=hall+front*23.8f+across*4.83f;
float heightAt(V P){return .073f+clamp1((-P.x-15.1f)/6.8f)*.54f;}
V pavement(float x,float z,bool upper){
 float q=upper?-z:-13.18f-x;
 float u=upper?x:z;
 float a=noise(x*1.4f,z*1.33f),b=noise(x*5,z*7),c=noise(34*x,27*z),m=noise(99*x,119*z);
 float grain=grit.tile(x/1.58f,z/1.58f).y-105.f;
 grain=43.f*tanhf(grain/43.f);
 float detailed=upper?1.f:.16f+.8f*sm(13,0,z);
 grain*=detailed;m*=detailed;c*=.55f+.45f*detailed;
 float dye=grain*.38f+a*5+b*5+c*7+7*m;
 float mixSnow=.36f+.31f*a+.163f*b+.147f*c+.135f*m+.0051f*grain+.16f*noise(.52f*x,.52f*z);
 V col={78,86,56};
 float grass=1;
 float avenue=dot3(hall-V{x,0,z},front);
 if(q<1.99f){
  col=V{42,109,143}+white(12+grain*.32f);grass=0;
  mixSnow-=.23f-.254f*sm(.91f,.25f,q)-.196f*sm(1.5,1.84,q);
  if(q<.166f)col=V{89,97,100};
  float shade=sm(1.2f,.18f,q)*(.6f+.21f*noise(u*.94f,q*2.51f));col*=1-.27f*shade;
  if(q>.22f&&q<1.78f&&a>.032f)col=mix(col,V{123,146,161},.25f*sm(.03,.54,a));
  if(q>1.8f){col=white(67-41*sm(.21,.1,abs(fr(u*24)-.5f))*sm(.079,.049,abs(q-1.89f)));mixSnow-=.068f;}
 }else if(upper){
   if(q>3.99f){col=V{152,60,60};mixSnow-=.28;grass=0;}
 }else if(avenue<11.63f){
   grass=0;
   if(avenue<3.51f){
     col=white(132+stone.tile(.82f*x,.82f*z).y*.151f);mixSnow-=.24f;
   }else{
     float r=avenue-3.51f;
     col=V{63,69,73}+white(5*a+grain*.29f);
     mixSnow=-.07f+.21f*a+.16f*b+.06f*c+.08f*m+.43f*sm(2.f,0.f,min(r,8.12f-r));
     col=mix(col,V{109,118,128},.22f+.17f*a);
     col*=.94f-.134f*sm(1.f,.29f,abs(abs(r-4.06f)-1.87f));
     if(abs(r-4.06f)<.066f&&fr(dot3(V{x,0,z},across)/4.97f)<.46f)col=V{170,154,109};
     if(r<.16f||r>7.94f){col=white(147);mixSnow+=.32f;}
     else if(r<.32f||r>7.80f)col=white(46);
   }
 }else if((q>4.67f&&q<6.33f)||(abs(z-7.74f)<.82f&&q<5.f)){
   grass=0;col=V{142,57,59};mixSnow-=.24f;
 }else if(z<1.1f){col=V{40,116,154};mixSnow-=.23f;grass=0;}
 if(grass>.5f){
    col+=white(11*m+12*c+6*a+7*noise(x*17,z*14));
    mixSnow+=.013f+.09f*noise(1.3f*x,3.2f*z);
 }
 if(upper&&q>.38f&&q<1.79f){
   float xx=x*.79f,yy=(q-1.14f)*3;
   int idx=(int)floorf(xx);float yy1=yy-.30f*rn[idx&1023][772];
   float r=sq((fr(xx)-.51f)*8)+sq((yy1+.43f)*3);
   float l=sq((fr(xx)-.1f)*8)+sq((yy1-.46f)*3);
   mixSnow-=.33f*sm(1.7f,.25f,min(r,l)+.32f*m+.38f*b);
 }
 V res=mix(col+white(dye),frost+white(dye*.41f),sm(.202f,.52f,mixSnow));
 if(upper)res*=.935f-.29f*sm(.48f,.03f,q);
 else res*=.954f-.1f*grass+.05f*a;
 if(q>.13f && q<4.62f){
   int i=int(floorf(x*1.86f)),j=int(floorf(z*1.86f));float seed=rn[(i+94)&1023][(j+161)&1023];
   if(seed>(q<1.8f?.61f:-.24f)){
      float X=fr(x*1.86f)-.5f-.35f*rn[(i+420)&1023][(j+161)&1023],Z=fr(z*1.86f)-.5f-.35f*rn[(i+94)&1023][(j+121)&1023];
      if(abs(X)<.136f&&abs(Z)<.136f){
         float az=seed*39.52f;float a1=(X*cosf(az)+Z*sinf(az))*11.2f;
         float b1=(X*sinf(az)-Z*cosf(az))*25+.28f*a1*a1;
         float r=a1*a1+b1*b1*(1.f+abs(a1));
         res*=1-.39f*sm(1.92f,.83f,r);
         res=mix(res,V{98,67,40}+white(23*seed+14*a1+6*m+32*sm(.1f,0,abs(b1))),sm(1.1f,.79f,r));
      }
   }
 }
 if(!upper){
   float ao=0;
   if(abs(x+16.55f)<2.1f)for(float zz:{-.87f,12.72f,16.f,22.6f,28.5f,34.51f})ao=max(ao,sm(2.54f,0.f,sq(x+16.55f)+sq(z-zz)));
   if(abs(x+20.83f)<2.2f)for(float zz:{-.86f,1.72f,18.38f,21.36f,26.6f,31.72f,36.7f})ao=max(ao,sm(2.64f,0.f,sq(x+20.83f)+sq(z-zz)));
   res*=1.f-.29f*ao-.10f*sm(.3f,.03f,abs(avenue-11.63f));
 }
 return res;
}
#include "reflection.inc"
V west(V E,V d,float dist,V B0,float&hit){
 hit=dist;
 if(B0.y<.073f){
   float u=B0.z,v=B0.y;
   float joint=sm(.027f,0,fr(u*1.9f+floorf(v*4.f)*.39f))+sm(.046f,0,fr(v*4.f));
   V stone=V{68,73,72}+white(19*noise(4*u,10*v)+11*noise(43*u,33*v)+8*noise(104*u,66*v)-19*joint);
   return v>.048f?frost*.88f:stone*(.61f+.4f*sm(lake,-.22,v));}
 float D=dot3(d,front),A=dot3(d,across);
 float sb=dot3(hall-E,front)/D,sl=dot3(libpos-E,front)/D;
 if(d.y<0){
   float t=(.073f-E.y)/d.y;
   if(E.x+d.x*t < -15.1f){
      t=(.073f+(-15.1f-E.x)*.0794118f-E.y)/(d.y+d.x*.0794118f);
      if(E.x+d.x*t < -21.9f)t=(.613f-E.y)/d.y;
   }
   if(t<sb+16&&t>dist-.001f){
     V p=E+d*t;hit=t;
     return pavement(p.x,p.z,false);
   }
 }
 float x=dot3(E+d*sb-hall,across),y=E.y+sb*d.y;
 hit=107;
 float X=d.x+1.85f*d.z,Y=d.y;
 float clouds=noise(X*3,Y*4)*4.5f+noise(X*8,Y*9)*1.7f+noise(X*17,Y*19)*.95f;
 V sky=V{220,225,230}+white(clouds-Y*12);
 float elev=d.y/max(.1f,D);
 // The distant treeline should break around the library, not cut it with a horizontal fog stripe.
 float crown=.254f+.035f*noise(x*.25f,8.7f)+.014f*noise(x*1.08f,2.6f);
 if(elev<crown+.04f){
   hit=sb+(elev<crown?15.f:42.f);
   V trees=back(227+92.f*sinf(.28f*x),1127-elev*1070+37*noise(x*.92,elev*42));
   return mix(trees,sky,.15f+.85f*sm(crown-.024f,crown+.04f,elev));}
 return sky;
}
