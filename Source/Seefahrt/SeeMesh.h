#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#include <string>
#include <cstdio>

namespace see {
constexpr float pi=3.14159265f, tau=2*pi;
using Color=uint32_t;
struct V {
    float x=0,y=0,z=0;
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator*(float s)const{return {x*s,y*s,z*s};}
    float dot(V b)const{return x*b.x+y*b.y+z*b.z;}
    V cross(V b)const{return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
    float len()const{return sqrtf(dot(*this));}
    V unit()const{return *this*(1/std::max(.00001f,len()));}
};
constexpr V up{0,0,1};
inline V dir(float a){return {cosf(a),sinf(a),0};}
inline float clamp(float a,float lo,float hi){return std::max(lo,std::min(a,hi));}
inline float flat(V a,V b){return hypotf(a.x-b.x,a.y-b.y);}
inline V rgb(Color c){return V{float(c>>16&255),float(c>>8&255),float(c&255)}*(1/255.f);}
inline Color tint(Color c,float b){
    V q=rgb(c)*(255*b);
    return (int(clamp(q.x,0,255))<<16)|(int(clamp(q.y,0,255))<<8)|int(clamp(q.z,0,255));
}
struct Vertex {V p,c;};
struct Mesh {
    std::vector<Vertex> v;
    V origin{},f{1,0,0},r{0,1,0};
    void at(V p={},float angle=0){origin=p;f=dir(angle);r=up.cross(f);}
    V world(V a)const{return origin+f*a.x+r*a.y+up*a.z;}
    void face(V a,V b,V c,Color col,float light=0){
        a=world(a);b=world(b);c=world(c);
        V n=(b-a).cross(c-a).unit();
        if(!light)light=.75f+.12f*n.z+.32f*std::max(0.f,n.dot(V{-.52f,.38f,.76f}));
        V color=rgb(col)*light;
        v.push_back({a,color});v.push_back({b,color});v.push_back({c,color});
    }
    void quad(V a,V b,V c,V d,Color col,float l=0){
        face(a,b,c,col,l);face(a,c,d,col,l);
    }
    void box(V p,V size,Color col) {
        V h=size*.5f;
        V a=p-h,b=a+V{size.x,0,0},c=b+V{0,size.y,0},d=a+V{0,size.y,0},z=up*size.z;
        quad(a,b,b+z,a+z,col);quad(b,c,c+z,b+z,col);quad(c,d,d+z,c+z,col);
        quad(d,a,a+z,d+z,col);quad(a+z,b+z,c+z,d+z,col);quad(d,c,b,a,col);
    }
    void bed(float x,float y,float w,float h,float z,Color col){
        float a=x-w/2,b=x+w/2,c=y-h/2,d=y+h/2;
        quad({a,c,z},{b,c,z},{b,d,z},{a,d,z},col,1);
    }
    void tube(V a,V b,float rad,float end,Color col,int count=9){
        V ax=(b-a).unit(),u=ax.cross(fabsf(ax.z)>.91f?V{0,1,0}:up).unit(),w=ax.cross(u);
        V p=u;
        for(int i=1;i<=count;i++){
            float t=tau*i/count;
            V q=u*cosf(t)+w*sinf(t);
            face(a,a+q*rad,a+p*rad,col);
            face(a+p*rad,a+q*rad,b+p*end,col);
            if(end>0){face(b+p*end,a+q*rad,b+q*end,col);face(b,b+p*end,b+q*end,col);}
            p=q;
        }
    }
    void bar(V a,V b,float s,Color c,int count=6){tube(a,b,s,s,c,count);}
    void oval(V p,float x,float y,Color c,int count=16){
        for(int i=0;i<count;i++){
            auto edge=[&](int k){V d=dir(tau*k/count);return p+V{x*d.x,y*d.y,0};};
            face(p,edge(i),edge(i+1),c,1);
        }
    }
    void ring(V p,float x,float y,float s,Color c,int count=48,float start=0,float arc=tau){
        for(int i=0;i<count;i++){
            auto edge=[&](int k,float j){V d=dir(start+arc*k/count);return p+V{(x-j)*d.x,(y-j)*d.y,0};};
            quad(edge(i,0),edge(i+1,0),edge(i+1,s),edge(i,s),c,1);
        }
    }
    void crown(V p,V s,Color col,int seg=8) {
        auto point=[&](int i,int k){
            float a=(i+.38f*k)*tau/seg, h=pi*(k*.25f-.5f);
            return p+V{s.x*cosf(h)*cosf(a),s.y*cosf(h)*sinf(a),s.z*sinf(h)};
        };
        for(int k=0;k<4;k++)for(int i=0;i<seg;i++){
            Color c=tint(col,1-.08f*((k*7+i*3)%3));
            if(k>0)face(point(i,k),point(i+1,k),point(i,k+1),c);
            if(k<3)face(point(i,k+1),point(i+1,k),point(i+1,k+1),c);
        }
    }
};
constexpr Color white=0xfff5dc,stone=0xc6bda8,ink=0x203046,glass=0x21425a,wood=0xb77449,
    green=0x6ba151,gold=0xffbd38,sea=0x007a9d,red=0xe53e26,teal=0x27e5c4;
struct Block {V p;float x,y;
    bool hits(V q,float margin)const{return fabsf(q.x-p.x)<x+margin&&fabsf(q.y-p.y)<y+margin;}
};
struct World: Mesh {
    uint32_t seed=4852;
    float rnd(){seed=1664525u*seed+1013904223u;return (seed>>8)/16777216.f;}
    std::vector<Block> walls;
    void wall(float x,float y,float w,float h){walls.push_back({{x,y,0},w*.5f,h*.5f});}
    #include "SeeTrees.inl"
    void roof(float x,float y,float w,float h,float z,float rise,Color c){
        float a=x-w/2-.48f,b=x+w/2+.48f;
        for(float side:{-1.f,1.f}){
            float e=y+side*(h*.5f+.55f);
            V q{a,e,z},u{b,e,z},k{b,y,z+rise},j{a,y,z+rise};
            if(side<0)quad(q,u,k,j,c);else quad(u,q,j,k,c);
            box({x,e,z-.09f},{b-a,.16f,.24f},0x513b36);
            for(int i=1;i<rise*2;i++){
                float s=i/(rise*2);
                bar(q+(j-q)*s,u+(k-u)*s,.032f,tint(c,1.08f),4);
            }
        }
        bar({a,y,z+rise},{b,y,z+rise},.14f,c);
    }
    void house(float x,float y,float w,float h,int floors,Color c,Color tiles,bool castle=false){
        float level=castle?4.1f:3.1f,z=level*floors+.5f,rise=h*.47f;
        wall(x,y,w,h);
        box({x,y,z/2},{w,h,z},c);
        box({x,y,.39f},{w+.24f,h+.24f,.78f},stone);
        box({x,y,z-.19f},{w+.4f,h+.4f,.42f},white);
        bed(x+1.5f,y-1.6f,w+3.6f,h+3.8f,.067f,0x858670);
        for(int side=0;side<4;side++){
            float span=side%2?h:w;
            at({x,y,0},side*pi/2);
            float edge=-(side%2?w:h)/2;
            if(side%2) {
                face({-span/2,edge,z},{span/2,edge,z},{0,edge,z+rise},c);
                if(castle)for(int j=-1;j<2;j++)box({j*3.4f,edge-.09f,z+1.7f},{1.45f,.18f,1.8f},glass);
                if(castle)box({0,edge-.1f,z+4.4f},{1.35f,.2f,1.5f},glass);
            }
            int windows=castle?(side%2?3:5):std::max(2,int(span/3.5f));
            for(int i=0;i<windows;i++)for(int l=0;l<floors;l++){
                float a=span*((i+.5f)/windows-.5f),b=level*(l+.5f)+.38f;
                bool door=i==windows/2&&side==2&&l==0;
                float ww=castle?1.52f:1.27f,hh=castle?2.16f:1.5f;
                if(door){
                    box({a,edge-.16f,1.68f},{2.5f,.34f,3.36f},stone);
                    box({a,edge-.34f,1.47f},{1.87f,.11f,2.94f},0x664238);
                    box({a,edge-.43f,1.47f},{.08f,.1f,2.94f},gold);
                    for(int t=0;t<4;t++)box({a,edge-.55f-t*.37f,.33f-.08f*t},{3.6f,.46f,.65f-.16f*t},stone);
                    continue;
                }
                box({a,edge-.045f,b},{ww+.26f,.14f,hh+.3f},castle?0xb5b3a5:white);
                box({a,edge-.135f,b},{ww,.1f,hh},glass);
                box({a,edge-.21f,b},{.071f,.058f,hh},white);
                box({a,edge-.21f,b+.18f},{ww,.056f,.075f},white);
                if(castle){
                    box({a,edge-.2f,b-hh/2-.1f},{2.08f,.43f,.16f},stone);
                    for(float k:{-1.f,1.f}){
                        box({a+k*1.24f,edge-.12f,b},{.69f,.18f,hh+.09f},0x667871);
                        for(int t=-2;t<=2;t++)box({a+k*1.24f,edge-.225f,b+t*.33f},{.62f,.05f,.075f},0xa1ad95);
                    }
                }
            }
        }
        at();roof(x,y,w,h,z,rise,tiles);
        if(castle){
            box({x-6,y-2,z+rise-1},{1.2f,1.1f,4.1f},white);
            box({x-6,y-2,z+rise+1.12f},{1.45f,1.36f,.25f},0x6c4a43);
            for(float s:{-1.f,1.f})for(float k:{-1.f,1.f}){
                V p{x+6.6f*s,y+6.8f*k,z+2};
                box(p,{2.25f,1.45f,2.65f},white);
                box(p+V{0,k*.76f,.28f},{1.62f,.1f,1.55f},glass);
                box(p+up*1.35f,{2.62f,1.76f,.23f},tiles);
            }
        }
    }
    void school(float x,float y,float w,float h,int floors,Color c=0xe5ceaa){
        float z=3.6f*floors+.5f;
        wall(x,y,w,h);box({x,y,z/2},{w,h,z},c);
        bed(x+1,y-1.5f,w+3,h+4,.066f,0x858670);
        box({x,y,z},{w+.7f,h+.7f,.44f},0x484753);
        box({x,y,z+.25f},{w-.4f,h-.4f,.18f},0x8e8d8a);
        for(int s=0;s<4;s++){
            at({x,y,0},s*pi/2);float e=-(s%2?w:h)*.5f,a=s%2?h:w;
            for(int l=0;l<floors;l++){
                box({0,e-.06f,2.1f+l*3.6f},{a-2,.15f,2.13f},glass);
                box({0,e-.24f,3.27f+l*3.6f},{a-1,.64f,.16f},white);
                for(float i=1;i<a-1;i+=1.55f)box({i-a/2,e-.18f,2.1f+l*3.6f},{.078f,.16f,2.15f},0xa2adb2);
            }
            for(float i=.55f;i<a;i+=6.2f)box({i-a/2,e-.26f,z/2},{.64f,.65f,z},c);
            if(s==2){
                box({0,e-.42f,1.55f},{3.75f,.5f,3.1f},ink);
                box({0,e-1.15f,3.28f},{5.45f,2.8f,.28f},c);
            }
        }
        at();
    }
    void church(){
        V p{61,-91,0};wall(p.x,p.y,25,25);
        tube(p,p+up*10,14,14,0xe2c293,8);
        for(int i=0;i<8;i++){
            V a=dir(i*pi/4)*14,b=dir((i+1)*pi/4)*14;
            V A=p+a+up*11.4f,B=p+b+up*11.4f,M=p+(a+b)*.52f+up*9.85f;
            face(A,B,M,0x775548);face(M,B,p+up*15,0x537a74);face(A,M,p+up*15,0x739085);
            bar(p+a,A,.33f,0x664b38);bar(A,p+up*15,.12f,0x3c5453);
            bar(p+a*.98f,p+a*.98f+up*10,.62f,glass);
        }
        p={74,-113,0};wall(p.x,p.y,5,5);
        box(p+up*11,{5,5,22},0xeed4a7);
        box(p+up*20,{5.25f,5.25f,3.55f},ink);
        for(float i:{-2.4f,2.4f})for(float j:{-2.4f,2.4f})
            box(p+V{i,j,20},{.52f,.52f,4},white);
        tube(p+up*22,p+up*26,4.2f,0,0x637b72,4);
        bar(p+up*25,p+up*29,.1f,ink);bar(p+V{0,-1,28},p+V{0,1,28},.1f,ink);
        for(int i=0;i<4;i++){
            V n=dir(i*pi/2),q=p+n*2.55f+up*15;
            bar(q,q+n*.1f,1.58f,ink,20);bar(q+n*.11f,q+n*.18f,1.4f,white,20);
            q=q+n*.2f;bar(q,q+up*1.1f,.075f,ink);bar(q,q+up.cross(n)*.85f,.075f,ink);
        }
    }
    void pitch(){
        for(int i=0;i<5;i++){
            float r=16-i*.9f,z=.055f+i*.001f;
            Color col=i==0?0xc73127:white;
            for(int s:{-1,1}){
                if(!i)oval({-54.f+34*s,27,z},r,r,col,48);
                ring({-54.f+34*s,27,z},r,r,.095f,col,28,s==1?-pi/2:pi/2,pi);
                if(i)bed(-54,27+s*r,68,.095f,z,col);
            }
            if(!i)bed(-54,27,68,32,z,col);
        }
        bed(-54,27,68,24,.061f,green);
        for(int s:{-1,1})oval({-54.f+34*s,27,.061f},12,12,green,48);
        for(int i=0;i<10;i++)bed(-56.f+i*4,27,4,24,.062f,i%2?0x43932a:0x66af29);
        bed(-76,27,33,23,.064f,0xc5412a);
        for(int i:{-1,1}){
            bed(-76+i*15,27,.11f,20,.065f,white);bed(-76,27+i*10,30,.11f,.065f,white);
            ring({-76.f+i*15,27,.065f},5,5,.11f,white,18,i<0?-pi/2:pi/2,pi);
        }
        bed(-76,27,.1f,20,.066f,white);ring({-76,27,.066f},2,2,.1f,white);
        bed(-36,27,.12f,24,.066f,white);ring({-36,27,.066f},3,3,.12f,white);
        for(int x:{-56,-16}){
            for(float y:{24.f,30.f})bar({float(x),y,0},{float(x),y,2.4f},.07f,white);
            bar({float(x),24,2.4f},{float(x),30,2.4f},.07f,white);
        }
    }
    void road(float x,float y,float w,float h,bool stripe){
        bed(x,y,w+2.6f,h+2.6f,.027f,0xcac1ae);
        bed(x,y,w,h,.036f,0x636773);
        if(stripe)for(float t=4;t<std::max(w,h)-3;t+=8)
            bed(x+(w>h?t-w/2:0),y+(h>w?t-h/2:0),w>h?3:.13f,h>w?3:.13f,.043f,0xfaf1d6);
    }
    void pier(float x,float y,float length,float w){
        for(float i=0;i<length;i+=.51f)box({x,y+i,-.085f},{w,.496f,.27f},i==0?wood:tint(0xbe9163,.87f+.22f*rnd()));
        for(float i=0;i<length;i+=5)for(float s:{-1.f,1.f}){
            V a{x+s*(w/2-.14f),y+i,-1};
            bar(a,a+up*1.72f,.125f,0x634737);
            bar(a+up*1.69f,a+up*1.82f,.14f,white);
        }
    }
    #include "SeeCampus.inl"
    #include "SeeRooms.inl"
    void build(){
        v.reserve(3560000);bed(0,200,4400,4400,-.52f,sea);
        bed(0,-503,1150,1104,0,0x71ac42);
        bed(0,48,1140,3,.021f,0xdac99e);
        box({0,48.95f,-.5f},{1150,.36f,1.06f},stone);
        paths();pitch();court();bridge();schloss();
        house(62,-33,51,12,2,0xf2e5d0,0x684039);
        school(87,16.5f,17,9,2,0xf5ebd9);
        school(0,-25,20,28,3,brick);
        box({0,-24,11.38f},{14,8,.35f},0x9ca6a8);
        box({0,-24,11.61f},{12,6,.29f},glass);
        for(int i=-5;i<=5;i++)box({i*1.1f,-24,11.78f},{.08f,6,.076f},white);
        hall();school(-106,-8,29,18,2,0xad6b51);
        school(-33,-105,21,59,3);school(-36,-58,28,30,3);
        school(9,-128,29,18,2);school(61,-61,18,16,2);
        church();extras();details();
        for(float x=-178;x<176;x+=26){
            float y=-182+9*rnd();house(x,y,13+6*rnd(),11+4*rnd(),1+int(rnd()*2),rnd()>.5f?white:0xf1cfa1,rnd()>.5f?0xad422d:0x54505b);
            lane({x,y,0},{x,-164,0},2,0xbab5a8);
            for(float k:{-1.f,1.f})box({x+k*6,-166,.58f},{8.5f,.8f,1.18f},0x498036);
            tree(x+11,-180,8,false);
        }
        for(float x:{-153.f,139.f})for(float y=-135;y<35;y+=25){
            house(x,y,13+6*rnd(),11+6*rnd(),1+int(rnd()*2),0xe9d5b9,rnd()>.5f?0xbd5942:0x5d5661);
            lane({x,y,0},{x<0?-128.f:108.f,y,0},2.1f,0xbab5a8);
            for(float k:{-1.f,1.f})box({x<0?-139.f:122.f,y+k*6,.62f},{1,8.5f,1.22f},0x41733b);
            tree(x-11,y,10,false);
        }
        uint32_t previous=seed;shore();seed=previous;
        for(int i=0;i<480;i++)rnd();
        for(int i=0;i<170;i++){
            float x=-340+rnd()*680,y=-219-rnd()*120;
            crown({x,y,4.2f},{9+12*rnd(),12+10*rnd(),6+13*rnd()},i%2?0x427b3b:0x5d9632,7);
        }
        for(int i=0;i<135;i++){
            float x=(i%2?-1:1)*(176+rnd()*72),y=44-273*rnd();
            crown({x,y,4.2f},{7+9*rnd(),7+8*rnd(),8+8*rnd()},i%2?0x599248:0x679734,7);
        }
        for(int i=0;i<42;i++)tree(-124+6*i,-150+rnd()*2,7+7*rnd());
        for(float x=-119;x<-5;x+=8)if(fabsf(x+83)>4)tree(x,47.1f,9+7*rnd());
        for(int i=0;i<17;i++){
            tree(-108+rnd()*39,-138+89*rnd(),8+9*rnd());
            tree(98,-144+7*i,8+5*rnd());
        }
        for(float x:{-13.f,26.f,45.f,77.f})for(float y:{-48.f,-70.f,-108.f})tree(x,y,9+4*rnd());
        for(float x:{12.f,28.f,49.f,74.f,98.f,117.f})tree(x,41,10+rnd()*6);
        for(float x:{39.f,54.f,74.f,77.f})tree(x,20,8+5*rnd());
        tree(-19,-8,13);tree(-77,-8,16);tree(-84,-4,9);
        tree(8,-100,13);tree(-8,-98,11);tree(22,-106,10);tree(33,-22,13);
        tree(31,-35,10);tree(89,-3,14);tree(39,-38,11);tree(-12,-34,12);
        for(float x:{-17.f,14.f,27.f,50.f,64.f}){
            float y=x<30? -39:22;
            box({x,y,.25f},{3.6f,1.05f,.52f},stone);
            for(int j=0;j<20;j++){
                V a{x-1.6f+.17f*j,y+.5f*rnd(),.64f};
                crown(a,{.36f,.42f,.34f},0x397040,5);
                crown(a+up*.29f,{.15f,.14f,.155f},j%3?0xf73046:gold,5);
            }
        }
        box({87,21.5f,1.67f},{8,.33f,3.35f},ink);
        box({87,21.72f,1.37f},{2.82f,.19f,2.77f},glass);
        box({87,22,3.47f},{8.9f,2,.19f},ink);
        for(float x=-112;x<100;x+=16){
            for(float y:{-14.4f,-153.f,29.3f}){
                if((y>0&&(x<10||x==48))||(y==-14.4f&&x> -79&&x<91))continue;
                V q{x,y,0};bar(q,q+up*4.4f,.085f,ink);bar(q+up*4.4f,q+up*4.9f,.19f,white);
                box(q+up*4.94f,{.6f,.6f,.11f},ink);
            }
        }
        for(float x:{8.f,23.f,42.f,57.f,70.f,96.f}){
            for(float i:{-1.f,1.f}){
                bar({x+i,44.22f,0},{x+i,44.13f,.54f},.049f,ink);
                bar({x+i,43.76f,0},{x+i,43.54f,1.14f},.047f,ink);
                bar({x+i,43.68f,.485f},{x+i,44.3f,.485f},.046f,ink);
            }
            for(int j=0;j<6;j++){
                box({x,43.74f+j*.106f,.547f},{2.73f,.091f,.059f},tint(wood,1-.054f*(j%3)));
                if(j<4)box({x,43.68f-.023f*j,.724f+j*.113f},{2.73f,.052f,.094f},tint(wood,1-.054f*(j%3)));
            }
        }
        for(float x:{-83.f,81.f,104.f})pier(x,48.5f,27,3.8f);
        for(float x:{81.f,104.f})for(float y=56;y<75;y+=6){
            box({x+5,y,-.09f},{7,.86f,.29f},wood);
        }
        for(int i=0;i<6;i++){
            float y=58.6f+(i%3)*6,x=i<3?86.f:109.f;
            for(float side:{-1.f,1.f})for(int j=0;j<18;j++){
                auto point=[&](int k,float z){
                    float t=k/18.f;
                    return V{x-2.39f+t*4.86f,y+side*(1.f-t*t*t)*(.86f+.29f*z),z+t*t*t*.139f};
                };
                quad(point(j,-.57f),point(j+1,-.57f),point(j+1,.32f),point(j,.32f),white);
                quad(point(j,.32f),point(j+1,.32f),point(j+1,.459f),point(j,.459f),i%2?ink:0x488ba9);
                quad(point(j,.459f),point(j+1,.459f),{x-2.39f+(j+1)*.27f,y,.5f},{x-2.39f+j*.27f,y,.5f},white);
            }
            crown({x,y,.47f},{1.33f,.71f,.49f},white,16);
            for(float side:{-1.f,1.f})for(int k=-1;k<=1;k++)box({x+.47f*k,y+.59f*side,.69f},{.36f,.023f,.136f},glass);
            bar({x,y,.8f},{x,y,7.8f},.046f,white);
            bar({x,y,7.63f},{x+1.9f,y,.63f},.021f,ink);
        }
        for(int i=0;i<1850;i++){
            V p{-265+530*rnd(),50+240*rnd(),-.504f};
            bed(p.x,p.y,.35f+4*rnd(),.06f+.13f*rnd(),p.z,i%3?0x51afc1:0x92d6d5);
        }
        for(int i=0;i<1600;i++){
            float x=-120+215*rnd(),y=-145+157*rnd();
            if((x<-58&&y<-28)||(fabsf(x)<28&&y<-36&&y>-66&&fabsf(x+19)>5)){
                float h=.16f+.33f*rnd();
                face({x,y,0},{x+.12f,y,0},{x+.21f,y,h},i%7?0x6a9d48:0xffcf53);
            }
        }
        interiors();
    }
};
}
