// Curved surfaces share their normals across each band. Surface highlights follow
// the view, including when the player orbits a parked car or turns the boat.
struct Bodywork {
    Mesh& m;
    V view;
    Bodywork(Mesh& mesh,V camera):m(mesh){
        V d=camera-m.origin;view={m.f.dot(d),m.r.dot(d),d.z};
    }
    Vertex vertex(V p,V n,Color c,float gloss) const{
        V normal=m.f*n.x+m.r*n.y+up*n.z;
        V eyeRay=(view-p).unit();
        V bounce=n*(2*n.dot(eyeRay))-eyeRay;
        V worldRay=m.f*bounce.x+m.r*bounce.y+up*bounce.z;
        float diffuse=.57f+.19f*normal.z+.38f*std::max(0.f,normal.dot({-.52f,.38f,.76f}));
        V base=rgb(c)*diffuse;
        if(gloss>0){
            float rim=1-clamp(n.dot(eyeRay),0,1);
            float sky=clamp(7*(bounce.z-.035f),0,1);
            float strip=expf(-fabsf(bounce.z-.19f)*12);
            V reflected=V{.19f,.21f,.19f}*(1-sky)+V{.45f,.69f,.94f}*sky+V{.54f,.41f,.25f}*strip;
            float fresnel=gloss*(.21f+.59f*rim*rim*rim);
            float spot=powf(clamp(worldRay.dot({-.52f,.38f,.76f}),0,1),90.f);
            base=base*(1-fresnel*.66f)+reflected*fresnel+V{1,.94f,.8f}*(spot*gloss*1.35f);
        }
        return {m.world(p),base};
    }
    void panel(Vertex a,Vertex b,Vertex c,Vertex d){
        m.v.push_back(a);m.v.push_back(b);m.v.push_back(c);
        m.v.push_back(a);m.v.push_back(c);m.v.push_back(d);
    }
    void ball(V center,V radii,Color col,int count=12,int bands=7,float gloss=.1f,float shape=1){
        auto power=[&](float a,float exponent){return copysignf(powf(fabsf(a),exponent),a);};
        auto unit=[&](float a,float h,float exponent){
            return V{power(cosf(a)*cosf(h),exponent),power(sinf(a)*cosf(h),exponent),power(sinf(h),exponent)};
        };
        Vertex last[41];
        for(int j=0;j<=bands;j++){
            float h=pi*(float(j)/bands-.5f);
            Vertex previous{},corner{};
            for(int i=0;i<=count;i++){
                float a=tau*i/count;
                V q=unit(a,h,shape),n=unit(a,h,2-shape);
                Vertex pt=vertex(center+V{q.x*radii.x,q.y*radii.y,q.z*radii.z},V{n.x/radii.x,n.y/radii.y,n.z/radii.z}.unit(),col,gloss);
                if(j&&i)panel(corner,last[i],pt,previous);
                if(j)corner=last[i];
                last[i]=previous=pt;
            }
        }
    }
    template<class Path>
    void trim(Path path,int segments,float radius,Color col,int sides=5){
        V a=path(0.f);
        for(int i=1;i<=segments;i++){
            V b=path(float(i)/segments);m.bar(a,b,radius,col,sides);a=b;
        }
    }
    void wheel(V hub,float side,float yaw,float roll,bool detailed){
        V f=dir(yaw),r=up.cross(f)*side;
        auto at=[&](float angle,float radius,float depth){return hub+(f*cosf(angle)+up*sinf(angle))*radius+r*depth;};
        int count=detailed?40:16;
        auto band=[&](float rad,float depth,float next,float end,Color c,float gloss){
            auto point=[&](int i,float radius,float off){
                float a=tau*i/count;
                V n=((f*cosf(a)+up*sinf(a))*(end-depth)+r*(rad-next)).unit();
                return vertex(at(a,radius,off),n,c,gloss);
            };
            Vertex a=point(0,rad,depth),b=point(0,next,end);
            for(int i=1;i<=count;i++){
                Vertex q=point(i,rad,depth),t=point(i,next,end);panel(a,q,t,b);a=q;b=t;
            }
        };
        band(.316f,-.13f,.365f,-.095f,0x1d2027,.08f);
        band(.365f,-.095f,.365f,.092f,0x252731,.06f);
        band(.365f,.092f,.344f,.127f,0x292c33,.16f);
        band(.344f,.127f,.27f,.135f,0x171b21,.1f);
        band(.27f,.135f,.252f,.136f,0xc3cbd2,.85f);
        band(.252f,.136f,.237f,.08f,0x232833,.52f);
        band(.237f,.08f,0,.08f,0x11151d,.06f);
        if(detailed){
            band(.208f,.081f,.092f,.081f,0x777e81,.66f);
            band(.313f,.131f,.31f,.132f,0x40434b,.3f);
            m.bar(hub+r*.099f-f*.16f-up*.079f,hub+r*.099f-f*.16f+up*.079f,.043f,0xdf3120,8);
        }
        for(int j=0;j<5;j++){
            float a=roll+tau*j/5;
            for(float s:{-1.f,1.f}){
                V inner=at(a+.22f*s,.045f,.139f),outer=at(a+.2f*s,.253f,.135f);
                V tip=at(a+.33f*s,.253f,.126f);
                m.quad(inner,outer,tip,at(a+.43f*s,.06f,.135f),s>0?0xc1ccd8:0x8795a7,.96f);
                m.bar(inner,outer,.008f,0xe5eaee,4);
            }
            if(detailed)m.bar(at(a,.046f,.137f),at(a,.046f,.157f),.009f,0xd1d6db);
        }
        m.bar(hub+r*.1f,hub+r*.144f,.058f,0x384353,12);
        m.bar(hub+r*.144f,hub+r*.151f,.03f,0xcfdbdf,12);
    }
    void coupe(Color paint,float steerAngle,float roll,bool brake,bool detail){
        constexpr Color dark=0x171c26,silver=0xd6e0e6;
        auto rad=[](float x){return 1.f-.043f*cosf(x*2.39f)-.207f*powf(fabsf(x/2.21f),8.f);};
        auto shoulder=[](float x){return .91f-.061f*x+.036f*(1-cosf(2.42f*x))-.109f*powf(fabsf(x/2.21f),6.f);};
        auto frame=[&](float x,float s,int j){
            float w=rad(x),h=shoulder(x),cut=fabsf(fabsf(x)-1.345f);
            float sill=cut<.431f?.35f+sqrtf(.431f*.431f-cut*cut):.157f;
            float y[]={.89f,.969f,.998f,1,.993f,.96f,.86f,.69f,.38f,0};
            float z[]={sill-.004f,sill,sill+.28f*(h-sill),sill+.72f*(h-sill),h-.048f,h-.008f,h+.019f,h+.022f,h+.008f,h+.027f};
            float a[]={-1.42f,-.5f,-.08f,-.05f,.24f,.68f,1.26f,1.62f,1.46f,pi/2};
            V n{.057f+.56f*powf(fabsf(x/2.21f),7)*copysignf(1.f,x),s*cosf(a[j]),sinf(a[j])};
            return vertex({x,s*w*y[j],z[j]},n.unit(),j==0?dark:paint,.91f);
        };
        m.box({0,0,.305f},{3.99f,1.43f,.25f},dark);
        for(float s:{-1.f,1.f}){
            Vertex row[10];
            int bands=detail?96:44;
            for(int i=0;i<=bands;i++){
                float x=-2.21f+4.42f*i/bands;
                Vertex prev{},corner{};
                for(int j=0;j<10;j++){
                    auto cur=frame(x,s,j);
                    if(i&&j)panel(corner,row[j],cur,prev);
                    if(i)corner=row[j];
                    prev=row[j]=cur;
                }
            }
            for(float center:{-1.345f,1.345f}){
                wheel({center,.89f*s,.364f},s,center>0?steerAngle:0,roll,detail);
                auto arch=[&](float f){
                    float a=pi*f,x=center+.433f*cosf(a);
                    return V{x,s*rad(x)*.981f,.35f+.433f*sinf(a)};
                };
                trim(arch,detail?24:12,.022f,dark);
                for(float a:{0.f,1.f}){auto q=arch(a);m.bar(q,q-up*.18f,.023f,dark);}
            }
            m.bar({-.91f,s*.947f,.173f},{.9f,s*.947f,.173f},.046f,dark);
            m.bar({-.89f,s*.966f,.202f},{.86f,s*.966f,.202f},.016f,silver);
            if(detail){
                for(float x:{-.86f,.81f})
                    trim([&](float f){float t=x*(.84f+.16f*f);return V{t,s*rad(t)*(.996f+.007f*sinf(pi*f)),.246f+f*.654f};},10,.006f,0x552024);
                trim([&](float f){float x=-.73f+1.41f*f;return V{x,s*rad(x),.268f};},10,.006f,0x521e22);
                ball({-.597f,s*rad(-.597f),.841f},{.113f,.018f,.019f},dark,10,5,.65f);
            }
            m.bar({.588f,s*.84f,.99f},{.51f,s*1.065f,1.025f},.033f,dark);
            ball({.485f,s*1.107f,1.055f},{.106f,.137f,.061f},paint,12,6,.86f,.72f);
            ball({.404f,s*1.107f,1.055f},{.029f,.114f,.049f},silver,12,6,.92f);
        }
        // A continuous canopy arcs from the rear deck over the cabin to the bonnet.
        auto roof=[](float x){
            float f=clamp((x+1.63f)/2.77f,0,1);
            return .996f-.061f*x+.461f*powf(sinf(pi*f)<0?0:sinf(pi*f),1.26f);
        };
        auto canopy=[&](float x,float s,int j){
            float flare=(x+.28f)*(x+.28f)*.054f;
            float width[]={.874f,.865f,.726f,.698f,.635f,.45f,.27f,0};
            float curve[]={.0f,.035f,.856f,.933f,.982f,1.f,1.019f,1.027f};
            float a[]={.23f,.23f,.28f,.61f,1.21f,1.44f,1.51f,pi/2};
            float h=shoulder(x),top=roof(x);
            V q{x,s*(width[j]-flare*width[j]),h-.016f+(top-h+.02f)*curve[j]};
            V n{(roof(x-.01f)-roof(x+.01f))*50*sinf(a[j]),s*cosf(a[j]),sinf(a[j])};
            return std::pair<V,V>{q,n.unit()};
        };
        for(float s:{-1.f,1.f}){
            int bands=detail?50:20;
            for(int i=0;i<bands;i++){
                float x=-1.63f+2.77f*i/bands,b=x+2.77f/bands,t=(b+x)*.5f;
                for(int j=0;j<7;j++){
                    bool glassPanel=j==1?(t> -1.14f&&t<.81f&&fabsf(t+.57f)>.033f):
                        j>=3&&((t<-.818f&&t> -1.536f)||(t>.25f&&t<1.064f));
                    Color c=glassPanel?0x12304a:j==0?dark:paint;
                    auto make=[&](float xx,int k){auto [p,n]=canopy(xx,s,k);return vertex(p,n,c,glassPanel?1.39f:.81f);};
                    panel(make(x,j),make(b,j),make(b,j+1),make(x,j+1));
                }
            }
            trim([&](float f){return canopy(-1.16f+2.02f*f,s,1).first;},20,.018f,dark);
            trim([&](float f){return canopy(-1.16f+2.02f*f,s,2).first;},20,.017f,dark);
            m.bar(canopy(-1.29f,s,1).first,canopy(-.8f,s,2).first,.047f,paint);
            m.bar(canopy(.239f,s,2).first,canopy(.91f,s,1).first,.041f,paint);
        }
        for(float end:{-1.f,1.f}){
            bool rear=end<0;
            float h=shoulder(2.21f*end);
            ball({2.076f*end,0,(h+.186f)*.5f},{.192f,.885f,(h-.127f)*.5f},paint,24,12,.87f,.42f);
            ball({2.146f*end,0,.231f},{.143f,.848f,.092f},dark,20,8,.27f,.52f);
            ball({2.267f*end,0,.363f},{.038f,.631f,.142f},dark,22,8,.13f,.61f);
            for(int k=-5;k<=5;k++)m.bar({2.301f*end,k*.107f,.276f},{2.301f*end,k*.107f,.454f},.009f,0x3c4650);
            ball({2.266f*end,0,h-.134f},{.052f,.846f,.089f},dark,26,8,.6f,.63f);
            for(float s:{-1.f,1.f}){
                Color lamp=rear?(brake?0xffafa1:0xff291c):0xe9ffff;
                auto led=[&](float f){return V{end*(2.32f-.045f*f*f),s*(.312f+.48f*f),h-.137f+.023f*f*f};};
                trim(led,10,.025f,lamp,7);
                trim([&](float f){return led(f)-up*.046f;},10,.009f,rear?0xff7339:white);
                if(rear){
                    V tip{-2.323f,.673f*s,.254f};
                    m.bar(tip,tip+V{.18f,0,0},.081f,silver,15);
                    m.bar(tip,tip-V{.006f,0,0},.066f,0x141519,15);
                    m.bar({-1.96f,s*.61f,.972f},{-2.05f,s*.61f,1.046f},.025f,dark);
                }
            }
        }
        ball({-2.065f,0,1.046f},{.123f,.921f,.032f},dark,24,6,.5f,.54f);
        m.box({-2.319f,0,.474f},{.021f,.486f,.135f},0xe4e9e9);
        m.box({-2.331f,.217f,.474f},{.005f,.048f,.135f},0x18448f);
        for(int i=0;i<6;i++)m.box({-2.332f,.15f-.061f*i,.474f},{.005f,.021f+(i%2)*.012f,.071f},0x273440);
        for(float s:{-1.f,1.f})m.bar({-2.327f,0,.696f},{-2.327f,s*.082f,.763f},.012f,silver);
    }
};
float wheelSpin=0;
bool braking=false;
void motor(V p,float yaw,Color c,bool driver){
    actors.at(p,yaw);
    Bodywork carBody{actors,eye};
    carBody.coupe(c,driver?steer*.48f:0,driver?wheelSpin:0,driver&&braking,flat(p,eye)<32);
}
