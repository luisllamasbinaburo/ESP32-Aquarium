// SPDX-License-Identifier: Apache-2.0
#include "Scene.h"
namespace world {
static_assert(config::FishCount>=1 && config::FishCount<=16,"Choose 1 to 16 fish");
bool Scene::begin(int w,int h) {
    if(!init(w,h)) return false;
    ms_=carry_=eaten_=batch_=0; night_=false;
    for(auto& p:food_) p.live=false;
    for(int i=0;i<config::FishCount;i++)
        fish_[i]={float(26+i*59%190),float(21+i*37%78),float(i%2?-21:19),0};
    draw();
    return true;
}
void Scene::feed() {
    int i=0;
    for(auto& p:food_) {
        if(!p.live) p={float(38+(i*47+batch_*31)%163),float(-i%6*3),true};
        ++i;
    }
    batch_=(batch_+1)%163;
}
void Scene::step() {
    ms_=(ms_+20)%120000;
    float t=.001f*ms_;
    int n=0;
    for(auto& p:food_) {
        if(p.live) {
            p.y+=.36f;
            p.x+=.06f*sinf(n+t*3);
            if(p.y>119) p.live=false;
        }
        ++n;
    }
    for(int i=0;i<config::FishCount;i++) {
        Fish& f=fish_[i];
        float vx=(f.vx>=0?1:-1)*(17+i%4*4),vy=10*sinf(t*1.6f+i)+(61-f.y)*.32f;
        float best=120*120;
        for(auto& p:food_) if(p.live && p.y>5) {
            float x=p.x-f.x,y=p.y-f.y,d=x*x+y*y;
            if(d<70) { p.live=false; ++eaten_; continue; }
            if(d<best) {
                best=d;
                float k=55/sqrtf(d);
                vx=x*k; vy=y*k;
            }
        }
        // Separate neighbours gently while they chase the same pellet.
        for(auto& other:fish_) {
            float x=f.x-other.x,y=f.y-other.y,d=x*x+3*y*y;
            if(d<480 && d>0) { vx+=x*.6f; vy+=y*1.8f; }
        }
        f.vx+=(vx-f.vx)*.11f; f.vy+=(vy-f.vy)*.10f;
        f.x+=f.vx*.02f; f.y=bound(f.y+f.vy*.02f,10,109);
        if(f.x<17) { f.x=17; f.vx=21; }
        if(f.x>222) { f.x=222; f.vx=-21; }
    }
}
void Scene::update(uint32_t dt) {
    carry_+=dt>1000?1000:dt;
    while(carry_>=20) { carry_-=20; step(); }
    draw();
}
void Scene::plant(int x,int y,int h,int id) {
    for(int k=0;k<5;k++) {
        int length=h*(6+int(hash(id*10+k)%5))/10;
        for(int j=0;j<length;j++) {
            float u=float(j)/length;
            int a=x+int((k-2)*7*u+6*u*sinf(6*u+id+k+ms_*.0016f));
            int r=int(2.6f*sinf(3.14f*u));
            Color leaf=night_?rgb(5,55+int(50*u),80):rgb(13+28*k,91+int(95*u),85+12*k);
            box(a-r,y-j,r*2+1,1,leaf);
            dot(a-r,y-j,mix(leaf,rgb(176,255,162),68));
        }
    }
}
void Scene::fish(int id) {
    Fish f=fish_[id];
    int x=int(f.x),y=int(f.y),s=f.vx>=0?1:-1;
    int w=7+id%4,h=4+id%3,tail=w+4+int(2*sinf(ms_*.014f+id));
    const Color colors[]={rgb(255,123,24),rgb(255,220,35),rgb(35,145,250),rgb(252,81,119)};
    Color body=colors[id%4],ink=rgb(15,26,60),fin=mix(body,ink,65);
    if(id%4==2) fin=colors[1];
    if(night_) body=mix(body,ink,70);
    for(int j=-h;j<=h;j++)
        line(x-s*(w-2),y,x-s*tail,y+j,fin);
    for(int j=0;j<5;j++) line(x-s*5,y-h+2,x+s*(3-j),y-h-j/2,fin);
    for(int j=-h;j<=h;j++) {
        int r=int(w*sqrtf(1-float(j*j)/(h*h))+.5f);
        for(int i=-r;i<=r;i++) {
            Color c=mix(body,j>0?ink:Color(65535),abs(j)*85/h);
            int band=i+j/3;
            if(id%4==0 && (abs(band-3)<=2 || abs(band+4)<=1))
                c=abs(band-3)==2?ink:Color(65535);
            if(id%4==1 && (band==-3 || band==0 || band==3)) c=rgb(218,117,10);
            if(id%4==2 && (j==-2 || (i<0 && j<1 && j>-3))) c=ink;
            dot(x+s*i,y+j,c);
        }
    }
    line(x,y+1,x-4*s,y+3,fin);
    oval(x+s*(w-3),y-1,2,2,65535);
    oval(x+s*(w-3),y-1,1,1,ink);
    dot(x+s*(w-3),y-2,65535);
}
void Scene::draw() {
    float t=ms_*.001f;
    Color top=night_?rgb(15,34,81):rgb(23,174,205);
    Color bottom=night_?rgb(1,7,26):rgb(4,38,86);
    for(int y=0;y<H;y++) {
        Color c=mix(top,bottom,y*2);
        box(0,y,W,1,c);
        for(int i=0;i<5;i++) {
            int x=i*58-y/3+int(9*sinf(t+i));
            box(x,y,15+i,1,mix(c,65535,(135-y)/6));
            box(x+21,y,4,1,mix(c,65535,(135-y)/10));
        }
    }
    for(int x=0;x<W;x++) {
        int y=int(117+3*sinf(x*.053f));
        line(x,4+int(2*sinf(x*.13f+t*3)),x,5+int(2*sinf(x*.13f+t*3)),mix(top,65535,88));
        box(x,y,1,H-y,night_?rgb(36,38,70):rgb(222,177,102));
        dot(x,y,night_?rgb(78,70,95):rgb(255,231,173));
    }
    for(int i=0;i<230;i++) dot(hash(i)%W,121+hash(i+7)%14,mix(bottom,65535,night_?45:130));
    for(int i=0;i<7;i++) plant((i*73+10)%W,120,23+int(hash(i+5)%50),i);
    for(int i=0;i<14;i++) {
        int x=hash(80+i)%W;
        oval(x,121,5+i%7,3+i%6,rgb(46,57,79));
        oval(x-2,119,4+i%6,2+i%4,rgb(85,106,129));
    }
    for(int i=0;i<25;i++) {
        int y=116-int((ms_/32+hash(i)%117)%116);
        int x=(i%2?34:195)+int(6*sinf(t*2+i+y*.05f))+i%7;
        int r=1+i%3;
        Color c=night_?rgb(74,131,176):rgb(146,232,248);
        dot(x-r,y,c); dot(x+r,y,c); dot(x,y-r,65535); dot(x,y+r,c);
        if(r>1) {
            for(int j=1;j<r;j++) {
                int dx=int(sqrtf(float(r*r-j*j))+.2f);
                dot(x-dx,y-j,c); dot(x+dx,y-j,c);
                dot(x-dx,y+j,c); dot(x+dx,y+j,c);
            }
            dot(x-1,y-r+1,65535);
        }
    }
    for(auto& p:food_) if(p.live) box(int(p.x),int(p.y),2,2,rgb(255,182,65));
    for(int i=0;i<config::FishCount;i++) fish(i);
    plant(11,134,54,9); plant(226,134,64,11);
}
}
