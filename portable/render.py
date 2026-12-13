"""Simple perspective geometry and repeatable atmospheric effects; outputs H.264."""
import math
import random
import shutil
import subprocess
import tempfile
from pathlib import Path
from PIL import Image, ImageDraw

def rgb(c):
    return tuple(int(c[i:i+2],16) for i in (1,3,5))

def mix(a,b,t):
    return tuple(max(0,min(255,round(x+(y-x)*t))) for x,y in zip(a,b))

def mesh(scene):
    out=[]
    snow=(227,233,235)
    def box(x,y,z,w,h,d,c,cap=False):
        a,b=x-w/2,x+w/2
        m,n=z-d/2,z+d/2
        t=y+h
        A,B,C,D=(a,y,m),(b,y,m),(b,y,n),(a,y,n)
        E,F,G,H=(a,t,m),(b,t,m),(b,t,n),(a,t,n)
        for face,k in [((A,B,F,E),.06),((B,C,G,F),.22),((C,D,H,G),.15),((D,A,E,H),.28)]:
            out.append((face,mix(c,(25,35,40),k)))
        out.append(((E,F,G,H),snow if cap else mix(c,snow,.12)))
    for o in scene["objects"]:
        x,z=o["pos"]; w,h,d=o["size"]; c=rgb(o["color"]); kind=o["kind"]
        if kind=="building":
            box(x,0,z,w,h,d,c,True)
            f=z-d/2
            stories=max(1,min(7,int(h/2.5)))
            panes=max(2,min(9,int(w/1.7)))
            for i in range(stories):
                y=(i+.26)*h/stories
                for j in range(panes):
                    sx=x+((j+.5)/panes-.5)*w
                    if i==0 and abs(sx-x)<w*.18: continue
                    box(sx,y,f-.06,w/panes*.58,h/stories*.47,.13,(61,82,98))
            entry=min(w*.38,6)
            for j in range(4):
                box(x,0,f-1.45+j*.30,entry+1,(j+1)*.13,.32,(123,132,135),j%2==0)
            hh=min(h*.63,3.8)
            box(x,.5,f-.09,entry*.57,max(.28,hh-.5),.19,(37,47,51))
            for dx in (-entry*.42,entry*.42):
                box(x+dx,.43,f-1.15,.23,max(.30,hh-.43),.25,(177,177,165))
            box(x,hh,f-.70,entry,.30,1.7,c,True)
        elif kind=="tree":
            box(x,0,z,min(.45,w*.12),h*.79,min(.43,d*.12),(79,65,55))
            g=random.Random(round((x*999+z)*100))
            for j in range(10):
                bx=x+g.uniform(-.32,.32)*w; bz=z+g.uniform(-.32,.32)*d
                by=h*g.uniform(.51,.91)
                rx=w*g.uniform(.22,.43); rz=d*g.uniform(.22,.43)
                low=[(bx+rx*math.cos(t*math.tau/6),by-h*.08,bz+rz*math.sin(t*math.tau/6)) for t in range(6)]
                high=(bx,by+h*.18,bz); base=(bx,by-h*.21,bz)
                for q in range(6):
                    out.append(((low[q],low[(q+1)%6],high),mix(c,snow,g.uniform(.07,.31))))
                    out.append(((low[q],low[(q+1)%6],base),mix(c,(24,40,36),.24)))
        elif kind=="lamp":
            box(x,0,z,.12,h,.12,c)
            for dx in (-.27,.27):
                box(x+dx,h-.33,z,.22,.23,.24,(230,207,153),True)
            box(x,h-.21,z,.68,.07,.1,c)
        elif kind=="railing":
            along=d>=w; length=d if along else w
            n=max(2,min(28,int(length/.65)+1))
            for j in range(n):
                k=length*(j/(n-1)-.5)
                box(x+(0 if along else k),0,z+(k if along else 0),.12,h,.12,c,j%3==0)
            box(x,h*.84,z,.13 if along else w,.12,d if along else .13,c,True)
            box(x,h*.29,z,.08 if along else w,.08,d if along else .08,c)
        elif kind in ("pond","path"):
            box(x,-.16 if kind=="pond" else -.07,z,w,.18 if kind=="pond" else .09,d,c)
            if kind=="pond":
                for k in range(10):
                    q=(k+.5)/10
                    box(x+math.sin(k*3.7)*w*.27,.023,z+(q-.5)*d,w*(.12+q*.27),.004,.03,mix(c,snow,.12))
            else:
                for j in range(9):
                    for side in (-1,1):
                        box(x+side*w*.46,.022,z+(j/9-.44)*d,w*.07,.003,d*.065,snow)
        elif kind=="bridge":
            # Positive world Z is the bridge direction.
            n=12
            for j in range(n):
                u=(j+.5)/n
                zz=z+(u-.5)*d
                y=.18+math.sin(math.pi*u)*max(.1,h-.18)
                box(x,y-.10,zz,w,.17,d/n+.015,c,True)
                for side in (-1,1):
                    xx=x+side*w*.46
                    box(xx,y+.04,zz,.13,.66,.15,c,True)
                    box(xx,y+.66,zz,.16,.10,d/n+.08,c,True)
        elif kind=="pavilion":
            box(x,0,z,w,.18,d,(110,117,115),True)
            for dx in (-.40,.40):
                for dz in (-.40,.40):
                    box(x+w*dx,.17,z+d*dz,.17,h*.71,.17,c)
            bx,bz=w*.64,d*.64
            roof=[(x-bx,h*.71,z-bz),(x+bx,h*.71,z-bz),(x+bx,h*.71,z+bz),(x-bx,h*.71,z+bz)]
            for j in range(4):
                a,b=roof[j],roof[(j+1)%4]; top=(x,h+.25,z)
                out.append(((a,b,top),mix(c,snow,.18+j*.08)))
                out.append(((a,b,((a[0]+b[0])*.5,h*.79,(a[2]+b[2])*.47+z*.06)),snow))
    return out

