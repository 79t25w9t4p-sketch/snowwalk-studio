V sideReflection(float x,float z,V d,float w,float h,float unused,V refl){
 if(d.x<-.1f && x> -13.18f){
   float span=(-13.18f-x)/d.x;
   float k0=sm(22.f,13.f,z+span*d.z)*sm(.04f,.7f,-d.x);
   if(k0>.01f){
     V U={x,L,z};
     V R={d.x,-d.y+.066f*w,d.z+.018f*h};
     float fac=dot3(R,front);
     float V0=dot3(hall-U,front)/fac;
     V P=U+R*V0;
     float ux=dot3(P-hall,across);
     V view=V{91,105,111};
     float sx=abs(ux+1.7f*w);
     float mask=sm(2.7f,5.6f,sx)*sm(25.f,14.f,P.y);
     V reflected=back(258+69*sinf(.32f*ux),932+135*sinf(.146f*P.y+.19f*w))*.86f;
     view=mix(view,reflected,mask);
     if(L-span*d.y+.15f*w<.14f)view=V{61,67,68};
     refl=mix(refl,view,k0*.81f);
   }
 }
return refl;
}
