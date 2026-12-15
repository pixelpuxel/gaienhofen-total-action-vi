// Original monoline lettering. The same paths are used for both renderers.
void titleGlyph(char ch,float x,float y,float h,Color color){
    const char* path="";
    switch(ch){
        case 'G':path="72601001071868777444";break;
        case 'T':path="0070 3038";break;
        case 'A':path="080220507278 0565";break;
        case '6':path="70100107186877756404";break;
        case 'I':path="1018";break;
        case 'E':path="70000878 0464";break;
        case 'N':path="08007870";break;
        case 'H':path="0008 7078 0474";break;
        case 'O':path="106071776818070110";break;
        case 'F':path="080070 0464";break;
        case 'L':path="000878";break;
        case 'C':path="7260100107186876";break;
        case 'V':path="003870";break;
        default:return;
    }
    V prev{};bool pen=false;
    for(const char* c=path;*c;){
        if(*c==' '){pen=false;c++;continue;}
        float a=float(*c++-'0')/8.f,b=float(*c++-'0')/8.f;
        V pt{x+h*(a*.88f+.16f*(1-b)),y+h*b,0};
        if(pen)line(prev.x,prev.y,pt.x,pt.y,h*.208f,color);
        pen=true;prev=pt;
    }
}
void intro(const Scene& g,float W,float H){
    const float t=g.introTime,ox=(W-1280)*.5f,oy=(H-720)*.5f;
    const Color sun=0xffc239,snow=0xfff9e4,deep=0x071932,mint=0x27edce;
    auto ease=[](float p){p=clamp(p,0,1);return p*p*(3-2*p);};
    auto blend=[](float a,float b,float p){return a+(b-a)*p;};
    float start=ease(t/.45f),expand=ease((t-1.42f)/.72f),exitMove=ease((t-5.3f)/.5f);
    float base=ox-985.f*exitMove;
    rect(0,0,W,H,deep,(.48f-.35f*expand)*start*(1-exitMove));
    float edge=base+724-930*(1-expand);
    if(edge>0){
        rect(0,0,edge,H,deep,.93f);
        for(int i=0;i<30;i++)rect(edge+i*4,0,4,H,deep,.92f*(1-i/30.f));
    }
    if(expand>.95f){
        rect(base+78,oy+94,36,5,mint);
        label(base+130,oy+84,15,mint,"B O D E N S E E      /      S C H L O S S   G A I E N H O F E N");
    }
    const char* words[]={"GAIENHOFEN","TOTAL","ACTION","6"};
    const float X[]={79,79,79,610},Y[]={166,265,388,284},size[]={59,84,84,157};
    for(int i=0;i<4;i++){
        float f=clamp((t-.12f-.195f*i)/.52f,0,1);
        if(f<=0)continue;
        float slide=(1-f)*(1-f)*(1-f)-.09f*sinf(pi*f);
        float x=base+blend(273+188*i,X[i],expand)+(i%2?-1:1)*1400*slide;
        float y=oy+blend(278,Y[i],expand);
        float h=blend(143,size[i],expand);
        float reveal=ease((t-1.88f-.10f*i)/.72f);
        for(int pass=0;pass<2;pass++){
            float pos=x;
            for(int j=0;words[i][j];j++){
                char ch=words[i][j];
                float k=j==0?1:ease((reveal*1.6f-j*.065f)/.93f);
                if(k>.015f){
                    float shift=pass?0:h*.073f;
                    titleGlyph(ch,pos+shift,y+shift+h*(1-k)*.5f,h*k,pass?(j==0?(i==3?sun:mint):snow):0x031124);
                }
                pos+=h*(ch=='I'?.46f:1.04f);
            }
        }
        if(i==3&&expand>.96f){
            for(int j=0;j<3;j++)line(x-66+j*14,y+60+j*18,x-7+j*3,y+60+j*18,7,sun);
        }
    }
    if(t>2.65f){
        float shift=240.f*(1-ease((t-2.65f)/.48f));
        label(base+78-shift,oy+551,17,mint,"AUFTRAG  01    /    SEEPOST");
        label(base+78-shift,oy+582,23,snow,"Der letzte Brief muss zur Regatta.");
        rect(base+79,oy+638,425,4,0x34506b);
        rect(base+79,oy+638,425*ease((t-2.65f)/2.65f),4,sun);
    }
    if(t>.42f&&t<5.4f){
        panel(W-274,H-69,247,40);
        label(W-254,H-59,15,snow,"LEERTASTE    Direkt starten");
    }
}
