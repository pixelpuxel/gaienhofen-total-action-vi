Vehicle dinghy{{-78.4f,66,-.42f},1.11f,0};
bool tower=false;
float ascent=0,pan=0,flash=0,lap=0,fastest=0;
bool sailing()const{return mode==3;}
bool atSlip()const{return flat(dinghy.p,{-78,66})<4.2f;}
void board(){
    mode=3;cam=heading=dinghy.yaw;pitch=.241f;orbit=0;steer=0;
}
void tieUp(){
    dinghy={{-78.4f,66,-.42f},1.11f,0};
    arrive(Yard,{-83,66},-pi*.5f);
}
void stepAshore(){
    tower=false;ascent=pan=0;arrive(Yard,{74,-106.5f},pi);
}
bool outsideAction(){
    if(room)return false;
    if(tower){
        if(ascent>=.999f&&stage<total&&cue().action==Photograph){
            flash=.58f;advance();
        }else if(ascent>=.999f||stage==total){
            stepAshore();
            if(stage<total&&cue().action==Downstairs)advance();
        }
        return true;
    }
    if(sailing()){
        if(atSlip()&&(stage==total||cue().action==Moor)){
            tieUp();if(stage<total)advance();
        }
        return true;
    }
    if(mode)return false;
    if(stage==total&&flat(hero,{-83,66})<2.32f){board();return true;}
    if((stage==total||cue().action==Climb)&&flat(hero,{74,-107})<1.78f){
        tower=true;ascent=pan=0;hero=World::spiral(0)+up*.09f;heading=cam=pi;pitch=.107f;
        if(stage<total)advance();
        return true;
    }
    if(stage<total&&reach()){
        if(cue().action==SailStart){board();advance();return true;}
        if(cue().action==Hop||cue().action==Sprint||cue().action==Buoy)return true;
    }
    return false;
}
void stairStep(float dt,const Keys& k){
    float input=float(k.w)-float(k.s);
    if(k.reset)input=0;
    ascent=clamp(ascent+input*dt*(k.shift?.152f:.095f),0,1);
    if(ascent>=.999f&&input>=0)ascent=1;
    hero=World::spiral(ascent)+up*.09f;
    heading=pi+tau*2.99f*ascent;
    if(input<0)heading+=pi;
    if(input!=0&&ascent>0&&ascent<1){
        walk+=dt*(k.shift?13.f:9.f);gait=1;
    }else gait=0;
    pan+=k.look+dt*1.72f*(float(k.d)-float(k.a));
    pitch=clamp(pitch+k.tilt,-.52f,.93f);
    cam=heading+pan;
    if(ascent==0&&input<0&&stage==total)stepAshore();
}
void towerView(){
    if(ascent<.999f){
        V d=dir(cam);
        aim=hero+up*1.28f;
        eye=aim-d*2.87f+up*.541f;
    }else{
        float a=pi*.64f+pan;
        cam=a;
        eye=World::lookout+dir(a)*5.13f+up*23.69f;
        aim=eye+dir(a)*cosf(pitch)-up*sinf(pitch);
    }
}
float wind()const{return 2.64f+.31f*sinf(time*.144f);}
void sail(float dt,const Keys& k){
    float thrust=float(k.w)-float(k.s);
    steer+=((float(k.d)-float(k.a))-steer)*(1-expf(-dt*5.87f));
    dinghy.yaw+=steer*dt*(1.17f-.023f*fabsf(dinghy.speed));
    float pressure=.62f+.38f*cosf(wind()-dinghy.yaw);
    float knots=thrust>0?3.62f+5.88f*pressure:thrust<0?-2.34f:0;
    dinghy.speed+=(knots-dinghy.speed)*(1-expf(-dt*(k.space?7.4f:thrust==0?1.37f:1.04f)));
    if(k.space)dinghy.speed*=expf(-dt*12.41f);
    heading=dinghy.yaw;
    if(orbit<=0)cam+=atan2f(sinf(heading-cam),cosf(heading-cam))*(1-expf(-dt*4.48f));
    V next=dinghy.p+dir(heading)*(dt*dinghy.speed);
    if(next.y>=55&&next.y<=101&&next.x>=-80.1f&&next.x<=-8)dinghy.p=next;
    else dinghy.speed*=.46f;
}
void outdoorProgress(float dt,const Keys& k){
    flash=std::max(0.f,flash-dt);
    if(stage>=total||room)return;
    auto task=cue().action;
    if(task==Sprint){
        lap+=dt;
        if(!mode&&flat(hero,goal())<2.31f&&(k.shift||lap>32)){
            advance();
            if(cue().action!=Sprint&&(fastest<=0||lap<fastest))fastest=lap;
        }
    }else if(task==Hop&&!mode&&flat(hero,goal())<1.59f&&hero.z>.58f)advance();
    else if(task==Buoy&&sailing()&&flat(dinghy.p,goal())<4.25f)advance();
}
void outdoorArt(){
    if(room&&!aerial&&!opening())return;
    Mesh& m=actors;
    V pos0=dinghy.p+up*(.061f*sinf(time*2.9f));
    float yaw=dinghy.yaw;
    m.at(pos0,yaw);
    Bodywork b(m,eye);
    b.ball({-.16f,0,.205f},{2.244f,.914f,.514f},0xe7eeed,26,10,.48f,.73f);
    b.ball({-.18f,0,.409f},{2.214f,.94f,.266f},0x155695,24,7,.53f,.68f);
    b.ball({-.18f,0,.57f},{2.136f,.881f,.155f},0xefe9d2,24,6,.47f,.64f);
    b.ball({-.36f,0,.669f},{1.337f,.644f,.069f},0x24465f,20,5);
    for(float a:{-.94f,.31f})m.box({a,0,.733f},{.401f,1.52f,.089f},wood);
    V mast{.47f,0,.63f};
    m.bar(mast,mast+up*6.084f,.041f,white,10);
    for(float s:{-1.f,1.f})m.bar(mast+up*5.79f,{-.51f,s*.819f,.63f},.011f,0xbbd8e6);
    float boom=sailing()?.57f*sinf(wind()-yaw):.37f;
    V drift=dir(pi+boom);
    m.bar(mast+up*.98f,mast+up*.98f+drift*2.45f,.037f,ink);
    for(float s:{-1.f,1.f})for(int i=0;i<15;i++)for(int j=0;j<9;j++){
        auto fabric=[&](int row,int column){
            float v=row/15.f,h=column/9.f;
            V start=s<0?mast+up*(1.03f+4.94f*v):mast+V{.11f,0,.36f+4.9f*v};
            V along=s<0?drift:dir(-.18f*boom);
            float billow=.19f+.033f*sinf(time*3+v*5);
            return start+(along*(h*(s<0?2.36f:1.487f))+up.cross(along)*(billow*sinf(h*pi)))*(1-v);
        };
        Color col=(i==3||i==4)?0x19bbbc:(i==10||i==11)?0xff7341:0xfff8e7;
        m.quad(fabric(i,j),fabric(i+1,j),fabric(i+1,j+1),fabric(i,j+1),col,.867f+.17f*cosf((j-4)*.43f));
    }
    if(sailing()){
        V body{-.89f,.53f,.98f};
        b.ball(body,{.209f,.221f,.329f},0xff8824);
        for(float z:{-.126f,.13f})b.ball(body+up*z,{.212f,.229f,.033f},ink);
        b.ball(body+up*.453f,{.127f,.123f,.172f},0xc58059);
        b.ball(body+up*.562f,{.158f,.143f,.136f},ink);
        for(float s:{-1.f,1.f}){
            m.bar(body+V{0,s*.188f,.14f},body+V{.298f,s*.236f,.039f},.079f,gold,9);
            for(int j=0;j<56;j++){
                float u=fmodf(.194f*j+time*1.073f,1.f);
                V a{-1.06f-u*fabsf(dinghy.speed)*.641f,s*(.725f+.994f*u+.147f*sinf(j*44.75f)),.03f};
                if(fabsf(dinghy.speed)>1)m.face(a,a+V{-.611f,.04f,0},a+V{.057f,.112f,.146f*(1-u)},white,1);
            }
        }
    }
    if(stage>=total||room)return;
    if(cue().action==Sprint){
        for(int i=stage;i<total&&script[i].action==Sprint;i++){
            V q=script[i].local,axis=q-script[i-1].local;
            m.at(q,atan2f(axis.y,axis.x));
            for(float s:{-1.f,1.f}){
                V foot{0,s*2.03f,.084f};
                m.tube(foot,foot+up*.64f,.254f,.041f,0xff6821,12);
                m.bar(foot+up*.322f,foot+up*.42f,.15f,white,12);
                m.bar(foot,foot+up*3.47f,.045f,ink);
                m.face(foot+up*3.45f,foot+up*2.44f,foot+V{.4f,-s*1.08f,3.21f},i==stage?teal:gold,1);
            }
        }
    }
    if(cue().action==Buoy||cue().action==SailStart){
        for(int i=indexOf(Buoy);i<indexOf(Moor);i++){
            V posB=script[i].local+up*(-.485f+.071f*cosf(time*2+i));
            m.at(posB);
            m.tube({},up*1.14f,.593f,.371f,i<stage?teal:0xf75b28,16);
            m.bar(up*.688f,up*.86f,.47f,white,14);
            m.bar(up,up*2.166f,.034f,ink);
            m.face(up*2.16f,up*1.6f,{.94f,.26f,2.079f},i==stage?gold:white,1);
        }
    }
    if(cue().action==Sprint&&!mode){
        m.at(hero,heading);
        m.bar({.096f,.303f,.671f},{.312f,.303f,1.087f},.032f,gold,10);
    }
    m.at();
}