def clip(poly, near=.19):
    result=[]
    for a,b in zip(poly[-1:]+poly[:-1],poly):
        if (a[2]>=near)!=(b[2]>=near):
            q=(near-a[2])/(b[2]-a[2])
            result.append(tuple(a[i]+q*(b[i]-a[i]) for i in range(3)))
        if b[2]>=near: result.append(b)
    return result

def route(cam,u):
    k=u*(len(cam)-1); i=min(int(k),len(cam)-2); s=k-i
    # Catmull–Rom smooths transitions without stopping at waypoints.
    a=cam[max(0,i-1)]; b=cam[i]; c=cam[i+1]; d=cam[min(len(cam)-1,i+2)]
    return [0.5*((2*y)+(-x+z)*s+(2*x-5*y+4*z-w)*s*s+(-x+3*y-3*z+w)*s*s*s)
            for x,y,z,w in zip(a,b,c,d)]

def frames(scene, w,h,fps,seconds):
    geo=mesh(scene)
    f=w*1.03
    rand=random.Random(603)
    flakes=[(rand.uniform(-18,18),rand.uniform(0,11),rand.uniform(-7,35),rand.uniform(.35,1.22)) for _ in range(360)]
    for j in range(round(fps*seconds)):
        time=j/fps
        x,z,lx,lz=route(scene["camera"], j/max(1,round(fps*seconds)-1))
        yaw=math.atan2(lx-x,lz-z)+.005*math.sin(time*6.2)
        cy=1.65+.025*math.sin(time*math.tau*1.65)
        sy,sn=math.cos(yaw),math.sin(yaw)
        hz=h*.43+2*math.sin(time*4.0)
        img=Image.new("RGB",(w,h),(218,225,232)); paint=ImageDraw.Draw(img)
        for i in range(10):
            k=i/10
            paint.rectangle((0,round(k*hz),w,round((k+.1)*hz)),fill=mix((168,188,203),(234,238,240),k))
            paint.rectangle((0,round(hz+k*(h-hz)),w,round(hz+(k+.1)*(h-hz))),fill=mix((209,220,223),(178,193,196),k))
        def view(v):
            xx,yy,zz=v[0]-x,v[1]-cy,v[2]-z
            return (xx*sy-zz*sn,yy,xx*sn+zz*sy)
        def project(v):
            return (w*.5+f*v[0]/v[2],hz-f*v[1]/v[2])
        visible=[]
        for poly,c in geo:
            p=clip([view(v) for v in poly])
            if len(p)<3: continue
            z0=sum(v[2] for v in p)/len(p)
            q=[project(v) for v in p]
            if max(v[0] for v in q)<0 or min(v[0] for v in q)>w or max(v[1] for v in q)<0 or min(v[1] for v in q)>h: continue
            visible.append((z0,q,mix(c,(194,208,217),min(.70,max(0,(z0-8)/74)))))
        for _,p,c in sorted(visible,key=lambda v:v[0],reverse=True):
            paint.polygon(p,fill=c)
        for a,b,c,speed in flakes:
            p=view((a+time*.18,(b-time*speed)%11,c))
            if not .38<p[2]<18: continue
            q,r=project(p)
            if not 0<q<w or not 0<r<h: continue
            rad=max(.55,min(w*.01,w*.005/p[2]))
            bg=img.getpixel((int(q),int(r)))
            paint.ellipse((q-rad,r-rad,q+rad,r+rad*1.7),fill=mix(bg,(250,252,254),.44))
        label="AI SIMULATION"
        paint.rectangle((7,7,103,24), fill=(40,51,62))
        paint.text((11,9),label,fill=(247,250,252))
        yield img

def encode(scene, dest, seconds, fps, width, ffmpeg):
    enc=shutil.which(ffmpeg)
    if not enc: raise ValueError("FFmpeg not found. Install FFmpeg with libx264 or pass --ffmpeg.")
    dest=Path(dest)
    if dest.suffix.lower()!=".mp4": raise ValueError("Output must end in .mp4")
    dest.parent.mkdir(parents=True,exist_ok=True)
    height=width*16//9
    height+=height%2
    with tempfile.TemporaryDirectory(prefix="snowwalk-",dir=dest.parent) as td:
        temp=Path(td)/"new.mp4"
        p=subprocess.Popen([enc,"-hide_banner","-loglevel","error","-xerror","-y","-f","image2pipe",
            "-framerate",str(fps),"-c:v","mjpeg","-i","pipe:0","-an","-c:v","libx264","-preset","fast",
            "-crf","21","-vf","scale=in_range=full:out_range=limited:in_color_matrix=bt601:out_color_matrix=bt709",
            "-pix_fmt","yuv420p","-colorspace","bt709","-color_primaries","bt709","-color_trc","bt709","-movflags","+faststart",str(temp)],stdin=subprocess.PIPE)
        try:
            with p.stdin:
                for img in frames(scene,width,height,fps,seconds):
                    img.save(p.stdin,"JPEG",quality=91,subsampling=0)
        except BrokenPipeError:
            p.wait()
            raise ValueError("FFmpeg encoder stopped; check whether it includes libx264") from None
        finally:
            if p.poll() is None: p.wait()
        if p.returncode: raise ValueError("FFmpeg could not encode the MP4")
        subprocess.run([enc,"-hide_banner","-loglevel","error","-xerror","-c:v","h264","-i",str(temp),
                       "-map","0:v:0","-c:v","rawvideo","-f","null","-"],check=True)
        temp.replace(dest)
