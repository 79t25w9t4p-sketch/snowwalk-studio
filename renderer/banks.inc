   float sideDist=999.f;
   if(d.x<-.01f)sideDist=(-13.18f-eye.x)/d.x;
   if(d.x>.01f)sideDist=(13.73f-eye.x)/d.x;
   V bank=eye+d*sideDist;
   if(d.x<-.01f && sideDist<tw && bank.z<shore && bank.y>lake){
     float hit;V result=west(eye,d,sideDist,bank,hit);
     if(bank.z>26.f&&bank.y>.56f){
       float td=(wall-eye.z)/max(.02f,d.z);V r=eye+d*td;
       V far=mix(back(FL*r.x/wall,1155-(r.y-L)*FL/wall),V{199,209,219},.052f);
       float fade=sm(26.2f,36.95f,bank.z+.43f*noise(bank.z*1.7,bank.y*2.2));
       result=mix(result,far,fade);hit=mix(hit,td,fade);
     }
     col[n]=result;zbuf[n]=hit;continue;
   }
   if(sideDist<tw && bank.z>0 && bank.z<shore && bank.y>lake){
     float u=933+190*sinf((atan2f(bank.x,bank.z+2.45f)+.69f)*3.85f)+7*noise(bank.z*.45f,bank.y*.67f);
     float v=936+147*cosf(.21f*bank.y+.31f);
     V sides=back(u-727.f,v);
     float border=sm(24.5f,34.6f,bank.z+1.25f*noise(1.53*bank.z,bank.y*1.39f)+.74f*noise(5*bank.z,bank.y*4));
     if(border>.0f){
       float td=(wall-eye.z)/max(.02f,d.z);V r=eye+d*td;
       V far=back(FL*r.x/wall,1155-(r.y-L)*FL/wall);
       sides=mix(sides,far,border);
     }
     sides=mix(sides,V{199,209,219},.052f);
     if(bank.y<.32f){
       sides=V{65,70,69}+white(19*noise(5*bank.z,bank.y*8)+10*noise(37*bank.z,bank.y*25));
       if(bank.y>.239)sides=frost*.84f;}
     col[n]=sides;zbuf[n]=sideDist;continue;
   }
