constexpr float L=-.51f,lake=L,shore=37.f,wall=37.f,FL=1060.f;
Map canopy,bark,roofline;
const V frost={223,229,236};
V back(float u,float v){
 // Far shore textured from the rain photograph at its surveyed waterline.
 float x=727+u;
 if(x<0)x=102.f+80.f*sinf(-x*.005f)+22*noise(x*.021f,v*.018f);
 if(x>1176)x=1056+114*cosf((x-1176)*.013f);
 float y=min(1155.f,1155.f+(v-1155.f)*.76f);
 V a=school.sample(x,max(762.f,y));
 if(y<794){
   float offset=(x-386)*.372f+462;
   V upper=roofline.sample(min(818.f,max(153.f,offset)),max(755.f,1025.f+(y-760.f)*.37f));
   float gray=upper.y;
   upper=upper*V{.93f,.965f,.99f}+white(21+sm(105,174,gray)*30);
   upper=mix(upper,V{213,220,229},sm(982,939,1025+(y-760)*.37f));
   float isTree=sm(2,22,a.y-a.x)*sm(220,94,a.y);
   float cutoff=745+noise(x*.018f,.077f)*29+noise(x*.084f,7)*10;
   if(y<762&&isTree>.55f)a=school.sample(x,762+min(170.f,(762-y)*.8f));
   a=mix(upper,a,sm(760,787,y)+(1-sm(760,787,y))*isTree*sm(cutoff-30,cutoff,y));
 }
 // A winter shader concentrates snow on brighter, upward-facing leaf clusters.
 float lum=dot3(a,V{.25,.58,.17});
 float vegetation=sm(3,31,a.y-a.x)*sm(200,132,lum);
 float clusters=noise(x*.16,y*.15)*.3f+noise(x*.43,y*.62)*.31f+noise(x*.042f,y*.065f)*.19f;
 float snow=sm(.5,.89,clusters+(lum-69)*.007f)*vegetation;
 V c=mix(a,white(lum),.31f)*V{1.0f,.975f,.979f};
 if(y>1065&&y<1156&&x>510&&x<634){float m=sm(510,540,x)*sm(634,600,x)*sm(1065,1078,y)*sm(1156,1136,y);V blurred=(school.sample(x-2,y)+school.sample(x+2,y)+school.sample(x,y-2)+school.sample(x,y+2))*.25f;c+=m*((a-blurred)*.92f+white(5));}
 return rockLetters(x,y,mix(c,frost*.92f,snow*.97f));
}
float edge(float x){return -.0021f*sq(x-1.3f);}
float postX(int i){return .24f+i*2.35f;}
V base(int i){float x=postX(i);return {x,0,edge(x)-.116f};}
V sideReflection(float,float,V,float,float,float,V);
V water(float x,float z,V d,float t){
 float k=clamp1(z/shore);
 float a=noise(x*2.36f+.41f*t,z*5.7f-.92f*t);
 float b=noise(6.1f*x-.29f*t,17.8f*z+1.32f*t);
 float c=noise(11.3f*x+.86f*t,33*z-1.89f*t);
 float w=a*.47f+b*.38f+c*.18f;
 float h=noise(x*2.28f+.9f*t,12*z-.53f*t);
 float horiz=610.f*tanhf(((x+d.x*(wall-z)/max(.15f,d.z))*FL/wall)/610.f);
 float vert=1155.f+d.y/max(.15f,d.z)*(wall-z)*FL/wall;
 float ripple=sm(1,.87,k);
 V refl=back(horiz+18.f*h*ripple, min(1155.f,vert+(28+sm(1,.24,k)*115)*w*ripple));
 refl=sideReflection(x,z,d,w,h,0,refl);
 float gloss=sm(.92,.22,-d.y);
 V pond={52,68,65};
 V col=mix(pond,refl,(.12f+.51f*gloss)*(.92f+.11f*w));
 col+=white((a*5+b*6+c*4+h*3)*(.54f+.63f*gloss));
 return mix(col,V{34,47,45},sm(.91,1,k)*.39f);
}
