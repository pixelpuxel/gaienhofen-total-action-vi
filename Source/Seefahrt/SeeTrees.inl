// Stable local seeds give trees independent variation, even when a building moves.
void tree(float x,float y,float height,bool solid=true){
    if(solid)wall(x,y,.5f,.5f);
    const V base{x,y,0};
    uint32_t bits=uint32_t(int(x*197)) ^ (uint32_t(int(y*823))<<7) ^ 0x883ba9fu;
    auto randomUnit=[&](){bits=1664525u*bits+1013904223u;return (bits>>8)/16777216.f;};
    bool shore=y>40;
    bool willow=shore&&(x==28||x==98||(x<0&&int(fabsf(x))%3==0));
    bool tall=!shore&&randomUnit()>.79f;
    bool close=solid&&x>-122&&x<102&&y>-120;
    const Color colors[]={0x487f30,0x57943b,0x448348,0x698b28,0x36713b,0x688f3c,0x578033};
    Color foliage=willow?0x76a442:colors[int(randomUnit()*7)];
    Color bark=tall?0x8e816b:0x684d39;
    float h=height,spread=(willow?.42f:tall?.17f:.32f)*h;
    float rotation=tau*randomUnit();
    V lean=dir(rotation)*h*(willow?.093f:.041f);
    V fork=base+up*(h*.295f)+lean*.46f;
    V trunk=fork+up*(h*.225f)+lean*.72f;
    tube(base,fork,.034f*h,.022f*h,bark,9);
    tube(fork,trunk,.024f*h,.011f*h,tint(bark,1.08f),7);
    for(int k=0;k<6;k++){
        V u=dir(rotation+k*1.047f);
        tube(base+u*.026f*h+up*.068f*h,base+u*(.059f*h)+up*.063f,.014f*h,.005f*h,tint(bark,.85f),4);
    }
    #ifndef SEE_METAL
    oval({x+h*.18f,y-h*.13f,.073f},.39f*h,.32f*h,0x4d7134);
    #endif
    // Each bough has three independently angled smaller branches.
    int count=close?12:8;
    for(int k=0;k<count;k++){
        float f=float(k)/count;
        float angle=rotation+2.39996f*k+.37f*randomUnit();
        V along=dir(angle),side=up.cross(along);
        float radius=spread*(.91f-.56f*f)*(.71f+.43f*randomUnit());
        V start=fork+(trunk-fork)*f;
        V elbow=start+along*(radius*.47f)+up*(h*(.09f+.07f*randomUnit()));
        V tip=base+lean+along*radius+up*h*(.51f+f*.39f+randomUnit()*.09f);
        tube(start,elbow,h*(.016f-.007f*f),.009f*h,bark,5);
        tube(elbow,tip,.01f*h,.0035f*h,tint(bark,1.14f),5);
        for(int j=0;j<3;j++){
            float r=h*(.098f+randomUnit()*.058f)*(tall?.84f:1.f);
            V q=tip+side*((j-1)*r*.83f)+up*((randomUnit()-.5f)*r)+along*(j==1?r*.39f:-r*.37f);
            if(close)tube(elbow+(tip-elbow)*.63f,q,.055f,.018f,bark,4);
            Color c=tint(foliage,.72f+.27f*f+.34f*randomUnit());
            crown(q,{r,r*.94f,r*(tall?1.32f:.91f)},c,5);
            if(!close)continue;
            for(int i=0;i<20;i++){
                float a=i*2.39996f+angle;
                float z=randomUnit()*1.8f-.8f;
                V d=dir(a)*sqrtf(1-z*z)+up*z;
                V u=up.cross(d).unit(),w=d.cross(u);
                float size=r*(.16f+.22f*randomUnit());
                V first=q+d*(r*.69f);
                V last=first+d*size*(1.12f+.64f*randomUnit())+w*(size*.52f);
                V mid=(first+last)*.5f;
                float brightness=.86f+.28f*z+.36f*randomUnit();
                face(first,mid+u*size*.43f,last,c,brightness);
                face(first,last,mid-u*size*.44f,c,brightness*.91f);
            }
            if(willow&&j!=1&&k<count-3)for(int i=0;i<7;i++){
                V a=q+along*(r*(.46f+.32f*randomUnit()))+side*((randomUnit()-.5f)*1.76f*r);
                float drop=(a.z-1.6f)*(.45f+.55f*randomUnit());
                float width=.095f+.093f*randomUnit();
                for(int l=0;l<7;l++){
                    V b=a+along*(r*.052f*(3-l))+side*(.18f*randomUnit()-.09f)-up*(drop/7);
                    float v=width*(1-l*.105f);
                    quad(a+side*v,a-side*v,b-side*v*.77f,b+side*v*.77f,c,.85f+randomUnit()*.45f);
                    face(a,b,b+along*v*1.65f,c,1.19f);
                    a=b;
                }
            }
        }
    }
}
