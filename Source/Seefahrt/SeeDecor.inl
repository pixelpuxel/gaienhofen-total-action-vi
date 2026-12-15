// Set dressing in room-local coordinates.
void plant(V p,float size){
    tube(p,p+up*(size*.39f),size*.145f,size*.21f,0xb05a35,12);
    bar(p+up*(size*.36f),p+up*(size*.41f),size*.224f,0xd78f66,12);
    bar(p+up*(size*.4f),p+up*(size*.415f),size*.193f,0x44332b,12);
    for(int k=0;k<19;k++){
        V stem=p+up*(.406f*size),d=dir(k*2.39f);
        V tip=stem+d*(size*(.15f+.3f*rnd()))+up*size*(.21f+.58f*rnd());
        V mid=(stem+tip)*.5f+up*.184f*size;
        V width=up.cross(d)*size*.087f;
        Color leaf=k%3?0x387547:0x709b3b;
        face(stem,mid+width,tip,leaf,1.08f);face(stem,tip,mid-width,leaf,.8f);
        bar(stem,mid,.007f*size,0x8db348,4);
    }
}
void wallClock(V p,float scale){
    V axis{1,0,0};
    bar(p,p-axis*.078f,scale,0x253341,40);
    bar(p-axis*.092f,p-axis*.101f,scale*.906f,0xfdf6df,40);
    V c=p-axis*.119f;
    for(int k=0;k<60;k++){
        V d{0,sinf(k*pi/30),cosf(k*pi/30)};
        bar(c+d*(scale*(k%5?.81f:.68f)),c+d*(scale*.857f),k%5?.006f:.014f,ink,4);
    }
    bar(c,c+V{0,.56f,.31f}*scale,.019f,ink);
    bar(c,c+V{0,-.045f,.756f}*scale,.016f,red);
}
void poster(V p,int index){
    Color accent[]={0xef7735,0x3797ae,0x71a958,0xe7a935,0xbd4554};
    Color c=accent[index%5];
    box(p,{1.224f,.047f,1.638f},white);
    box(p+V{0,-.034f,.234f},{1.09f,.028f,.993f},c);
    for(int j=0;j<5;j++){
        V a=p+V{-.43f+.178f*j,-.063f,.081f};
        box(a,{.115f,.028f,.186f+.427f*rnd()},j%2?white:0x183955);
    }
    for(int k=0;k<4;k++){
        float width=.38f+.61f*rnd();
        box(p+V{-.52f+width*.5f,-.044f,-.374f-.094f*k},{width,.023f,.047f},k?ink:c);
    }
    for(float side:{-1.f,1.f})bar(p+V{side*.551f,-.069f,.768f},p+V{side*.551f,-.077f,.768f},.027f,red);
}
void hallProps(bool night){
    for(float side:{-1.f,1.f}){
        for(int j=0;j<8;j++){
            float x=-11.83f+j*3.1f;
            V a{x,side*8.02f,1.92f},b=a+up*4.12f;
            box((a+b)*.5f,{.127f,.174f,4.136f},0x664a33);
            if(side<0){
                for(int l=0;l<4;l++){
                    float y=side*7.912f+.045f*sinf(l*2.17f);
                    box({x+l*.109f,y,2.77f},{.117f,.115f,5.51f},l%2?0x162962:0x293f7a);
                }
            }
        }
        V q{9.5f,side*4.373f,.091f};
        bar(q,q+up*2.026f,.024f,ink);
        for(int j=0;j<3;j++)bar(q+up*.36f,q+dir(j*tau/3)*.341f,.022f,ink);
        V mic=q+up*2.026f;
        bar(mic,mic+V{-.32f,-side*.39f,.188f},.022f,ink);
        crown(mic+V{-.322f,-side*.39f,.188f},{.089f,.078f,.082f},0x394751);
        for(int j=0;j<14;j++){
            float u=j*.0714f;
            V aa=q+V{1.89f*u,side*.634f*sinf(u*6),.026f};
            V bb=q+V{1.89f*(u+.0714f),side*.634f*sinf((u+.0714f)*6),.026f};
            bar(aa,bb,.018f,ink,4);
        }
        plant({8.15f,side*7.29f,.024f},1.63f);
        plant({-12.14f,side*4.68f,.024f},1.87f);
    }
    for(int i=0;i<5;i++)poster({-9+i*2.01f,7.99f,3.04f},i);
    for(int j=-4;j<=4;j++){
        V anchor{-13.75f,j*1.82f,5.37f};
        bar(anchor,anchor+V{22,0,-.207f},.011f,0x1b2c4c,4);
        for(int i=0;i<22;i++){
            V bulb=anchor+V{.98f*i,0,-.209f-.15f*sinf(i*.28f)};
            if(night)crown(bulb,{.055f,.055f,.082f},i%3?0xffba57:0xfff8b8,6);
            else if(j%3==0){
                Color c[]={teal,0xee6a37,0xf0cd48,0x438bbc};
                face(bulb,bulb+V{.48f,0,0},bulb+V{.24f,.122f,-.49f},c[i%4],1);
            }
        }
    }
    if(!night){
        for(float s:{-1.f,1.f})for(float x=-9;x<8;x+=3.58f)for(int j=0;j<2;j++){
            if(s>0&&j==1&&x<1)continue;
            float y=s*(2.61f+j*3.13f);
            for(float a:{-1.f,1.f})for(float d:{-.72f,0.f,.72f}){
                V plate{x+a*.363f,y+d,.841f};
                for(float k:{-1.f,1.f}){
                    V spoon=plate+V{.15f,.247f*k,0};
                    bar(spoon,spoon-V{.286f,0,0},.011f,0xd4d8d1,5);
                    oval(spoon,.04f,.026f,0xd1d7de,8);
                }
                V base=plate+V{-.075f,.036f,.013f};
                for(int k=0;k<6;k++){
                    V pea=base+dir(k*2.32f)*.078f;
                    oval(pea,.04f,.036f,k%2?0x81b748:0xe9a64d,7);
                }
            }
        }
        for(int j=0;j<7;j++){
            V p{-8.32f+1.6f*j,6.412f,2.89f};
            bar(p,p+up*3.91f,.016f,ink);
            tube(p,p+up*.264f,.265f,.081f,0xce7d33,14);
            oval(p-up*.003f,.242f,.242f,0xffecb2);
        }
    }else{
        for(float s:{-1.f,1.f})for(int i=0;i<10;i++){
            V p{-8.88f+i*1.61f,1.819f*s,.979f};
            for(float k:{-1.f,1.f})bar(p+V{0,.168f*k,0},p+V{.229f,.229f*k,-.236f},.067f,i%2?0x42546f:0x985147);
        }
    }
}
void gymProps(){
    wallClock({14.27f,-3.9f,4.97f},.614f);
    box({14.25f,3.98f,4.96f},{.175f,3.78f,1.51f},ink);
    for(int digit=0;digit<4;digit++){
        int mask[]={0x3f,0x6d,0x06,0x7d};
        V p{14.1f,2.77f+.779f*digit,4.89f};
        for(int k=0;k<7;k++)if(mask[digit]&(1<<k)){
            float y[]={0,.25f,.25f,0,-.25f,-.25f,0};
            float z[]={.45f,.229f,-.229f,-.45f,-.229f,.229f,0};
            bool crossbar=k==0||k==3||k==6;
            box(p+V{0,y[k],z[k]},{.047f,crossbar?.434f:.061f,crossbar?.061f:.384f},digit<2?gold:0xe75a42);
        }
    }
    for(int i=0;i<5;i++){
        float x=-8.f+3.09f*i;
        V anchor{x,5.935f,7.85f};
        bar(anchor,anchor-up*5.91f,.035f,0xb2763b,8);
        V ringPos=anchor-up*6.124f;
        for(int j=0;j<20;j++){
            auto point=[&](int k){return ringPos+V{0,.219f*cosf(k*tau/20),.219f*sinf(k*tau/20)};};
            bar(point(j),point(j+1),.019f,0xca8349);
        }
    }
    for(float x:{-9.f,2.f,8.f}){
        box({x,-7.21f,.483f},{4.25f,.409f,.11f},0xc48e57);
        for(float a:{-1.f,1.f})box({x+a*1.78f,-7.21f,.237f},{.143f,.437f,.463f},0x305672);
        obstacle(x,-7.21f,4.25f,.46f);
    }
    for(int j=0;j<5;j++){
        V q{6.5f+j*.542f,-7.27f,.751f};
        crown(q,{.207f,.207f,.207f},j%2?0xd75c23:0xecdcb3,12);
        ring(q,.211f,.211f,.017f,ink,18);
    }
    for(float s:{-1.f,1.f})for(int j=0;j<6;j++){
        float y=s*static_cast<float>(3+j*.67f);
        tube({10.71f,y,.03f},{10.71f,y,.36f},.15f,.049f,j%2?0xf78a29:0xe4dd43,10);
    }
    for(float x=-12;x<12;x+=2.53f){
        V a{x,-8.41f,7.7f},b{x,8.41f,7.7f};
        bar(a,b,.073f,0x6e705c);
        for(int j=0;j<14;j++){
            V q=a+V{0,1.19f*j,0};
            bar(q+up*.29f,q+V{0,.59f,0},.037f,0x6e705c);
            bar(q+V{0,.59f,0},q+V{0,1.19f,.29f},.037f,0x6e705c);
        }
    }
}
void learningProps(int id){
    Color binders[]={0xc44334,0x4ca591,0xebb446,0x517495,0x772b50};
    bool art=id==4,old=id==5;
    for(float x:{-10.72f,10.48f}){
        plant({x,-6.519f,.012f},1.63f);
        if(!art)plant({x,5.88f,.012f},1.21f);
    }
    for(float x=-10.3f;x<10;x+=3.78f)for(int j=0;j<6;j++)for(int k=0;k<12;k++){
        box({x-1.195f+.181f*k,6.389f,.268f+j*.49f},{.081f,.027f,.037f},j%2?white:gold);
    }
    if(!old)wallClock({12.053f,-2.899f,3.052f},.391f);
    if(id==3){
        for(int j=0;j<8;j++){
            V p{-8.9f+1.079f*j,3.066f,0};
            Color locker=j%2?0x216c80:0x478d93;
            for(int k=0;k<2;k++){
                V a=p+V{k*.478f,0,0};
                box(a+up*.946f,{.469f,.47f,1.88f},locker);
                for(int l=0;l<5;l++)box(a+V{0,-.247f,1.746f-.045f*l},{.281f,.016f,.016f},0x1d4857);
                box(a+V{.143f,-.257f,1.126f},{.041f,.058f,.173f},0xc6ceca);
                box(a+V{0,-.253f,1.368f},{.282f,.024f,.121f},white);
                box(a+V{0,-.27f,1.368f},{.177f,.024f,.023f},0x51687a);
            }
            if(j%2){
                V pack=p+V{.24f,-.417f,.321f};
                crown(pack,{.284f,.211f,.333f},binders[j%5],10);
                box(pack+V{0,-.184f,-.042f},{.317f,.147f,.22f},0x2d4556);
                box(pack+V{0,-.259f,-.046f},{.274f,.015f,.033f},gold);
            }
        }
        obstacle(-4.86f,3.06f,8.83f,.568f);
        for(float x:{-7.33f,0.f,7.33f}){
            for(float y:{-5.571f,5.571f}){
                V pad{x-.3f,y,.831f};
                box(pad,{.747f,.52f,.039f},ink);
                box(pad+V{.344f,0,.252f},{.027f,.528f,.461f},ink);
                box(pad+V{.326f,0,.252f},{.018f,.476f,.387f},teal);
                for(int j=0;j<4;j++)box(pad+V{.311f,0,.176f+.037f*j},{.013f,.311f,.012f},white);
                for(int j=0;j<5;j++)box(pad+V{-.29f+.074f*j,0,.029f},{.051f,.447f,.013f},0x46516a);
                for(int j=0;j<3;j++)box(pad+V{1,0,.058f*j},{.522f,.382f,.046f},binders[j]);
            }
        }
        for(int i=0;i<3;i++)poster({4.23f+i*1.64f,3.216f,1.838f},i);
    }
    if(art){
        for(int i=0;i<8;i++)poster({-9+i*2.186f,6.057f,2.161f},i);
        for(float x:{-7.f,-2.f})for(float y:{-4.1f,4.1f}){
            for(float d:{-1.f,1.f})for(float e:{-1.f,1.f}){
                V p{x+1.56f*d,y+e*.93f,0};
                bar(p+up*.538f,p+up*.623f,.225f,0xba7134,12);
                for(int i=0;i<3;i++)bar(p+dir(i*tau/3)*.214f,p+up*.563f+dir(i*tau/3)*.126f,.029f,wood);
            }
            oval({x,y,.844f},.623f,.392f,0xf5c78b);
            for(int i=0;i<5;i++)oval({x+.417f*cosf(i*tau/5),y+.235f*sinf(i*tau/5),.854f},.108f,.08f,binders[i]);
        }
        for(int j=0;j<11;j++){
            V a{-11.74f+j*1.039f,-5.514f,3.417f};
            bar(a,a+V{1.039f,0,0},.014f,ink);
            box(a-up*.303f,{.441f,.027f,.579f},white);
            box(a-up*.306f+V{0,.021f,0},{.346f,.019f,.46f},binders[j%5]);
            box(a+up*.018f,{.047f,.057f,.138f},wood);
        }
    }
    if(old){
        for(float x:{-9.42f,-5.26f,3.55f,7.77f}){
            for(float s:{-1.f,1.f}){
                V c{x,s*5.394f,0};
                bar(c,c+up*2.96f,.146f,0xc0a480,10);
                box(c+up*.238f,{.51f,.51f,.476f},0xa29179);
                for(int k=0;k<4;k++)box(c+up*(2.747f+.1f*k),{.32f+.061f*k,.32f+.061f*k,.095f},0xd6c6a9);
                obstacle(c.x,c.y,.43f,.43f);
                V light=c+up*2.367f;
                bar(light,light+up*.39f,.128f,0xffe6a3,10);
                bar(light-up*.036f,light,.183f,0xa47631);
                bar(light+up*.39f,light+up*.427f,.187f,0x6a4621);
            }
        }
        for(float s:{-1.f,1.f}){
            V p{2.25f,s*3.47f,.03f};
            box(p+up*.474f,{.69f,.67f,.941f},0x815230);
            box(p+up*.991f,{.87f,.82f,.127f},0xdeb17d);
            V globe=p+up*1.611f;
            crown(globe,{.526f,.526f,.526f},0x3b98be,18);
            for(int i=0;i<26;i++){
                V axis=(dir(i*2.372f)+up*sinf(i*2.264f)).unit();
                crown(globe+axis*.476f,{.117f,.124f,.11f},i%2?0x6f9344:0x8eab56,6);
            }
            for(int j=0;j<36;j++){
                auto point=[&](int k){float a=tau*k/36;return globe+V{0,.594f*cosf(a),.594f*sinf(a)};};
                bar(point(j),point(j+1),.027f,gold);
            }
            obstacle(p.x,p.y,.88f,.89f);
        }
        for(int i=0;i<45;i++)for(float s:{-1.f,1.f}){
            V q{-10.72f+.498f*i,s*1.156f,.061f};
            ring(q,.121f,.121f,.032f,0xe3b775,4);
        }
    }
}
void roomDetail(){
    for(int i=1;i<=6;i++){
        at({60.f*i,0,-36});
        if(i==1||i==6)hallProps(i==6);
        else if(i==2)gymProps();
        else learningProps(i);
    }
    at();
}
