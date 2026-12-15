void vessel(V p,float a,bool sail,Color c){
    Mesh& m=actors;
    m.at(p,a);
    Bodywork b(m,eye);
    const int steps=sail?12:38;
    float speed=sail?0:fabsf(boat.speed);
    bool helm=!sail&&mode==2;
    float rise=sail?0:.013f*sinf(time*3.1f)+.0041f*speed;
    float bank=sail?.11f*sinf(a*3):helm?-.009f*speed*steer:0;
    auto transform=[&](V v){return V{v.x,v.y,v.z+rise*v.x+v.y*bank};};
    auto rim=[&](float f,float s,int j){
        float w=1.075f*powf(std::max(0.f,1-powf(f,3.8f)),.66f);
        float bow=f*f*f;
        float width[]={0,.62f,.835f,.96f,1,1.008f,.96f,.78f,.76f};
        float height[]={-.26f,-.132f,.005f,.39f,.53f,.57f,.66f,.66f,.33f};
        float x=-2.25f+5.25f*f;
        return transform({x+(j<3?-.33f*bow:0),s*w*width[j],height[j]+bow*.27f});
    };
    Color palette[]={0x21394b,0x405b64,0xf4eee2,c,0x253a4a,white,0xfffcf4,stone};
    for(float s:{-1.f,1.f}){
        for(int i=0;i<steps;i++){
            float f=float(i)/steps,t=float(i+1)/steps;
            for(int j=0;j<8;j++){
                auto point=[&](float u,int k){
                    V n=V{u*u*u*2,s,k<3?-.73f:k>5?1.41f:.04f}.unit();
                    return b.vertex(rim(u,s,k),n,palette[j],.82f);
                };
                b.panel(point(f,j),point(t,j),point(t,j+1),point(f,j+1));
            }
            if(!sail&&f>.67f)m.quad(rim(f,s,7),rim(t,s,7),rim(t,0,7),rim(f,0,7),0xf5ebd6);
        }
        for(int j=0;j<8;j++)m.quad(rim(0,s,j),rim(0,0,j),rim(0,0,j+1),rim(0,s,j+1),palette[j]);
    }
    if(sail){
        m.bar({0,0,.53f},{0,0,7},.042f,white);
        m.bar({0,0,1.38f},{-2.27f,0,1.38f},.036f,ink);
        for(float side:{-1.f,1.f})for(int i=0;i<9;i++){
            auto sailPoint=[&](int row,int column){
                float u=row/9.f,w=column/6.f;
                return V{side*(.06f+2.32f*(1-u)*w),(.26f+.07f*sinf(2*time+a))*sinf(pi*w)*(1-u),1.41f+u*(side>0?4.65f:5.54f)};
            };
            for(int j=0;j<6;j++)m.quad(sailPoint(i,j),sailPoint(i+1,j),sailPoint(i+1,j+1),sailPoint(i,j+1),side>0||i==6?c:white,.89f+.11f*sinf(j*.72f));
        }
        return;
    }
    for(int i=-7;i<=7;i++)m.box(transform({-.49f,i*.106f,.324f}),{3.4f,.1f,.036f},i%2?0xb87b45:0xc58b5e);
    for(float s:{-1.f,1.f}){
        b.trim([&](float f){return rim(.54f+.44f*f,s,6)+up*.14f;},16,.019f,0xd4e1dd);
        for(float f:{.54f,.71f,.87f,.98f})m.bar(rim(f,s,6),rim(f,s,6)+up*.14f,.02f,white);
        b.ball(transform({-.42f,.415f*s,.548f}),{.329f,.31f,.149f},0xfff3d9,14,7,.25f,.54f);
        b.ball(transform({-.704f,.415f*s,.775f}),{.094f,.314f,.33f},white,14,8,.28f,.59f);
        b.ball(transform({-.79f,.415f*s,.855f}),{.019f,.222f,.113f},0xae591f,12,6,.22f,.62f);
        b.ball(transform({.52f,.472f*s,.634f}),{.28f,.36f,.25f},0x303940,12,7,.37f,.55f);
        b.ball(transform({-1.91f,.38f*s,.559f}),{.321f,.379f,.133f},0xf6e9d4,12,6,.34f,.52f);
        b.ball(transform({-2.34f,.69f*s,.214f}),{.351f,.31f,.075f},white,12,6,.38f,.46f);
        for(int j=0;j<4;j++)m.bar(transform({-2.36f-j*.066f,.481f*s,.291f}),transform({-2.36f-j*.066f,.891f*s,.291f}),.026f,wood);
        auto glassPoint=[&](float f,float y){
            return transform({.92f-.68f*powf(f,4)-.29f*y,f*s*(.881f-.049f*y),.68f+(.572f-.17f*f)*y});
        };
        for(int i=0;i<14;i++){
            float f=i/14.f,t=(i+1)/14.f;
            m.quad(glassPoint(f,0),glassPoint(t,0),glassPoint(t,1),glassPoint(f,1),tint(0x447997,1.06f-f*.44f),1);
        }
        for(float r:{0.f,1.f})b.trim([&](float f){return glassPoint(f,r);},15,.024f,white);
        for(float f:{.193f,1.f})m.bar(glassPoint(f,0),glassPoint(f,1),.027f,0xbecdd5);
    }
    b.ball(transform({-2.43f,0,.476f}),{.318f,.337f,.481f},0x192331,22,10,.89f,.63f);
    b.ball(transform({-2.438f,0,.748f}),{.327f,.348f,.085f},0x334557,18,6,.6f,.63f);
    m.bar(transform({-2.757f,-.19f,.614f}),transform({-2.757f,.19f,.614f}),.015f,c);
    if(helm){
        b.ball(transform({-.401f,.414f,.996f}),{.174f,.222f,.35f},gold);
        b.ball(transform({-.375f,.414f,1.468f}),{.135f,.122f,.187f},0xc48b63);
        b.ball(transform({-.407f,.414f,1.563f}),{.154f,.147f,.129f},ink);
        for(float s:{-1.f,1.f}){
            V elbow=transform({-.281f,.415f+s*.314f,.933f});
            m.bar(transform({-.41f,.415f+s*.193f,1.185f}),elbow,.081f,gold,10);
            m.bar(elbow,transform({.05f,.415f+s*.176f,1.074f}),.067f,gold,10);
        }
    }
    if(speed>1.8f){
        float wake=std::min(speed*.61f,11.8f);
        for(float s:{-1.f,1.f})for(int i=0;i<238;i++){
            float f=fmodf(i*.618034f+time*(.823f+.012f*speed),1.f),offset=sinf(i*163.53f);
            float x=-1.24f-wake*f;
            float y=s*(.87f+f*wake*.26f+offset*(.24f+.61f*f));
            float life=1-f;
            V start{x,y,.037f+life*.093f*sinf(i*27.f+time*6)};
            V edge=start+V{-.43f*life,.164f*s*life,.026f*life};
            m.face(start,edge,start+V{.28f,-.118f*s,life*life*.19f*(1+offset)},i%5?0xdaffff:0x73c7d8,.95f);
        }
    }
}
