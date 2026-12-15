Place room=Lunch;
float shot=-1,showTime=0;
bool basket=false;
V throwPoint;
float meter()const{return .5f+.5f*sinf(time*3.46f);}
bool greenZone()const{return fabsf(meter()-.5f)<.184f;}
const Cue& cue()const{return script[std::min(stage,total-1)];}
static float halfWidth(Place id){return id==Gym||id==Lunch||id==Premiere?8.5f:7.45f;}
static float halfLength(Place id){return id==Gym||id==Lunch||id==Premiere?14.4f:12.41f;}
V local()const{return hero-center(room);}
bool interiorFree(V p,float r)const{
    V d=p-center(room);
    if(fabsf(d.x)>halfLength(room)-r-.27f||fabsf(d.y)>halfWidth(room)-r-.37f)return false;
    for(auto& prop:map.props)if(prop.hits(p,r))return false;
    return true;
}
void arrive(Place where,V p,float facing){
    room=where;hero=center(where)+p+up*.09f;
    heading=cam=facing;pitch=where?.135f:.17f;
    orbit=velocity=walk=gait=0;mode=0;zoom=1;aerial=false;photo=0;
}
void enter(Place where){
    Place before=room;
    if(where==Yard){
        V out=doors[before];float facing=before==Lunch?pi:before==Gym?0:before==Castle?-pi*.5f:.48f;
        arrive(Yard,out,facing);
    }else if(where==Forum&&before==Studio)arrive(Forum,{9,0},pi);
    else arrive(where,{-halfLength(where)+3.36f,0},0);
}
V goal()const{
    if(stage>=total)return room?center(room)+V{-13,0,0}:doors[Premiere];
    if(room!=cue().room)return room?center(room)+V{1.48f-halfLength(room),0}:doors[cue().room];
    return center(room)+cue().local;
}
bool reach()const{
    if(mode||stage>=total)return false;
    V d=hero-goal();
    return fabsf(d.z)<1.52f&&flat(hero,goal())<(cue().action==Walk?.68f:1.55f);
}
void advance(){
    if(stage>=total)return;
    ++stage;notice=1.28f;++chime;
    if(stage==total){
        showTime=0;
        if(best<=0||clock<best)best=clock;
    }
}
bool interact(){
    if(outsideAction())return true;
    if(mode)return false;
    if(stage==total){
        if(room&&flat(hero,goal())<1.78f){enter(Yard);return true;}
        if(!room&&flat(hero,doors[Premiere])<1.84f){enter(Premiere);showTime=0;return true;}
        if(room&&flat(hero,center(room)+V{8,0})<1.8f)showTime=0;
        return room!=Yard;
    }
    if(!reach())return room!=Yard;
    auto& task=cue();
    if(task.action==Walk)return true;
    if(task.action==Door){enter(task.next);advance();return true;}
    if(task.action==Shoot){
        if(shot<0){shot=0;basket=greenZone();throwPoint=hero+up*1.86f;}
        return true;
    }
    if(task.action==Develop&&!greenZone()){notice=-.9f;return true;}
    advance();return true;
}
void plot(float dt){
    if(notice<0)notice=std::min(0.f,notice+dt*2);
    if(stage==total){showTime+=dt;return;}
    if(stage>0)clock+=dt;
    if(shot>=0){
        shot+=dt;
        if(shot>1.16f){
            shot=-1;
            if(basket)advance();else notice=-1.05f;
        }
    }
    if(stage<total&&cue().action==Walk&&reach())advance();
}
void indoorView(){
    aim=hero+up*1.31f;
    V back=dir(cam)*(-cosf(pitch))+up*sinf(pitch);
    float d=0;
    for(float t=.25f;t<4.96f*zoom;t+=.107f){
        V p=aim+back*t;
        V offset=p-center(room);
        if(fabsf(offset.x)>halfLength(room)-.39f||fabsf(offset.y)>halfWidth(room)-.49f||
           offset.z<.185f||offset.z>(room==Forum||room==Studio?3.62f:5.21f))break;
        if(room==Castle&&fabsf(offset.x)<.54f&&fabsf(offset.y)>1.65f)break;
        d=t;
    }
    eye=aim+back*std::max(d,.181f);
    if(d<1.13f){eye=hero+up*1.63f;aim=eye-back*3;}
    if(stage==total&&showTime<16.f){
        eye=center(room)+V{-8.6f+showTime*.648f,1.35f*sinf(.6f*showTime),3.12f+.63f*cosf(.85f*showTime)};
        aim=center(room)+V{11.88f,0,3.55f};
    }
}
void storyArt(){
    auto& m=actors;
    V base=center(room);
    if(room){
        if(!aerial&&(eye-hero-up*1.5f).len()>1.1f&&!(stage==total&&showTime<16))
            runner(hero,heading,walk,0xffa720);
        m.at(base);
        if(room==Gym&&stage<=5){
            V ball=stage==4?V{-4,0,.207f}:hero-base+V{.08f,.331f,1.231f+.063f*sinf(time*5)};
            if(shot>=0){
                float a=shot/.909f;
                V target{11.71f,basket?0.f:.982f,3.05f};
                ball=(throwPoint-base)*(1-a)+target*a+up*(6.78f*a*(1-a));
            }
            Bodywork b(m,eye);b.ball(ball,{.165f,.165f,.165f},0xf9802a,18,11);
            for(int j=0;j<3;j++)b.trim([&](float f){
                float a=f*tau+time*3;
                return ball+(dir(j*pi/3)*cosf(a)+up*sinf(a))*.163f;
            },19,.006f,0x522d17,4);
        }
        if(room==Studio)for(int j=0;j<3;j++)if(stage>12+j){
            m.ring({j==1?7.f:3.f,4.f*(j-1),.093f},.84f,.84f,.118f,teal);
        }
        if(room==Castle){
            // A brass projector and a slowly moving focus wheel.
            m.box({8.64f,1.866f,1.019f},{.71f,.49f,.376f},0x382819);
            m.bar({8.71f,1.83f,1.14f},{9.14f,1.83f,1.14f},.122f,gold,15);
            for(float q:{8.44f,8.85f}){
                m.bar({q,1.78f,1.421f},{q,1.91f,1.421f},.219f,0xb18a42,20);
                for(int i=0;i<5;i++){
                    float a=time+i*tau/5;
                    V h{q+.132f*cosf(a),1.767f,1.421f+.132f*sinf(a)};
                    m.bar(h,h+V{0,.019f,0},.046f,ink,8);
                }
            }
        }
        if(room==Premiere&&stage==total){
            float t=fmodf(showTime,16.f);
            m.box({12.017f,0,3.74f},{.029f,8.236f,4.794f},0x7ad2fe);
            m.box({11.986f,0,2.38f},{.036f,8.228f,1.962f},0x138ab1);
            m.bar({11.918f,2.68f,5.1f},{11.94f,2.68f,5.1f},.519f,gold,32);
            if(t<2.57f){
                // First clip: a ball passes through the basket on the screen.
                float u=t/2.57f;
                m.box({11.846f,2.38f,4.223f},{.04f,1.567f,1.446f},white);
                m.box({11.804f,2.f,3.876f},{.037f,1.36f,.134f},red);
                for(int j=0;j<8;j++){
                    V n{11.795f,1.416f+j*.166f,3.809f};
                    m.bar(n,n+V{0,(2-n.y)*.37f,-.647f},.018f,white);
                }
                V orb{11.694f,-3.68f+7.13f*u,2.007f+13.011f*u*(1-u)};
                m.bar(orb,orb+V{.021f,0,0},.374f,0xff7833,26);
                m.bar(orb-up*.369f,orb+up*.369f,.022f,ink);
            }else if(t<4.5f){
                Color paint[]={0x168ef2,gold,0x15bb84};
                for(int j=0;j<3;j++){
                    float a=clamp((t-2.57f-j*.43f)*2.12f,0,1);
                    m.box({11.81f,-2.32f+2.32f*j,3.737f},{.048f,a*1.767f,3.26f*a},paint[j]);
                }
            }else if((t>=7&&t<9)||(t>=11&&t<13)){
                bool race=t>=11;
                float u=(t-(race?11.f:7.f))*.5f;
                float y=-3.48f+6.97f*u;
                m.box({11.871f,0,2.184f},{.081f,8.118f,1.492f},race?0xc84532:0x487055);
                if(!race)for(int j=0;j<4;j++){
                    m.box({11.782f,j*1.773f-2.67f,2.599f},{.023f,1.49f,.286f},j%2?gold:white);
                }
                V hip{11.69f,y,3.3f+(race?.071f:.57f)*fabsf(sinf(4*pi*u))};
                m.bar(hip,hip+up*.817f,.187f,gold,10);
                m.bar(hip+up*1.166f,hip+up*1.166f+V{.023f,0,0},.252f,ink,18);
                for(float s:{-1.f,1.f}){
                    float shift=s*.45f*sinf(u*7*pi);
                    m.bar(hip,hip+V{0,shift,-.857f},.093f,ink,9);
                    V hand=hip+V{0,-shift,.232f};
                    m.bar(hip+up*.755f,hand,.081f,0xfab32a,8);
                    if(race&&s>0)m.bar(hand,hand+V{0,.137f,.516f},.047f,white);
                }
            }else if(t>=9&&t<11){
                float shift=.694f*sinf((t-9)*2);
                for(int j=-2;j<3;j++){
                    float y=shift+j*1.445f;
                    V q{11.74f,y,3.691f};
                    m.box(q,{.046f,1.239f,1.58f},white);
                    m.face(q+V{-.06f,-.79f,.779f},q+V{-.06f,.79f,.779f},q+V{-.06f,0,1.553f},red,1);
                    for(float k:{-1.f,1.f})m.box(q+V{-.049f,k*.271f,.023f},{.02f,.293f,.74f},glass);
                }
            }else{
                float reveal=clamp((t-4.5f)*1.41f,0,1);
                if(reveal>0){
                    float baseZ=2.92f+reveal*.95f;
                    m.box({11.891f,-1.357f,baseZ},{.047f,2.76f,1.92f*reveal},white);
                    m.face({11.834f,-3.04f,baseZ+.96f*reveal},{11.834f,.293f,baseZ+.96f*reveal},{11.834f,-1.39f,baseZ+2.06f*reveal},0xc23c23,1);
                    for(int j=0;j<4;j++)for(int k=0;k<2;k++)
                        m.box({11.796f,-2.36f+j*.679f,baseZ+(-.43f+k*.721f)*reveal},{.033f,.288f,.51f*reveal},glass);
                }
                float y=3.28f-fmodf((t-4.5f)*2.142f,6.52f);
                V q{11.709f,y,2.242f+.079f*sinf(t*3)};
                m.face(q+V{0,-.669f,0},q+V{0,.471f,-.322f},q+V{0,.669f,0},0xffbd38,1);
                m.face(q,q+V{0,.451f,.111f},q+up*.931f,white,1);
                m.face(q-up*.012f,q+V{0,-.516f,.046f},q+up*.914f,0xff6753,1);
            }
            for(int i=0;i<13;i++){
                float a=t*1.46f+i*.91f;
                Color light[]={0x54f1ed,0xff65a3,0xffdd59,0x587aff};
                m.oval({10.66f+.48f*cosf(a),5.31f*sinf(a),.844f+i*.003f},.55f,1.046f,light[i%4]);
                m.bar({10.51f,(i-6)*1.21f,5.94f},{10.51f,(i-6)*1.21f,6.027f},.127f,light[i%4]);
            }
            for(int i=0;i<236;i++){
                float u=i*12.23f;
                V f{7.86f+2.55f*sinf(u*1.31f+t*.47f),7*sinf(u*1.721f+t*.11f),6.28f-fmodf(i*1.486f+t*(.74f+(i%7)*.14f),6.16f)};
                V a=dir(u+t*4)*.053f,b=up*(.081f*sinf(u+t*2));
                m.quad(f-a,f+a,f+a+b,f-a+b,i%3==0?gold:i%3==1?teal:0xf65874,1.19f);
            }
        }
    }
    if(!aerial&&!opening()&&!tower&&(stage<total||showTime>=16)&&shot<0){
        V q=goal();m.at(q);
        Color c=reach()?teal:gold;
        m.ring({0,0,.089f},.917f,.917f,.084f,c);
        m.ring({0,0,.09f},.72f,.72f,.034f,c);
        float h=(room?2.45f:2.88f)+.117f*sinf(time*3.4f);
        m.tube(up*(h+.391f),up*h,.284f,0,c,6);
        m.tube(up*(h+.391f),up*(h+.499f),.284f,0,white,6);
    }
    m.at();
}
