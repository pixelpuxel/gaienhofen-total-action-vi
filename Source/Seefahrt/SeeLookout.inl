// A fictional bell tower with a continuous spiral and a covered lookout.
static constexpr V lookout{74,-113,0};
static V spiral(float t){
    return lookout+dir(pi*.5f+tau*2.99f*t)*3.95f+up*(22.f*t);
}
void bellTower(){
    V p=lookout;
    wall(p.x,p.y,10.32f,10.32f);
    tube(p,p+up*21.85f,2.38f,2.27f,0xe6ca96,12);
    for(int i=0;i<12;i++){
        V n=dir(i*tau/12);
        V a=p+n*5.36f;
        box(a+up*11.88f,{.25f,.25f,23.76f},0x825131);
        V b=p+dir((i+1)*tau/12)*5.36f;
        for(float h:{1.f,7.36f,14.7f,21.94f,23.08f}){
            if(h==1&&(i==2||i==3))continue;
            bar(a+up*h,b+up*h,.074f,0x563925);
        }
        rail(a+up*22,b+up*22,1.16f,.19f,0x3a4b53);
        V z=p+n*1.89f+up*22.87f;
        bar(a+up*23.58f,z+up*2.4f,.117f,wood);
    }
    for(int i=0;i<150;i++){
        float f=i/150.f,t=(i+1)/150.f;
        V a=spiral(f),b=spiral(t);
        V n=dir(pi*.5f+tau*2.99f*f),u=dir(pi*.5f+tau*2.99f*t);
        V c=b-up*(b.z-a.z);
        Color step=i%3?0xc58b50:0xb97844;
        quad(a-n*1.38f,c-u*1.38f,c+u*1.14f,a+n*1.14f,step,1);
        quad(c-u*1.38f,b-u*1.38f,b+u*1.14f,c+u*1.14f,0x754528);
        for(float s:{-1.23f,1.064f}){
            V first=a+n*s,last=b+u*s;
            bar(first,first+up*1.09f,.033f,ink);
            bar(first+up*1.09f,last+up*1.09f,.051f,wood);
            bar(first+up*.58f,last+up*.58f,.024f,ink);
        }
    }
    for(int k=0;k<60;k++){
        if(k>8&&k<15)continue;
        V v=p+up*22;
        face(v,v+dir(k*tau/60)*5.32f,v+dir((k+1)*tau/60)*5.32f,0xba8149,1);
    }
    tube(p+up*24.6f,p+up*29,5.87f,0,0x557973,12);
    bar(p+up*28.88f,p+up*31.16f,.091f,0x513524);
    bar(p+V{0,-.766f,30.39f},p+V{0,.766f,30.39f},.097f,0x513524);
    tube(p+up*22.91f,p+up*23.91f,.835f,.464f,0xc0862e,20);
    bar(p+up*22.84f,p+up*22.97f,.914f,0xe6aa40,20);
    bar(p+up*23.86f,p+up*24.75f,.168f,ink,10);
    crown(p+up*22.762f,{.13f,.13f,.166f},0x735025);
    for(int i=0;i<4;i++){
        V n=dir(i*pi/2),q=p+n*2.49f+up*16;
        bar(q,q+n*.1f,1.51f,ink,24);bar(q+n*.11f,q+n*.18f,1.4f,white,24);
        q=q+n*.2f;bar(q,q+up*1.1f,.075f,ink);bar(q,q+up.cross(n)*.85f,.075f,ink);
        for(int j=0;j<12;j++){
            V d=up*cosf(j*tau/12)+up.cross(n)*sinf(j*tau/12);
            bar(q+d*1.22f,q+d*1.34f,.038f,0x58412b);
        }
    }
}
void courtyard(){
    for(int j=0;j<3;j++){
        float x=j*5.f;
        for(float s:{-1.f,1.f}){
            bed(x+1.04f*s,-46,.092f,2.266f,.107f,white);
            bed(x,-46+1.09f*s,2.176f,.073f,.108f,white);
        }
        ring({x,-46,.109f},.74f,.74f,.061f,j==0?gold:j==1?0x47dffc:red,20);
        for(int k=0;k<=j;k++)bed(x-.42f+j*.14f,-46+(k-j*.5f)*.34f,.61f,.108f,.117f,white);
    }
    for(float x:{-5.f,26.f}){
        V p{x,-48.35f,.036f};if(x>0)p.y=-55.04f;
        box(p+up*.851f,{2.384f,.933f,.11f},wood);
        for(float s:{-1.f,1.f}){
            box(p+V{s*.85f,0,.433f},{.16f,.76f,.866f},0x35384c);
            box(p+V{s*.87f,0,2.12f},{.058f,.068f,2.29f},0x4f3227);
        }
        for(int j=0;j<7;j++)box(p+V{(j-3)*.41f,0,3.126f},{.418f,1.87f,.11f},j%2?white:0x167e86);
        crown(p+V{-.64f,.08f,1.19f},{.27f,.198f,.34f},0xd26224);
        box(p+V{.51f,0,1.066f},{.49f,.31f,.331f},ink);
        bar(p+V{.51f,.124f,1.067f},p+V{.51f,.327f,1.067f},.138f,glass,16);
        for(int j=0;j<6;j++)bar(p+V{-.113f,j*.07f,.928f},p+V{.162f,j*.07f,.928f},.018f,j%2?white:gold);
    }
    for(int j=0;j<7;j++){
        V p{-92.f+1.18f*j,45.39f,.08f};
        box(p+up*.76f,{.83f,.68f,1.47f},0x526962);
        box(p+V{0,.37f,.954f},{.61f,.23f,.668f},j%2?0xf99327:0xffcb22);
        box(p+V{0,.492f,.94f},{.069f,.066f,.676f},ink);
        for(float h:{.79f,1.132f})box(p+V{0,.511f,h},{.63f,.056f,.062f},ink);
    }
    for(int j=0;j<3;j++){
        V pos{-114.f+j*3.51f,43,.13f};
        for(float s:{-1.f,1.f})for(float y:{-1.38f,1.38f})bar(pos+V{.73f*s,y,0},pos+V{.73f*s,y,.74f},.056f,ink);
        crown(pos+up*.76f,{.962f,2.344f,.43f},0xe7eeed,16);
        bar(pos+up*.862f,pos+up*7.52f,.044f,aluminium);
        face(pos+up*7.42f,pos+up*1.49f,pos+V{0,2.37f,1.49f},white,1);
        face(pos+up*6.37f,pos+V{0,-2.14f,1.16f},pos+up*1.16f,0x5698b2,1);
    }
}
