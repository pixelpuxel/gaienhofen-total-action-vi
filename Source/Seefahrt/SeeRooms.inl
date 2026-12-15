// Each room has a closed shell below the outdoor terrain. Local coordinates
// let both renderers use a single static mesh with no loading on entry.
std::vector<Block> props;
void obstacle(float x,float y,float w,float h){
    props.push_back({world({x,y,0}),w*.5f,h*.5f});
}
void table(float x,float y,float w,float d,Color top){
    box({x,y,.776f},{w,d,.075f},top);
    box({x,y,.712f},{w-.13f,d-.13f,.069f},0x736855);
    for(float a:{-1.f,1.f})for(float b:{-1.f,1.f}){
        V leg{x+a*(.5f*w-.081f),y+b*(.5f*d-.081f),.034f};
        bar(leg,leg+up*.68f,.033f,0x70747a);
    }
    bed(x+.06f,y,.97f*w,d,.025f,0x937961);
}
void chair(float x,float y,float facing,Color c){
    box({x,y,.442f},{.48f,.49f,.07f},c);
    box({x-.232f*facing,y,.772f},{.042f,.49f,.277f},c);
    for(float a:{-1.f,1.f})for(float k:{-1.f,1.f}){
        V leg{x+a*.201f,y+k*.207f,.03f};
        bar(leg,leg+up*(a==facing?.407f:.802f),.021f,0x484742,4);
    }
}
void roomBase(int id,float half,float width,float height,Color wallColor,Color floorColor){
    at({60.f*id,0,-36});
    box({0,0,-.093f},{half*2,width*2,.18f},floorColor);
    for(int i=0;i<int(2*width/.29f);i++){
        float y=i*.29f-width+.145f;
        for(int k=0;k<6;k++){
            float x=-half+half*(k+.5f)/3;
            bed(x,y,.333f*half-.008f,.284f,.004f,tint(floorColor,.94f+.12f*rnd()));
        }
    }
    box({0,0,height+.134f},{half*2+.2f,width*2+.3f,.28f},0xe7daca);
    for(float s:{-1.f,1.f}){
        box({s*(half+.092f),0,height*.5f},{.17f,width*2+.38f,height+.21f},wallColor);
        box({0,s*(width+.092f),height*.5f},{half*2+.25f,.17f,height+.21f},wallColor);
        box({0,s*(width-.04f),.117f},{half*2,.085f,.234f},0x644934);
    }
    for(float x=-half+1.5f;x<half-1;x+=3){
        float h=height*.64f;
        box({x,-width+.036f,height*.5f},{2.69f,.124f,h},0xf7edd3);
        for(float t:{-.594f,.594f}){
            float base=height*.18f;
            box({x+t,-width+.109f,base+h*.52f},{1.125f,.05f,h*.943f},0xbfe5fa);
            box({x+t,-width+.139f,base+h*.238f},{1.125f,.027f,h*.36f},0x8dbabd);
            box({x+t,-width+.164f,base+h*.167f},{1.125f,.028f,h*.182f},0x409cb2);
            box({x+t,-width+.19f,base+h*.115f},{1.125f,.025f,h*.109f},0x78a147);
            box({x+t,-width+.218f,base+h*.637f},{1.166f,.047f,.077f},0xfff9df);
        }
        box({x,-width+.166f,height*.18f},{2.89f,.37f,.082f},0xf3edda);
        // Long, slanted patches of sunlight across the parquet.
        V a{x-1.11f,-width+.16f,.013f},b=a+V{2.27f,0,0},r0{2.5f,4.16f,0};
        quad(a,b,b+r0,a+r0,tint(floorColor,1.22f),1);
        quad(a+V{1.07f,0,.001f},a+V{1.16f,0,.001f},a+r0+V{1.16f,0,.001f},a+r0+V{1.07f,0,.001f},floorColor,1);
    }
    for(float y:{-1.f,1.f}){
        box({-half+.072f,y*.68f,1.45f},{.17f,1.29f,2.90f},0x805034);
        box({-half+.165f,y*.68f,1.942f},{.029f,.935f,1.29f},0x72adbc);
        box({-half+.207f,y*.185f,1.13f},{.048f,.072f,.339f},0xdaaa50);
    }
    box({-half+.145f,0,3.151f},{.15f,1.44f,.314f},0x108563);
    box({-half+.239f,0,3.152f},{.073f,.663f,.05f},white);
    for(float x=-half+2;x<half;x+=3.7f){
        box({x,0,height-.15f},{.19f,width*2,.3f},id==1||id==6?0x795335:0xcec4af);
        for(float y:{-.51f*width,.51f*width}){
            bar({x,y,height-.25f},{x,y,height-.741f},.018f,ink);
            bar({x,y,height-.76f},{x,y,height-1.23f},.137f,0xfffcdd,10);
            oval({x,y,height-1.24f},.15f,.15f,0xfffbe0);
        }
    }
}
void auditorium(int id){
    bool evening=id==6;
    roomBase(id,14.4f,8.5f,7.3f,evening?0x4c3b64:0xb97844,evening?0x76504b:0xc89965);
    for(int i=0;i<34;i++){
        box({0,8.462f,.097f+i*.205f},{28.72f,.097f,.192f},tint(evening?0x4d384b:0x9f6138,.88f+.22f*rnd()));
        if(evening)box({0,-8.21f,.1f+i*.21f},{28.72f,.082f,.218f},0x182043);
    }
    box({12.22f,0,.368f},{4.32f,16.9f,.736f},0x4c2b21);
    box({12.22f,0,.779f},{4.37f,16.9f,.086f},0xb47c4c);
    obstacle(12.1f,0,4.48f,17);
    for(int i=0;i<4;i++)box({9.12f+.247f*i,0,.09f*(i+1)},{.284f,3.87f,.18f*(i+1)},0x875332);
    for(float s:{-1.f,1.f}){
        for(int j=0;j<20;j++){
            float y=s*(4.21f+.212f*j);
            bar({10.88f+.115f*cosf(j*2.7f),y,.79f},{10.88f,y,6.83f},.18f,j%2?0x131940:0x213981,8);
        }
        for(float x:{9.56f,10.44f})box({x,s*5.96f,1.335f},{.762f,.943f,1.256f},0x171c2a);
        for(float z:{1.125f,1.622f})bar({9.16f,s*5.96f,z},{9.14f,s*5.96f,z},.188f,0x394252,15);
    }
    box({12.18f,0,3.74f},{.219f,8.68f,5.23f},ink);
    box({12.057f,0,3.74f},{.045f,8.31f,4.89f},evening?0x1d2952:0xe9e3ce);
    bar({10,-8,6.48f},{10,8,6.48f},.083f,ink);
    for(int i=-5;i<=5;i++){
        V q{10,i*1.35f,6.27f};
        bar(q,q-up*.344f,.155f,ink);
        bar(q-up*.347f,q-up*.38f,.151f,i%2?0x67d9ff:0xffac72);
    }
    for(float s:{-1.f,1.f}){
        if(!evening){
            for(float x=-9;x<8;x+=3.58f)for(int j=0;j<2;j++){
                float y=s*(2.61f+j*3.13f);
                if(s>0&&j==1&&x<1)continue;
                table(x,y,1.38f,2.31f,0xf5ddb7);
                obstacle(x,y,2.72f,2.41f);
                for(float a:{-1.f,1.f})for(float d:{-.72f,0.f,.72f}){
                    chair(x+a*1.035f,y+d,-a,0x98633e);
                    V plate{x+a*.363f,y+d,.825f};
                    oval(plate,.218f,.218f,white);
                    oval(plate+up*.007f,.148f,.139f,d==0?0x64aa40:0xdc7835);
                    bar(plate+V{0,.23f,0},plate+V{0,.23f,.16f},.049f,0x64b5bf);
                }
                bar({x,y,.83f},{x,y,1.19f},.067f,teal);
                crown({x,y,1.244f},{.17f,.17f,.19f},0xe94256);
            }
        }else{
            for(int j=0;j<10;j++){
                float x=-8.88f+j*1.61f;
                obstacle(x,s*4.354f,.79f,5.87f);
                for(int k=0;k<8;k++){
                    float y=s*(1.81f+k*.736f);chair(x,y,1,0x9d3547);
                    if((j+3*k)%7==0)continue;
                    Color jacket[]={0x266da3,0xad4c51,0xc48330,0x1e495c,0x4b9488,0x75478a};
                    tube({x,y,.48f},{x+.048f,y,1.05f},.174f,.213f,jacket[(k+j*3)%6]);
                    crown({x+.066f,y,1.23f},{.129f,.126f,.164f},0xc18665);
                    crown({x+.018f,y,1.29f},{.154f,.137f,.137f},(k+j)%4?0x362333:0xb57740);
                }
            }
            bed(0,0,27,2.42f,.04f,0x9a233d);
            for(float x=-12;x<9;x+=1.36f)oval({x,s*1.08f,.055f},.053f,.053f,gold);
        }
    }
    if(!evening){
        box({-3,6.842f,.578f},{11,1.35f,1.152f},0x793f2c);obstacle(-3,6.842f,11,1.35f);
        box({-3,6.842f,1.154f},{11.2f,1.47f,.111f},0xe4d5c6);
        for(int k=0;k<12;k++){
            V p{-8+k*.89f,6.63f,1.231f};
            box(p,{.78f,.81f,.089f},0xa7babd);oval(p+up*.053f,.34f,.33f,k%2?0x829c2d:0xf49139);
            bar(p+V{0,.51f,0},p+V{0,.51f,.713f},.028f,ink);
        }
        box({-3,6.752f,1.96f},{11.2f,.96f,.083f},0x56493f);
    }
    origin.y-=.91f;
    table(-1.945f,0,.867f,.82f,0x463d3c);
    obstacle(-1.945f,0,.89f,.91f);
    box({-1.94f,0,.984f},{.582f,.477f,.341f},ink);
    bar({-1.649f,0,.978f},{-1.519f,0,.978f},.112f,0x4ac6df);
    for(float x:{-2.117f,-1.815f})bar({x,-.06f,1.306f},{x,.06f,1.306f},.151f,0x6d7f91,20);
    origin.y+=.91f;
}
void gymnasium(){
    roomBase(2,14.4f,8.5f,8.1f,0xdbbc80,0xd4a15f);
    for(int i=0;i<32;i++){
        float z=.117f+.245f*i;
        box({14.375f,0,z},{.071f,17,.018f},0x9b7a56);
        for(float y=-8.4f+.28f*(i%2);y<8.5f;y+=.56f)
            box({14.348f,y,z+.118f},{.025f,.016f,.221f},0xa48a69);
    }
    for(int i=0;i<17;i++)for(float s:{-1.f,1.f}){
        box({0,s*8.227f,i*.124f+.063f},{28.6f,.093f,.116f},i%2?0x985434:0xab6942);
    }
    for(float side:{-1.f,1.f}){
        bed(0,side*7.45f,26,.091f,.035f,white);
        bed(side*13,0,.091f,14.95f,.035f,white);
        bed(side*10.36f,0,5.21f,4.87f,.027f,0x346995);
        ring({side*7.76f,0,.042f},1.82f,1.82f,.089f,white);
        ring({side*11.74f,0,.045f},6.86f,6.86f,.093f,0xac3524,48,side>0?pi*.5f:-pi*.5f,pi);
        for(float s:{-1.f,1.f}){
            bed(side*10.36f,s*2.412f,5.21f,.081f,.041f,white);
            mHoopSupport(side,s);
        }
        box({side*12.28f,0,3.55f},{.157f,2.4f,1.65f},ink);
        box({side*12.19f,0,3.55f},{.039f,2.27f,1.53f},white);
        for(float s:{-1.f,1.f}){
            box({side*12.148f,s*.357f,3.371f},{.024f,.051f,.501f},ink);
            box({side*12.148f,0,3.371f+s*.251f},{.024f,.753f,.052f},ink);
        }
        box({side*12.f,0,3.05f},{.42f,.103f,.085f},red);
        V h{side*11.71f,0,3.05f};
        for(int i=0;i<24;i++){
            V q=dir(i*tau/24),e=dir((i+1)*tau/24);
            bar(h+q*.308f,h+e*.308f,.029f,red,6);
            bar(h+q*.295f,h+e*.173f-up*.443f,.008f,white,4);
            bar(h+q*.295f,h+dir((i-2)*tau/24)*.173f-up*.443f,.008f,white,4);
        }
    }
    bed(0,0,.099f,14.94f,.039f,white);ring({0,0,.041f},1.93f,1.93f,.098f,white);
    for(int k=0;k<8;k++){
        float x=-11.2f+1.53f*k;
        for(float s:{-1.f,1.f})box({x+s*.664f,8,2.16f},{.077f,.229f,4.3f},0x914726);
        for(float z=.32f;z<4.2f;z+=.292f)bar({x-.651f,7.98f,z},{x+.651f,7.98f,z},.03f,0xe29d5e);
    }
    for(int i=0;i<6;i++)box({6,7.37f,.104f+i*.192f},{4.14f,1.45f,.17f},i%2?0x2965ae:0x233d87);
    obstacle(6,7.37f,4.14f,1.45f);
}
void mHoopSupport(float side,float s){
    bar({side*14.25f,s*.68f,4.7f},{side*12.28f,s*.68f,3.41f},.057f,ink);
}
void picture(float x,float y,float z,float scale){
    box({x,y,z},{.191f,scale*1.6f,scale},0x986039);
    box({x-.106f,y,z},{.036f,scale*1.49f,.93f*scale},0x87ccdd);
    box({x-.129f,y,z-.243f*scale},{.034f,scale*1.49f,.43f*scale},0x2d819a);
    for(int j=0;j<6;j++){
        float a=y+scale*(j*.219f-.744f);
        face({x-.151f,a,z},{x-.151f,a+.31f*scale,z},{x-.151f,a+.15f*scale,z+(.133f+.15f*rnd())*scale},j%2?0x437a50:0x69a043);
    }
    bar({x-.176f,y+.43f*scale,z+.256f*scale},{x-.204f,y+.43f*scale,z+.256f*scale},.128f*scale,0xffcf61,22);
}
void classrooms(int id){
    bool old=id==5,art=id==4;
    roomBase(id,12.41f,7.45f,old?5.7f:4.29f,old?0xeed6aa:0xf8f2de,old?0xae7447:art?0xd5b18a:0xc2bdb2);
    if(old){
        for(float x=-11.8f;x<12;x+=2.4f){
            box({x,0,5.41f},{.278f,15,.42f},0x613d2b);
            for(float s:{-1.f,1.f})bar({x,s*7.39f,3.84f},{x,s*5.87f,5.44f},.109f,0x875732);
        }
        for(float s:{-1.f,1.f}){
            box({0,4.77f*s,2.36f},{.66f,5.46f,4.76f},0xc5ac87);
            obstacle(0,4.77f*s,.68f,5.46f);
            for(int j=0;j<9;j++)box({0,2.019f*s,.164f+.342f*j},{.76f,.289f,.336f},j%2?0xd9c7aa:0xe9d6bb);
            for(int i=0;i<13;i++){
                float a=i*pi/26;
                V q{0,s*2*cosf(a),2.95f+1.8f*sinf(a)};
                V t{0,s*2*cosf(a+pi/26),2.95f+1.8f*sinf(a+pi/26)};
                bar(q,t,.19f,0xc3a88a,8);
                quad(q,t,{0,t.y,5.63f},{0,q.y,5.63f},0xcdb993);
            }
        }
        picture(12.15f,0,2.67f,3.48f);
        bed(0,0,23,2.93f,.041f,0x8c3441);
        for(float s:{-1.f,1.f})bed(0,1.311f*s,22.94f,.061f,.044f,gold);
        for(float x:{-4.f,5.f}){
            V mount{x,0,4.38f};bar(mount,mount+up*1.01f,.032f,wood);
            for(int j=0;j<10;j++){
                V spoke=mount+dir(j*tau/10)*.86f-up*.48f;
                bar(mount,spoke,.021f,0xb87e38);
                bar(spoke,spoke+up*.21f,.046f,white);
                crown(spoke+up*.233f,{.059f,.059f,.112f},gold);
            }
        }
    }else if(!art){
        for(float s:{-1.f,1.f}){
            float y=s*3.43f;
            for(float x:{-7.33f,0.f,7.33f}){
                box({x,y,.533f},{5.97f,.19f,1.066f},white);
                box({x,y,3.699f},{6.34f,.19f,1.217f},white);
                obstacle(x,y,5.98f,.19f);
                for(float a:{-2.95f,0.f,2.95f})box({x+a,y,2.01f},{.119f,.22f,2.125f},0xbcbeb2);
                table(x,y*1.623f,2.9f,1.41f,white);
                obstacle(x,y*1.623f,3.96f,1.46f);
                for(float a:{-1.f,1.f})chair(x+a*1.89f,y*1.623f,-a,0x6da49b);
            }
        }
        for(float y:{-1.6f,1.6f})box({12.22f,y,1.619f},{.164f,1.51f,3.24f},0x1d5260);
        box({12.19f,0,1.47f},{.192f,2.19f,2.94f},0x5298a2);
        for(float y:{-1.f,1.f})box({12.076f,y*.521f,1.881f},{.041f,.897f,1.532f},0x94cbd6);
        for(int k=0;k<3;k++)box({12.04f,k*.43f-.43f,3.21f},{.101f,.36f,.336f},k==0?0x279cef:k==1?gold:0x36b985);
    }else{
        picture(12.19f,0,2.32f,2.37f);
        for(int k=0;k<3;k++){
            float y=k*4.f-4,x=k==1?8.7f:4.7f;
            Color paint[]={0x168ef2,0xffbe24,0x15bb84};
            for(float s:{-1.f,1.f})bar({x-.28f,y+s*.676f,.03f},{x+.14f,y,2.39f},.045f,wood);
            bar({x+.7f,y,0},{x+.14f,y,2.39f},.043f,wood);
            box({x,y,1.564f},{.149f,1.63f,1.54f},white);
            box({x-.081f,y,1.564f},{.035f,1.46f,1.37f},paint[k]);
            for(int i=0;i<7;i++)bar({x-.108f,y-.48f+i*.16f,1.518f},{x-.113f,y-.48f+i*.16f,1.518f+.477f*sinf(i*.63f)},.055f,white);
            obstacle(x,y,1.34f,1.73f);
        }
        for(float x:{-7.f,-2.f})for(float y:{-4.1f,4.1f}){
            table(x,y,2.39f,3.26f,0xd0a76d);obstacle(x,y,3.46f,3.55f);
            for(int j=0;j<10;j++){
                float a=x+.8f*sinf(j*3.65f),b=y+1.35f*cosf(j*1.66f);
                V q{a,b,.823f};bar(q,q+up*.152f,.095f,j%2?red:teal,9);
                for(int l=0;l<4;l++)bar(q,q+up*.383f+dir(l*1.7f)*.077f,.012f,wood);
            }
        }
    }
    if(!art){
        for(float x:{-2.8f,8.62f}){
            float y=old?1.86f:1.75f;
            table(x,y,1.84f,1.36f,old?0x704126:white);obstacle(x,y,1.84f,1.36f);
            box({x,y,.84f},{.719f,.461f,.04f},white);
            if(old)for(float t:{-1.f,1.f})box({x+t*.17f,y,.868f},{.297f,.385f,.02f},0xbd8864);
            else for(int i=0;i<3;i++)box({x+(i-1)*.178f,y,.878f},{.148f,.337f,.039f},i==0?0x279cef:i==1?gold:0x36b985);
        }
    }
    for(int j=0;j<6;j++){
        float x=-10.f+j*3.78f,y=old?6.86f:6.96f;
        box({x,y,1.611f},{3.47f,.591f,3.213f},old?0x5e3a23:0x527276);obstacle(x,y,3.47f,.59f);
        for(int k=0;k<6;k++){
            float h=.16f+k*.49f;
            box({x,y-.25f,h},{3.45f,.348f,.056f},old?wood:bone);
            for(int i=0;i<21;i++){
                float v=.21f+.212f*rnd();
                Color colors[]={0xa45134,0xbc8a44,0x457a7b,0x314565,0xd9cfaf,0x87262d};
                box({x-1.54f+i*.15f,y-.331f,h+.034f+.5f*v},{.136f,.196f,v},colors[int(rnd()*6)]);
            }
        }
    }
}
void interiors(){
    auditorium(1);gymnasium();classrooms(3);classrooms(4);classrooms(5);auditorium(6);at();
}
