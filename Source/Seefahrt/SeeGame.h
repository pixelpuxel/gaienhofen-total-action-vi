#pragma once
#include "SeeMissions.h"
namespace see {
struct Keys {
    bool intro=false,help=false,plan=false,photo=false,mapView=false,w=false,s=false,a=false,d=false,shift=false,space=false,use=false,reset=false,view=false,restart=false;
    float look=0,tilt=0;
};
struct Vehicle {V p;float yaw=0,speed=0;};
struct Scene : Seepost {
    World map;
    Mesh actors;
    V hero,eye,aim;
    Vehicle car,boat;
    float heading=0,cam=0,pitch=.29f,velocity=0,walk=0,time=0,clock=0,best=0,notice=0,zoom=1,steer=0,orbit=0;
    bool aerial=false;float airYaw=0,airScale=1;int photo=0;
    int mode=0,stage=0,stamps=0,chime=0;
    float introTime=6;
    bool briefing=false;
    void startIntro(){introTime=0;briefing=false;aerial=false;camera();}
    bool opening()const{return introTime<5.8f;}
    static constexpr V coins[]={{61,13,5.4f},{-75,27,0},{61,-72,0},{0,-46,0},{-83,72,0},{-104,-37,0},{22,-6,5.4f},{-9,-120,0}};
    void init(){map.build();actors.v.reserve(65000);reset();}
    void reset(){
        introTime=6;briefing=false;aerial=false;photo=0;stage=0;clock=0;notice=0;mode=0;velocity=0;heading=cam=0.f;pitch=.009f;orbit=0;
        hero={9,-6,5.49f};car={{47,30,.09f},.082f,0};boat={{77,66,-.42f},pi*.58f,0};camera();
    }
    V pos()const{return mode==1?car.p:(mode==2?boat.p:hero);}
    bool onPier(V p,float r=0)const{
        for(float x:{81.f,104.f,-83.f})if(fabsf(p.x-x)<1.9f+r&&p.y<75.3f+r&&p.y>48-r)return true;
        return false;
    }
    bool clear(V p,int kind)const{
        if(kind==2){
            if(p.y<51||p.y>223||fabsf(p.x)>204||onPier(p,1.3f))return false;
            for(float x:{81.f,104.f})if(p.x>x&&p.x<x+10&&p.y<75&&p.y>54)return false;
            return true;
        }
        float r=kind?1.52f:.39f;
        if(fabsf(p.x)>162||p.y< -197||(p.y>48.6f-r&&(kind||!onPier(p,-.12f))))return false;
        for(auto& b:map.walls)if(b.hits(p,r))return false;
        float previous=kind?car.p.z:hero.z;
        float g=World::levelAt(p,previous);
        if(kind&&g>.15f)return false;
        if(!kind&&g>previous+.38f)return false;
        if(!kind&&hero.z>World::deck-.15f&&World::levelAt(hero,hero.z)>=World::deck-.18f&&g<World::deck-.5f)return false;
        if(!kind&&flat(p,car.p)<1.13f)return false;
        return true;
    }
    V goal()const{
        if(stage>=total)return {};
        if(stage==boardCar||(stage>boardCar&&stage<boardBoat&&mode!=1))return car.p;
        if(stage==boardBoat||(stage>boardBoat&&mode!=2))return boat.p;
        if(stage==0&&mode!=0)return route[0];
        return route[stage];
    }
    int near()const{
        if(mode)return mode;
        if(flat(hero,car.p)<4.4f)return 1;
        if(flat(hero,boat.p)<6.2f)return 2;
        return 0;
    }
    void use(){
        int k=near();
        if(!mode&&k){mode=k;cam=heading=k==1?car.yaw:boat.yaw;pitch=.28f;orbit=0;chime++;}
        else if(mode){
            if(mode==2){
                for(float x:{81.f,104.f,-83.f})if(fabsf(boat.p.x-x)<6&&boat.p.y<=78){
                    hero={x,clamp(boat.p.y,49,74),.09f};boat.speed=0;mode=0;break;
                }
            }else{
                for(int j=0;j<12;j++){
                    V p=car.p+dir(car.yaw+pi/2+j*pi/6)*2.65f;
                    if(clear(p,0)){hero=p;mode=0;car.speed=0;break;}
                }
            }
            velocity=0;
        }
    }
    void camera(){
        if(opening()){
            float t=introTime;
            aim={35,-7,4.5f};
            eye=aim+dir(2.04f+.069f*t)*(132-7*t)+up*(57-4.75f*t);
            return;
        }
        if(aerial){
            static constexpr V targets[]={{-8,-22,0},{32,-4,7.7f},{22,-7,2.67f},{5,10,7},{63,8,14},{-5,-43,0},{52,-102,8},{-44,-7,3.7f}};
            static constexpr V viewpoints[]={{0,0,0},{-9,15,7.6f},{17,4.6f,1.94f},{-52,28,2.3f},{65,40,13.4f},{-5,-42.98f,310},{4,-79,6},{-44,32,9}};
            aim=targets[photo];
            V offset=photo?viewpoints[photo]-aim:V{211,0,155};
            eye=aim+(dir(airYaw)*offset.x+up.cross(dir(airYaw))*offset.y+up*offset.z)*airScale;
            return;
        }
        V p=pos();aim=p+up*(mode==0?1.43f:1.55f);
        float dist=(mode==0?6.7f:mode==1?8.7f:10.4f)*zoom;
        V back=dir(cam)*(-cosf(pitch))+up*sinf(pitch);
        for(float d=.6f;d<dist;d+=.22f){
            V t=aim+back*d;
            bool hit=false;
            for(auto& b:map.walls)if(b.x>1&&b.hits(t,.28f)){hit=true;break;}
            if(t.z<World::levelAt(t,t.z)+.17f)hit=true;
            if(World::span(t)&&t.z>4.7f&&t.z<5.4f&&p.z<4)hit=true;
            if(hit){dist=std::max(.55f,d-.25f);break;}
        }
        eye=aim+back*dist;
        eye.z=std::max(.48f,eye.z);
    }
    void tick(float dt,Keys k){
        dt=clamp(dt,.00001f,.066f);
        time+=dt;notice-=dt;orbit-=dt;
        if(k.restart){reset();return;}
        if(k.intro){startIntro();return;}
        if(opening()){
            if(k.space||k.w||k.s||k.a||k.d||k.use||k.help)introTime=6;
            else introTime+=dt;
            camera();if(k.help)briefing=true;return;
        }
        if(k.help)briefing=!briefing;
        if(k.plan||k.photo||k.mapView)briefing=false;
        if(briefing)return;
        if(k.mapView){aerial=!aerial;photo=0;airYaw=2.39f;airScale=1;}
        if(k.plan){aerial=!(aerial&&photo==5);photo=5;airYaw=0;airScale=1;}
        if(k.photo){photo=aerial?(photo+1)%8:1;aerial=true;airYaw=photo?0:2.39f;airScale=1;}
        if(aerial){airScale=clamp(airScale+(float(k.s)-float(k.w))*dt*.5f+k.tilt,.42f,1.52f);airYaw+=k.look+(float(k.d)-float(k.a))*dt*.62f;camera();return;}
        if(k.view)zoom=zoom<1.1f?1.55f:1;
        if(k.use)use();
        if(k.reset){
            if(mode==1){car={{47,30,.09f},.082f,0};cam=car.yaw;}
            else if(mode==2){boat={{77,66,-.42f},pi*.58f,0};cam=boat.yaw;}
            else {hero={9,-6,5.49f};velocity=0;cam=0.f;}
        }
        if(k.look!=0||k.tilt!=0)orbit=1.6f;
        cam+=k.look;pitch=clamp(pitch+k.tilt,-.08f,1.18f);
        float forward=float(k.w)-float(k.s),side=float(k.d)-float(k.a);
        if(!mode){
            V move=dir(cam)*forward+up.cross(dir(cam))*side;
            float speed=k.shift?8.8f:4.65f;
            if(move.len()>.01f){
                heading=atan2f(move.y,move.x);walk+=dt*speed*2.35f;
                V q=move.unit()*(speed*dt);
                if(clear(hero+V{q.x,0,0},0))hero.x+=q.x;
                if(clear(hero+V{0,q.y,0},0))hero.y+=q.y;
            }else walk=0;
            float ground=World::levelAt(hero,hero.z)+.09f;
            if(k.space&&hero.z<=ground+.005f)velocity=5.1f;
            velocity-=dt*12.7f;hero.z=std::max(ground,hero.z+velocity*dt);
            if(hero.z<=ground+.001f)velocity=0;
        }else{
            Vehicle& v=mode==1?car:boat;
            bool land=mode==1;
            float accel=forward*v.speed<0?22.f:(land?13.f:8.f);
            v.speed+=forward*dt*accel;
            v.speed*=expf(-dt*(k.space?5.6f:!forward?.93f:land?.31f:.34f));
            v.speed=clamp(v.speed,-9,land?33:22);
            steer+=(side-steer)*(1-expf(-dt*11));
            v.yaw+=steer*dt*(land?2.12f:1.8f)*clamp(v.speed/4,-1,1)*(1-.012f*fabsf(v.speed));
            heading=v.yaw;
            if(orbit<=0)cam+=atan2f(sinf(heading-cam),cosf(heading-cam))*(1-expf(-dt*5.2f));
            V step=dir(v.yaw)*(dt*v.speed/4);
            for(int j=0;j<4;j++){
                if(clear(v.p+step,mode))v.p=v.p+step;
                else {v.speed*=-.17f;break;}
            }
        }
        if(stage>0&&stage<total)clock+=dt;
        if(stage<total){
            int required=stage==0?0:stage<boardBoat?1:2;
            if(mode==required&&(stage!=0||hero.z>5)&&(stage==boardCar||stage==boardBoat||flat(pos(),route[stage])<(mode==0?2.6f:mode==1?7.f:9.f))){
                stage++;chime++;notice=1.4f;
                if(stage==total&&(best<=0||clock<best))best=clock;
            }
        }
        for(int i=0;i<8;i++)if(!(stamps&(1<<i))&&fabsf(pos().z-World::levelAt(coins[i],6))<2.5f&&flat(pos(),coins[i])<2.1f){stamps|=1<<i;chime++;notice=1.4f;}
        camera();
    }
    void human(V p,float yaw,float phase,Color shirt){
        Mesh& m=actors;m.at(p,yaw);
        float stride=sinf(phase)*.31f,bob=fabsf(sinf(phase))*.048f;
        V h{0,0,.91f+bob};
        m.oval({0,0,.006f},.38f,.31f,0x44483d);
        m.tube(h,h+up*.64f,.19f,.269f,shirt,8);
        m.bar(h+up*.58f,h+up*.74f,.098f,0xb77355);
        m.crown(h+up*.87f,{.156f,.149f,.205f},0xe7a37a,8);
        m.crown(h+V{-.04f,0,.98f},{.177f,.164f,.142f},ink);
        m.box(h+V{.134f,0,.994f},{.2f,.34f,.038f},ink);
        m.box(h+V{-.232f,0,.32f},{.18f,.39f,.48f},ink);
        m.box(h+V{-.327f,0,.31f},{.03f,.32f,.11f},gold);
        for(float side:{-1.f,1.f}){
            V a=h+V{0,.114f*side,0},b=a+V{stride*.62f*side+.09f,0,-.415f},c{side*stride,.13f*side,.125f+std::max(0.f,-side*cosf(phase)*fabsf(stride))};
            m.bar(a,b,.116f,ink);m.bar(b,c,.09f,0x314460);
            m.box(c+V{.056f,0,-.047f},{.32f,.18f,.145f},white);
            a=h+V{0,.24f*side,.53f};b=a+V{-.07f-stride*.56f*side,.077f*side,-.281f};c=b+V{.143f-stride*.46f*side,0,-.242f};
            m.bar(a,b,.096f,shirt);m.bar(b,c,.078f,shirt);m.crown(c,{.074f,.07f,.09f},0xd8946e,5);
        }
    }
    void motor(V p,float yaw,Color c,bool driver){
        Mesh& m=actors;m.at(p,yaw);
        m.oval({0,0,.011f},2.52f,1.19f,0x3c4041);
        m.box({0,0,.54f},{4.24f,1.94f,.57f},c);
        m.box({0,0,.32f},{4.36f,1.95f,.175f},ink);
        m.box({-.22f,0,.84f},{3.59f,1.91f,.23f},c);
        m.box({-.42f,0,1.15f},{1.78f,1.68f,.5f},glass);
        m.box({-.42f,0,1.455f},{1.95f,1.78f,.15f},0xffebce);
        for(float s:{-1.f,1.f}){
            m.quad({.46f,-.84f*s,1.4f},{1.15f,-.84f*s,.93f},{.46f,-.84f*s,.93f},{.46f,-.84f*s,1.4f},glass);
            m.bar({.49f,s*.85f,1.4f},{1.19f,s*.86f,.91f},.046f,c);
            for(float x:{-1.28f,-.56f,.48f})m.box({x,s*.851f,1.18f},{.078f,.043f,.5f},ink);
            m.box({.6f,s*1.04f,1.08f},{.26f,.23f,.16f},ink);
            m.box({-2.147f,s*.643f,.69f},{.092f,.55f,.207f},0xff3020);
            m.box({2.137f,s*.645f,.7f},{.084f,.55f,.18f},0xffedb5);
            m.box({.045f,s*.979f,.488f},{2.36f,.044f,.09f},white);
            for(float x:{-1.39f,1.39f}){
                V a{x,s*.84f,.392f},b=a+V{0,s*.23f,0};
                m.bar(a,b,.396f,0x171b26,16);
                m.bar(b,b+V{0,.02f*s,0},.236f,0x96a6a8,12);
                m.bar(b+V{0,.021f*s,0},b+V{0,.052f*s,0},.147f,ink,8);
            }
        }
        m.quad({.47f,-.84f,1.4f},{1.18f,-.84f,.93f},{1.18f,.84f,.93f},{.47f,.84f,1.4f},0x62899a);
        m.box({-2.155f,0,.557f},{.08f,.52f,.154f},white);
        m.box({-2.202f,0,.569f},{.02f,.359f,.078f},ink);
        if(driver)m.box({-2.13f,0,.817f},{.12f,1.72f,.06f},gold);
    }
    void vessel(V p,float a,bool sail,Color c){
        Mesh& m=actors;m.at(p,a);
        for(float s:{-1.f,1.f}){
            m.quad({-2,-s*.87f,0},{1.42f,-s*.87f,0},{1.5f,-s*1.06f,.69f},{-2,-s*1.06f,.69f},white);
            m.quad({1.42f,-s*.87f,0},{2.72f,0,.27f},{2.92f,0,.82f},{1.5f,-s*1.06f,.69f},white);
            m.face({1.5f,-s*1.06f,.69f},{2.92f,0,.82f},{1.5f,0,.69f},c);
            m.bar({-2,s*1.04f,.64f},{1.5f,s*1.04f,.64f},.075f,c);
        }
        m.box({-.25f,0,.37f},{3.51f,1.94f,.64f},c);
        if(sail){
            m.bar({0,0,.69f},{0,0,7},.045f,white);
            m.face({0,0,7},{0,0,1.4f},{-2.3f,0,1.4f},white,1);
            m.face({.2f,0,6.3f},{2.46f,0,1.14f},{.2f,0,1.14f},c,1);
        }else{
            m.box({.58f,0,1.02f},{.45f,1.68f,.74f},glass);m.box({-.89f,0,.89f},{.62f,1.51f,.46f},white);
            m.box({-2.14f,0,.56f},{.51f,.54f,.92f},ink);
            if(mode==2){m.bar({-.48f,0,1},{-.45f,0,1.51f},.24f,gold);m.crown({-.46f,0,1.68f},{.165f,.16f,.19f},ink);}
            if(mode==2&&fabsf(boat.speed)>2)for(float s:{-1.f,1.f})
                m.face({-1,s*.84f,0},{-5,s*2,.01f},{-2-fabsf(boat.speed)*.5f,s*3.1f,.01f},0xd1ffff,1);
        }
    }
    void draw(){
        Mesh& m=actors;m.v.clear();
        motor(car.p,car.yaw,0xf54222,mode==1);
        vessel(boat.p+up*(.036f*sinf(time*3)),boat.yaw,false,gold);
        if(!mode)human(hero,heading,walk,0xffa720);
        for(int i=0;i<9;i++){
            float a=i*5+time*.033f;
            vessel({-152+36.f*i,153+32*sinf(a),-.4f+cosf(a*62)*.07f},a,true,i%2?0xf9bc50:0x42c8bb);
        }
        for(int i=0;i<6;i++){
            float a=time*.18f+i*1.57f;
            human({-9+10*cosf(a),-53+13*sinf(a),.09f},a+pi*.5f,time*5+i,i%2?red:teal);
        }
        for(int i=0;i<4;i++){
            float a=time*.12f+i*1.63f;
            human({19+4*cosf(a),-25+5*sinf(a),.105f},a+pi*.5f,time*3+i,i%2?0xffbe24:0x097ab2);
        }
        for(int i=0;i<4;i++)motor({-93.f+13*i,-29,.08f},pi*.5f,i%2?0x4f8286:0xf6ce64,false);
        for(int i=0;i<8;i++)if(!(stamps&(1<<i))){
            m.at(coins[i]+up*(1.38f+.19f*sinf(time*3+i)),time*1.8f+i);
            m.bar({-.062f,0,0},{.062f,0,0},.46f,gold,12);
            for(float s:{-1.f,1.f})m.box({s*.075f,0,0},{.03f,.21f,.54f},white);
        }
        if(stage<total){
            V q=goal();m.at(q);
            if(stage>boardCar&&stage<boardBoat&&mode==1){
                V along=q-route[stage-1];
                V side=up.cross(along.unit());
                for(float s:{-1.f,1.f}){
                    V post=side*(s*5.1f);
                    m.bar(post,post+up*4.85f,.125f,teal);
                    for(int i=0;i<5;i++)m.bar(post+up*(.7f*i),post+up*(.7f*i+.28f),.14f,ink);
                    m.face(post+up*4.85f,post+up*3.4f,post+up*4.8f-side*(s*1.65f),gold,1);
                }
            }
            if(stage>boardBoat&&mode==2){
                for(float s:{-1.f,1.f}){
                    V p=up.cross((q-route[stage-1]).unit())*(s*6.8f)-up*.47f;
                    m.tube(p,p+up*1.66f,.84f,.27f,0xff6532,12);
                    m.bar(p+up*.76f,p+up*1.05f,.64f,white,12);
                }
            }
            float radius=stage>boardBoat?7:stage>boardCar&&stage<boardBoat&&mode==1?5:1.95f;
            Color c=stage==0||stage==boardCar||stage==boardBoat?gold:teal;
            m.ring({0,0,.127f},radius,radius,.21f,c);
            m.ring({0,0,.128f},radius-.34f,radius-.34f,.064f,c);
            float z=(stage==0?4.6f:3.45f)+.24f*sinf(time*3);
            m.tube(up*(z+1.32f),up*z,.81f,0,c,4);
            m.tube(up*(z+1.32f),up*(z+1.82f),.81f,0,white,4);
        }
        for(int i=0;i<12;i++){
            float a=time*.18f+i*3.79f;
            m.at({33+38*cosf(a),71+28*sinf(a),11+float(i%5)+2*sinf(a*2)},a+pi*.5f);
            for(float s:{-1.f,1.f}){
                float wing=.23f*sinf(time*4+i);
                m.face({.3f,0,0},{-.2f,0,0},{.05f,.92f*s,wing},white,1);
            }
        }
        m.at();
    }
};
}
