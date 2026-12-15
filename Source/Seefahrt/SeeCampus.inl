// Campus heights are shared by the rendered geometry and the movement solver.
static constexpr float deck=5.4f, bridgeY=-6.f;
static bool span(V p){return p.x>10&&p.x<42&&fabsf(p.y-bridgeY)<1.65f;}
static float levelAt(V p,float previous){
    if(span(p)&&previous>3.1f)return deck;
    if(p.y>9&&p.y<11.4f&&p.x>=61&&p.x<=68.6f)return deck+1.6f*clamp((68.6f-p.x)/3.6f,0,1);
    if(p.x>=42&&p.x<=80&&p.y>=-16&&p.y<=16)return deck;
    if(p.x>=44.4f&&p.x<=49.6f&&p.y>16&&p.y<26)return deck*(26-p.y)*.1f;
    if(p.x>=-10&&p.x<=10&&p.y>=-11&&p.y<=-3)return deck;
    if(p.x>=-8&&p.x<=-3&&p.y> -3&&p.y<7)return deck*(7-p.y)*.1f;
    if(p.x>=42&&p.x<=80&&p.y< -16&&p.y> -25)return deck*(25+p.y)/9;
    if(p.x>80&&p.x<92&&p.y> -14&&p.y< -10)return deck*(92-p.x)/12;

    return 0;
}
static constexpr Color bone=0xf5ebd0,iron=0x455b67,aluminium=0x99a9b5,brick=0xdcc08c;
void rail(V a,V b,float height=1.12f,float gap=.16f,Color col=iron){
    V t=b-a;
    int count=std::max(1,int(t.len()/gap));
    for(int i=0;i<=count;i++){
        V q=a+t*(float(i)/count);float width=i%9?.026f:.058f;
        box(q+up*(height*.49f),{width,width,height},col);
    }
    bar(a+up*.095f,b+up*.095f,.028f,col,4);
    bar(a+up*height,b+up*height,.049f,col,6);
}
void stairs(V top,float yaw,float w,float len){
    at(top,yaw);
    for(int i=0;i<30;i++){
        float d=len/30,z=deck*(30-i)/30;
        box({(i+.5f)*d,0,z*.5f},{d+.01f,w,z},0xd6c6ab);
        box({(i+1)*d,0,z-.032f},{.064f,w,.064f},0xf7eed4);
    }
    for(float side:{-w*.5f,w*.5f}){
        rail({0,side,deck},{len,side,.13f},1,.32f);
        quad({0,side,0},{len,side,0},{len,side,.3f},{0,side,deck+.18f},brick);
    }
    at();
}
void bridge(){
    // West terrace and castle courtyard retaining walls
    box({0,-7,deck/2},{20,8,deck},brick);
    box({61,0,deck/2},{38,32,deck},0xc9ae87);
    for(float x:{0.f,61.f}){
        float w=x?38:20,h=x?32:8,y=x?0:-7;
        box({x,y,deck-.11f},{w+.18f,h+.18f,.22f},0xe7d9bb);
        bed(x,y,w-.32f,h-.32f,deck+.013f,0xc9b592);
    }
    for(int i=0;i<16;i++){
        float y=-14.8f+1.92f*i;
        box({41.94f,y,deck-.25f},{.24f,1.9f,.24f},bone);
    }
    stairs({47,16,0},pi/2,5.2f,10);
    stairs({-5.5f,-3,0},pi/2,5,10);
    stairs({80,-12,0},0,4,12);
    quad({42,-25,.06f},{80,-25,.06f},{80,-16,deck+.013f},{42,-16,deck+.013f},0xc8b691);
    for(float x:{42.f,80.f})face({x,-25,.05f},{x,-16,.05f},{x,-16,deck},0xbba27f);
    rail({42,16,deck},{42,-4.32f,deck},.89f,.21f);
    rail({42,-7.68f,deck},{42,-16,deck},.89f,.21f);
    rail({42,16,deck},{44.4f,16,deck});rail({49.6f,16,deck},{80,16,deck});
    rail({80,16,deck},{80,-10,deck});
    rail({-3,-3,deck},{10,-3,deck});rail({-10,-3,deck},{-8,-3,deck});
    rail({10,-3,deck},{10,-4.32f,deck});rail({10,-7.68f,deck},{10,-11,deck});
    rail({-10,-11,deck},{-10,-3,deck});
    box({26,bridgeY,deck-.18f},{32,3.32f,.36f},0xb8c4cc);
    bed(26,bridgeY,32,3.14f,deck+.01f,0xc0c9d0);
    for(int i=0;i<=16;i++){
        box({10.f+i*2,bridgeY,deck-.44f},{.13f,3.45f,.34f},iron);
        bed(10.f+i*2,bridgeY,.025f,3.13f,deck+.018f,0x829398);
    }
    for(float y:{bridgeY-1.6f,bridgeY+1.6f}){
        box({26,y,deck-.32f},{32,.16f,.72f},0x788b9a);
        box({26,y,deck-.65f},{32,.29f,.08f},iron);
        rail({10,y,deck},{42,y,deck},1.26f,.125f,0x506775);
        for(float x=10;x<42;x+=2)box({x,y,deck-.29f},{.085f,.26f,.69f},iron);
    }
    for(float x:{15.f,35.6f}){
        for(float y:{bridgeY-1.18f,bridgeY+1.18f}){
            box({x,y,2.4f},{.24f,.27f,4.8f},iron);
            box({x,y,.18f},{.68f,.65f,.36f},stone);
            box({x,y,4.64f},{.49f,.52f,.13f},aluminium);
            wall(x,y,.23f,.25f);
        }
        box({x,bridgeY,4.64f},{.36f,3.12f,.29f},iron);
        bar({x,-7.2f,1.4f},{x,-4.8f,3.82f},.047f,iron);
        bar({x,-4.8f,1.4f},{x,-7.2f,3.82f},.047f,iron);
    }
    // Faceted climbing panels with irregular holds below the north rail.
    Color holds[]={0xf53824,0xf5b806,0xeaeef7,0x35cc9b,0x2744d4,0xe565b5};
    for(int j=0;j<5;j++){
        float a=16+3*j,b=a+3,t=j%2?-.46f:.48f;
        V A{a,-8.6f,0},B{b,-8.6f,0},C{b,-8.1f+t,4.33f},D{a,-8.1f-t,4.33f};
        face(A,B,C,j%2?0x405976:0x85909b);face(A,C,D,j%2?0x596c86:0x9ea9b7);
        for(int i=0;i<29;i++){
            float u=.04f+.92f*rnd(),v=.04f+.9f*rnd();
            V pt=u>v?A+(B-A)*(u-v)+(C-A)*v:A+(D-A)*(v-u)+(C-A)*u;
            crown(pt+V{0,.064f,0},{.07f+.12f*rnd(),.146f,.06f+.09f*rnd()},holds[int(6*rnd())],5);
        }
    }
    wall(23.5f,-8.51f,15,.9f);
    bed(23,-7.6f,19,6,.053f,0xa69587);
    bed(23,6,17,10,.065f,0xf7d08b);
    for(float x:{15.f,31.f})bar({x,6,.03f},{x,6,2.63f},.067f,gold);
    for(float z:{1.43f,2.48f})box({23,6,z},{16,.073f,.093f},gold);
    for(float x=15;x<=31;x+=.19f)box({x,6,1.96f},{.016f,.016f,1.03f},ink);
    for(float z=1.6f;z<2.48f;z+=.18f)box({23,6,z},{16,.018f,.018f},ink);
    crown({17,7,.29f},{.23f,.23f,.23f},gold);
}
void castleWindow(float x,float y,float z,float w,float h,bool arch=false){
    float r=w/2;
    if(arch){
        box({x,y-.08f,z-r/2},{w,.18f,h-r},0x35526b);
        for(int j=0;j<12;j++){
            float a=pi*j/12,b=pi*(j+1)/12;
            V o{x,y-.175f,z+h/2-r},l{cosf(a),0,sinf(a)},k{cosf(b),0,sinf(b)};
            face(o,o+l*r,o+k*r,glass,1);
            quad(o+l*r,o+l*(r+.18f),o+k*(r+.18f),o+k*r,0xdacdb5,1);
        }
        for(float k:{-1.f,1.f})box({x+k*(r+.09f),y-.125f,z-r/2},{.18f,.22f,h-r},0xdacdb5);
    }else{
        box({x,y-.064f,z},{w+.25f,.19f,h+.27f},0xb0a79a);
        box({x,y-.168f,z},{w,.079f,h},glass);
        for(float k:{-1.f,1.f}){
            float a=x+k*(r+.55f);
            box({a,y-.12f,z},{.79f,.19f,h+.15f},0x526555);
            for(int j=0;j<12;j++)box({a,y-.23f,z-h*.44f+j*h*.08f},{.68f,.052f,.05f},0x92a291);
        }
    }
    for(int j=-1;j<2;j++)box({x+j*w*.25f,y-.224f,z-.035f},{j?.03f:.094f,.055f,h-(arch?.42f:0)},white);
    for(int j=-1;j<2;j++)box({x,y-.229f,z+h*.23f*j},{w,.061f,j==1?.094f:.038f},white);
    box({x,y-.22f,z-h*.5f-.1f},{w+.42f,.49f,.15f},stone);
}
void schloss(){
    float x=63,y=0,z=deck+13.2f;
    wall(x,y,24,18);
    box({x,y,deck+6.6f},{24,18,13.2f},0xfffbef);
    for(int s=0;s<4;s++){
        at({x,y,deck},s*pi/2);
        float w=s%2?18:24,e=s%2?-12:-9;
        if(s%2){
            face({-9,e,13.2f},{9,e,13.2f},{0,e,22.2f},0xfffcf4);
            for(float q:{-4.1f,0.f,4.1f})castleWindow(q,e,14.06f,1.59f,1.48f);
            castleWindow(0,e,17.55f,1.54f,1.42f);
            bar({0,e,19.86f},{0,e-.15f,19.86f},.225f,0x7d695b,16);
            for(float k:{-1.f,1.f})bar({k*9,e-.126f,13.2f},{0,e-.126f,22.2f},.105f,0xba8d73);
        }
        for(int i=0;i<(s%2?3:5);i++){
            float a=(i-(s%2?1:2))*(s%2?5:4.71f);
            castleWindow(a,e,10.94f,1.94f,1.94f);castleWindow(a,e,6.99f,1.94f,2.05f);
            if(!(s==2&&i==2))castleWindow(a,e,2.72f,1.37f,2.43f,true);
        }
        for(int i=0;i<24;i++)for(float k:{-1.f,1.f})
            box({k*(w/2-.28f),e-.08f,.24f+.54f*i},{i%2?.91f:.63f,.19f,.51f},i%3?0xcbc5b5:0xb8b3a5);
        if(!(s%2)){
            box({0,e-.16f,13.1f},{w+.68f,.4f,.33f},bone);
            for(float k:{-1.f,1.f})bar({k*11.52f,e-.29f,.16f},{k*11.52f,e-.29f,13.22f},.09f,iron);
        }
    }
    at();roof(x,y,24,18,z,9,0xac4126);
    for(float s:{-1.f,1.f}){
        box({x,s*6.28f,z+3.26f},{6.64f,1.35f,1.78f},0xb9896c);
        box({x,s*6.28f,z+4.22f},{6.96f,1.97f,.22f},0x913820);
        for(int j=-1;j<=1;j++){
            box({x+2.04f*j,s*6.99f,z+3.3f},{1.78f,.15f,1.32f},white);
            box({x+2.04f*j,s*7.09f,z+3.3f},{1.51f,.11f,1.1f},glass);
            box({x+2.04f*j,s*7.17f,z+3.3f},{.078f,.09f,1.1f},white);
        }
    }
    box({56,-1,z+8.99f},{1.1f,1.35f,3.38f},white);
    box({56,-1,z+10.71f},{1.37f,1.62f,.23f},0x6a483d);
    at({63,9,deck});
    box({0,.15f,2.83f},{2.92f,.33f,3.77f},stone);
    box({0,.35f,3.02f},{2.2f,.17f,2.94f},0x935026);
    for(int i=-1;i<=1;i+=2)for(int j=0;j<3;j++){
        box({i*.55f,.462f,2.09f+j*.94f},{.93f,.1f,.79f},0x643a20);
        box({i*.55f,.527f,2.09f+j*.94f},{.8f,.08f,.67f},0x9c522a);
    }
    bar({0,.31f,5.42f},{0,.49f,5.42f},.63f,stone,24);
    bar({0,.5f,5.42f},{0,.54f,5.42f},.48f,0x786948,16);
    box({0,.6f,5.42f},{.45f,.1f,.085f},gold);box({0,.6f,5.42f},{.088f,.1f,.62f},gold);
    box({0,1.2f,.81f},{4,2.4f,1.62f},stone);rail({-2,2.4f,1.62f},{2,2.4f,1.62f},1,.18f,ink);
    for(int i=0;i<10;i++)box({2.18f+.36f*i,1.24f,.08f*(10-i)},{.36f,2.3f,.16f*(10-i)},bone);
    rail({2,2.4f,1.62f},{5.6f,2.4f,0},1,.18f,ink);at();
}
void lane(V a,V b,float w,Color c=0xd5c4a4){
    V t=up.cross((b-a).unit());
    for(int i=0;i<2;i++){
        V q=t*(w/2+(i?0:.21f)),h=up*(i?.042f:.032f);
        quad(a-q+h,b-q+h,b+q+h,a+q+h,i?c:0x9b947f,1);
    }
}
void paths(){
    // Through road on the landward edge. The school grounds use pedestrian paving.
    road(-10,-160,360,7.8f,true);
    lane({108,-162,0},{108,35,0},5.7f,0x93918a);
    lane({-128,-162,0},{-128,4,0},5.2f,0x99978c);
    lane({-128,8,0},{-10,8,0},3.18f);
    lane({-10,8,0},{4,8,0},3.18f);
    lane({4,8,0},{12,18,0},3.15f);
    lane({12,18,0},{36,35,0},3.15f);
    lane({34,35,0},{111,35,0},3.24f);
    lane({47,26,0},{47,35,0},3.6f);
    lane({81,34,0},{81,49,0},2.75f);
    lane({104,34,0},{104,49,0},2.65f);
    lane({-128,4,0},{-124,45,0},2.49f);
    lane({-124,45,0},{98,45,0},2.23f);
    lane({-83,45,0},{-83,49,0},2.66f);
    lane({-113,-32,0},{-116,-110,0},2);
    lane({-116,-110,0},{-128,-121,0},2);
    lane({-128,-28,0},{-32,-28,0},3.1f);
    lane({-32,-28,0},{-17,-42,0},3);
    lane({-17,-42,0},{-17,-91,0},3.2f);
    lane({-18,-43,0},{42,-43,0},2.54f);
    lane({-1,-43,0},{-1,-86,0},2.27f);
    lane({-1,-61,0},{30,-61,0},2.12f);
    lane({-17,-43,0},{-12,-12,0},2.7f);
    lane({25,-43,0},{26,-10,0},2.4f);
    lane({28,-43,0},{39,-25,0},2.4f);
    lane({35,-25,0},{106,-25,0},3.52f);
    lane({93,-25,0},{93,-8,0},2.5f);
    lane({-20,-76,0},{73,-76,0},3.6f);
    lane({30,-160,0},{35,-112,0},3);
    lane({35,-112,0},{35,-42,0},3);
    lane({35,-90,0},{52,-90,0},2.3f);
    lane({66,-90,0},{108,-90,0},2.2f);
    lane({-51,-160,0},{-54,-85,0},3);
    lane({-54,-85,0},{-61,-28,0},3);
    bed(3,-98,49,40,.023f,0xdac6a0);
    bed(-88,-28,40,9,.022f,0xb0a895);
    bed(47,30,8,7,.051f,0x9d9787);
    lane({-19,4,0},{-11,14,0},2.2f);
    lane({14,-15,0},{38,-15,0},2.3f);
    lane({35,-15,0},{35,20,0},2.5f);
    lane({35,20,0},{47,30,0},2.6f);
    for(float x:{-111.f,-84.f,-54.f,-16.f,34.f,69.f,108.f})
        for(int i=0;i<6;i++)bed(x,-162.6f+i*1.04f,2.4f,.43f,.049f,white);
}
void hall(){
    school(-46,-12,48,13,2,0xdfb774);
    box({-46,-5.1f,5.25f},{39,.8f,6.1f},0x392c28);
    wall(-46,-3,37,5);
    box({-46,-2.89f,1.66f},{37,5.8f,3.32f},white);
    for(int i=0;i<12;i++){
        float x=-63.f+3.09f*i;
        box({x,.035f,1.79f},{2.5f,.19f,2.35f},0x284152);
        box({x,.16f,1.79f},{.093f,.1f,2.38f},iron);
        box({x,-4.59f,5.71f},{.18f,.39f,5.05f},0x926a47);
        bar({x,-4.14f,6.86f},{x,.32f,5.91f},.074f,aluminium);
        bar({x,-4.14f,4.52f},{x,.32f,5.91f},.059f,iron);
        if(i%2==0){
            box({x,-2,4.08f},{2.8f,1,.12f},wood);
            for(float b:{-2.85f,-1.15f})box({x,b,3.8f},{2.8f,.3f,.11f},wood);
            for(float a:{-.8f,.8f})box({x+a,-2,3.69f},{.13f,.94f,.7f},ink);
        }
    }
    bar({-63,-4.14f,6.86f},{-29,-4.14f,6.86f},.069f,aluminium);
    bar({-63,.32f,5.91f},{-29,.32f,5.91f},.076f,iron);
    rail({-64.5f,.21f,3.32f},{-27.5f,.21f,3.32f},.96f,.25f);
    box({-46,-11.6f,8.35f},{49,14.2f,.37f},0x344656);
    for(int i=0;i<35;i++)box({-69.f+i*1.36f,-11.6f,8.57f},{.056f,14,.12f},iron);
}
void court(){
    for(float x:{-91.f,-61.f}){
        float s=x< -75?1:-1;
        V a{x-s*1.47f,27,.08f},b=a+up*2.88f;
        bar(a,b,.12f,iron);
        bar(b,b+V{s*1.5f,0,.68f},.124f,iron);
        box({x,27,3.55f},{.146f,2.18f,1.35f},white);
        box({x+.09f*s,27,3.55f},{.051f,1.83f,1.12f},ink);
        box({x+.121f*s,27,3.55f},{.044f,1.68f,.96f},white);
        V h{x+.43f*s,27,3.03f};ring(h,.337f,.337f,.055f,0xff5327,20);
        for(int j=0;j<12;j++)bar(h+dir(tau*j/12)*.314f,h+dir(tau*(j+1)/12)*.18f-up*.49f,.011f,white,4);
        for(int j=0;j<18;j++)ring({x,27,.075f},6.24f,6.24f,.089f,0xffc72e,4,pi*j/18-s*pi/2,.095f);
    }
    for(float x:{-56.f,-16.f}){
        float s=x<-40?-1:1;
        for(float y=24;y<=30;y+=.25f)bar({x,y,2.4f},{x+s*.91f,y,.1f},.012f,white,4);
        for(float z=.1f;z<2.4f;z+=.24f){
            float a=x+.91f*s*(1-z/2.4f);bar({a,24,z},{a,30,z},.011f,white,4);
        }
    }
    for(float x=-99;x< -57;x+=3.5f)bar({x,43.35f,0},{x,43.35f,4.9f},.057f,iron);
    for(float h=.14f;h<5;h+=.28f)bar({-99,43.35f,h},{-57,43.35f,h},.011f,iron,4);
    for(float x=-99;x< -57;x+=.29f)bar({x,43.35f,0},{x,43.35f,4.9f},.013f,iron,4);
    for(int i=0;i<4;i++)bed(-19,39.8f+i*.88f,.11f,.86f,.08f,white);
    for(int i=0;i<4;i++){
        float r=4.2f+.74f*i;
        for(int j=0;j<22;j++){
            float a=pi*.14f+.94f*j/21.f;
            at({-15+r*cosf(a),-87+r*sinf(a),0},a);
            box({0,0,.11f+.11f*i},{.79f,.43f,.22f+.22f*i},0xe4cba3);
        }
    }
    at();
}
void extras(){
    // Shaded study garden, covered passage and rooftop solar arrays.
    school(63,-128,12,23,1,0xcdb68b);
    box({-14,-127,3.72f},{17,7,5.4f},glass);
    box({-14,-127,6.52f},{17.3f,7.45f,.34f},ink);
    for(float x=-22;x< -5;x+=1.3f)box({x,-123.4f,3.72f},{.099f,.23f,5.5f},aluminium);
    wall(-14,-127,17,7);
    for(int j=0;j<5;j++)for(int i=0;i<9;i++){
        V a{53.8f+i*1.68f,-67.3f+j*2.65f,8.28f};
        V b=a+V{1.59f,0,0},h{0,2.08f,-.35f};
        quad(a,b,b+h,a+h,0x143457);
        for(int k=0;k<4;k++)bar(a+h*(k/4.f),b+h*(k/4.f),.018f,aluminium,4);
    }
    for(int i=0;i<6;i++){
        V q{12.f+(i%2)*7,-52.f-8*(i/2),0};
        box(q+up*.82f,{3.2f,1.3f,.14f},i%2?0x14798a:wood);
        for(float side:{-1.f,1.f}){
            box(q+V{0,side, .48f},{3.2f,.37f,.14f},wood);
            box(q+V{side,0,.39f},{.14f,2.04f,.78f},iron);
        }
    }
    for(int i=0;i<7;i++){
        V p{-83.f+i*1.4f,-35,.12f};
        for(float s:{-1.f,1.f}){
            for(int j=0;j<14;j++){
                float a=j*tau/14,b=(j+1)*tau/14;
                bar(p+V{0,s*.61f+.35f*cosf(a),.35f+.35f*sinf(a)},p+V{0,s*.61f+.35f*cosf(b),.35f+.35f*sinf(b)},.032f,ink,4);
            }
            V axle=p+V{0,s*.61f,.35f};bar(axle,p+V{0,s*.43f,.92f},.035f,red);
            bar(axle,p+up*.35f,.036f,red);bar(p+up*.35f,p+V{0,s*.43f,.92f},.031f,red);
        }
        bar(p+V{0,-.43f,.92f},p+V{0,.43f,.92f},.033f,red);
        box(p+V{0,-.43f,.98f},{.19f,.32f,.11f},ink);box(p+V{0,.43f,1.06f},{.51f,.11f,.06f},ink);
    }
    for(float x:{-18.f,40.f,92.f}){
        V a{x,41,0};
        bar(a,a+up*7,.054f,white);crown(a+up*7.1f,{.1f,.1f,.11f},gold);
        for(int i=0;i<10;i++){
            float t=i*.26f;V q=a+V{t,.21f*sinf(t*3),6.91f-t*.2f};
            V p=a+V{t+.26f,.21f*sinf((t+.26f)*3),6.86f-t*.2f};
            quad(q,p,p-up*1.42f,q-up*1.42f,0x075ea2,1);
            quad(q+V{0,.02f,-.8f},p+V{0,.02f,-.8f},p+V{0,.02f,-.99f},q+V{0,.02f,-.99f},white,1);
        }
    }
    for(float x:{-106.f,-43.f,-12.f,12.f,68.f,96.f}){
        V p{x,46.6f,0};
        box(p+up*1.22f,{.79f,.19f,2.51f},0x085289);
        for(int i=0;i<5;i++)box(p+V{0,.102f,2.14f-.113f*i},{i==0?.58f:.48f,.019f,.04f},white);
        box(p+V{0,.121f,.92f},{.56f,.039f,.49f},0x1fb2c9);
    }
}
void details(){
    // Small fenced court between the gym and the Marstall.
    bed(20,-25,14.4f,17.4f,.078f,0x538979);
    for(float side:{-1.f,1.f}){
        float x=20+side*7.2f,y=-25+side*8.7f;
        bed(20,y-side*.54f,13.6f,.086f,.083f,white);
        bed(x-side*.43f,-25,.089f,16.3f,.084f,white);
        for(float b=0;b<=14.4f;b+=2.4f)bar({12.8f+b,y,.1f},{12.8f+b,y,3.8f},.046f,iron);
        for(float h=.2f;h<3.8f;h+=.28f)bar({12.8f,y,h},{27.2f,y,h},.011f,iron,4);
        for(float b=0;b<14.4f;b+=.29f)bar({12.8f+b,y,.1f},{12.8f+b,y,3.72f},.011f,iron,4);
        for(float b:{18.5f,21.5f})bar({b,y-side*.58f,.1f},{b,y-side*.58f,2.1f},.064f,white);
        bar({18.5f,y-side*.58f,2.1f},{21.5f,y-side*.58f,2.1f},.064f,white);
        wall(20,y,14.4f,.11f);
        rail({x,-33.7f,0},{x,-26,0},1.26f,.26f);
        rail({x,-24,0},{x,-16.3f,0},1.26f,.26f);
        wall(x,-29.85f,.1f,7.7f);wall(x,-20.15f,.1f,7.7f);
    }
    ring({20,-25,.085f},2.4f,2.4f,.09f,white);bed(20,-25,13.6f,.088f,.086f,white);
    crown({17,-23,.36f},{.26f,.26f,.26f},white);
    // Glazed church entrance and the link to the music rooms.
    box({61,-73.8f,2.08f},{6.8f,9.8f,4.16f},glass);
    box({61,-73.8f,4.27f},{7.4f,10.4f,.3f},0x527876);
    for(float x:{57.47f,64.53f})for(float y=-78;y< -69;y+=1.36f)
        box({x,y,2.1f},{.156f,.18f,4.34f},brick);
    wall(61,-73.8f,6.8f,9.8f);
    at({61,-91,0},-pi*.37f);
    box({0,-13.1f,2.39f},{5.4f,1.02f,4.78f},0x3c302c);
    box({0,-13.68f,1.93f},{3.6f,.28f,3.86f},wood);
    box({0,-13.95f,4.23f},{6.6f,3.32f,.21f},0x4f706b);
    for(float j:{-1.f,1.f}){
        box({j*.16f,-13.93f,1.79f},{.059f,.14f,.78f},gold);
        box({j*2.39f,-14.99f,2.1f},{.21f,.22f,4.2f},0x61412c);
        box({j*4,-13.12f,4.43f},{.8f,.3f,6.7f},glass);
    }
    at();
    box({61,-91,15.1f},{.13f,.13f,2.75f},gold);
    box({61,-91,15.91f},{1.4f,.13f,.13f},gold);
    // Marstall dormer, gutters and white entrance canopies.
    box({62,-28.31f,8.52f},{46,2.68f,2.91f},0xf7f0dc);
    box({62,-28.31f,10.06f},{46.5f,2.97f,.21f},0x5c4239);
    for(int i=0;i<24;i++){
        float x=40.05f+i*1.91f;
        box({x,-26.91f,8.53f},{1.57f,.19f,1.75f},white);
        box({x,-26.77f,8.53f},{1.34f,.13f,1.52f},glass);
        box({x,-26.65f,8.56f},{.069f,.1f,1.5f},white);
    }
    for(float x:{42.f,54.f,70.f,82.f}){
        box({x,-26.56f,1.6f},{2.42f,1.16f,3.19f},white);
        box({x,-25.9f,1.46f},{1.54f,.18f,2.9f},0x405159);
        box({x,-26.4f,3.39f},{2.87f,1.9f,.24f},0x664a3e);
        box({x,-25.7f,.17f},{2.46f,.81f,.32f},stone);
    }
    // A row of dinghies under the trees at the edge of the sports grounds.
    for(int i=0;i<6;i++){
        float x=-111.f+i*1.68f;
        crown({x,42.84f,.45f},{.74f,2.11f,.43f},0xecf3ef,8);
        crown({x,42.84f,.72f},{.5f,1.25f,.19f},i%2?0x2685af:0xff9f29,8);
        bar({x,41.94f,.7f},{x,41.94f,6.7f},.041f,white);
        bar({x,41.94f,6.63f},{x,44.63f,.51f},.018f,iron,4);
    }
    // Dark-roofed learning centre and a glazed projecting bay on its garden side.
    roof(87,16.5f,17,9,7.78f,4.25f,0x494754);
    for(float x:{78.5f,95.5f})face({x,12,7.74f},{x,21,7.74f},{x,16.5f,12.15f},0xf6efda);
    box({87,19.5f,9},{12.7f,2,2.41f},white);
    box({87,19.5f,10.33f},{13,2.27f,.25f},0x494754);
    for(int j=0;j<7;j++)box({81.65f+j*1.77f,20.53f,9.14f},{1.48f,.15f,1.66f},glass);
    // Low hedgerows and a shade tree on the castle terrace.
    for(float x:{53.f,58.f,70.f,74.f}){
        for(int i=0;i<10;i++)crown({x+.34f*i,14.83f,deck+.48f},{.52f,.49f,.65f},i%2?0x296128:0x30572a,6);
    }
    V base{54,12,deck};
    bar(base,base+up*4.7f,.22f,0x6a4836);
    for(int i=0;i<31;i++){
        V q=base+dir(i*2.31f)*(1.2f+rnd()*1.7f)+up*(3.74f+2.53f*rnd());
        if(i%4==0)bar(base+up*2,q,.076f,0x533527);
        Color leaf=i%3?0x9d3723:0xca5b24;
        crown(q,{1.05f,1.08f,1.18f},leaf,9);
        for(int j=0;j<145;j++){
            float z=1.94f*(j/145.f)-.94f;
            V d=dir(j*2.39996f+i)*sqrtf(1-z*z)+up*z;
            float size=.12f+.118f*sinf(i*27.f+j*21.f);
            V start=q+d*(.86f+size),tip=start+d*(.19f+size)+up*.12f;
            V width=up.cross(d)*(.068f+.45f*size);
            face(start,(start+tip)*.5f+width,tip,leaf,.92f+.35f*z+size);
            face(start,tip,(start+tip)*.5f-width,leaf,.84f+.29f*z+size);
        }
    }
}
