#pragma once
#include "SeeGame.h"
namespace see {
struct Overlay {
    virtual ~Overlay()=default;
    virtual void rect(float x,float y,float w,float h,Color c,float opacity=1)=0;
    virtual void label(float x,float y,float size,Color c,const std::string& str)=0;
    virtual void line(float x,float y,float a,float b,float w,Color c)=0;
    void dot(float x,float y,float r,Color c){
        for(int i=-int(r);i<=int(r);i++){
            float w=sqrtf(r*r-i*i);rect(x-w,y+i,2*w,1.1f,c);
        }
    }
    void panel(float x,float y,float w,float h){rect(x,y,w,h,0x0d1d2b,.91f);}
    static std::string number(int n){return std::to_string(n);}
    static std::string timer(float seconds){
        char b[48];snprintf(b,sizeof(b),"%02d:%02d.%01d",int(seconds)/60,int(seconds)%60,int(seconds*10)%10);
        return b;
    }
    #include "SeeIntro.inl"
    void hud(const Scene& g,float W,float H,bool paused){
        if(g.opening()&&!paused){intro(g,W,H);return;}
        const int s=g.stage,mode=g.mode;
        V p=g.pos(),q=g.goal();
        int n=0;for(int i=0;i<8;i++)if(g.stamps&(1<<i))n++;
        const Color paper=0xfff9e9,blue=0x9ac4d2;
        bool finished=s==Scene::total;
        bool cinema=finished&&g.room==Premiere&&g.showTime<16&&!g.aerial&&!paused;
        int reels=(s>=6)+(s>=15)+(s>=22)+(s>=33)+(s>=38)+(s>=49)+(s>=57);
        if(cinema){
            rect(0,0,W,48,ink);rect(0,H-80,W,80,ink);
            label(41,15,15,teal,"SCHLOSS GAIENHOFEN    /    PREMIERE IM ALBRECHT-DÜRER-SAAL");
            label(W-225,15,15,paper,"LEERTASTE    Weiter");
            const char* sceneNames[]={"01    Der Korbwurf","02    Die Farben des Sees","03    Das Schloss","04    Kreidesprünge","05    Über den Dächern","06    Die Staffel","07    Segeln am See"};
            int clip=g.showTime<2.57f?0:g.showTime<4.5f?1:g.showTime<7?2:g.showTime<9?3:g.showTime<11?4:g.showTime<13?5:6;
            label(42,H-60,26,paper,sceneNames[clip]);
            label(W-337,H-52,16,gold,"7 / 7 Szenen      "+timer(g.clock));
            return;
        }
        std::string title=finished?"Premiere geschafft!":g.cue().title;
        std::string tip=finished?"Bestzeit  "+timer(g.best)+"    N   Neue Runde":g.cue().instruction;
        if(!g.aerial){
        panel(28,26,447,111);rect(28,26,5,111,gold);
        label(49,39,13,teal,"LICHT AN!     /     SCHULFILM     ·     H   HILFE");
        label(48,61,25,paper,title);label(49,100,16,paper,tip);
        if(g.tower){
            panel(28,144,297,41);
            label(43,155,15,gold,"TURM     "+number(int(g.ascent*150))+" / 150     ·     "+number(int(g.ascent*22))+" m");
            rect(29,183,295*g.ascent,3,teal);
        }else if(s<Scene::total){
            panel(28,144,127,33);label(48,151,16,gold,number(int(flat(p,q)))+" m");
            float a=atan2f(q.y-p.y,q.x-p.x)-g.cam;
            V d{ sinf(a),-cosf(a),0},right=up.cross(d),o{129,160,0},b=o+d*9;
            for(float i:{-1.f,1.f}){
                V c=o-d*6+right*(i*7);
                line(c.x,c.y,b.x,b.y,3,gold);
            }
        }
        panel(W-204,26,176,83);
        label(W-183,38,25,paper,timer(g.clock));
        label(W-183,76,15,gold,"SZENEN    "+number(reels)+" / 7");
        if(!g.room){panel(W-204,115,176,32);label(W-183,122,14,teal,"TALER     "+number(n)+" / 8");}
        float x=28,y=H-220;
        panel(x,y,192,192);
        if(g.room){
            auto point=[&](V t){V d=t-Scene::center(g.room);return V{x+96+d.y*8.6f,y+96-d.x*5.98f};};
            float r0=Scene::halfWidth(g.room)*8.6f,r1=Scene::halfLength(g.room)*5.98f;
            rect(x+96-r0,y+96-r1,r0*2,r1*2,0x334a59);
            for(auto& prop:g.map.props)if(fabsf(prop.p.x-Scene::center(g.room).x)<16){
                V a=point(prop.p);
                rect(a.x-prop.y*8.6f,a.y-prop.x*5.98f,prop.y*17.2f,prop.x*11.96f,0x768486);
            }
            V a=point(g.hero),t=point(q);
            V h=a+V{sinf(g.cam),-cosf(g.cam)}*12;
            dot(t.x,t.y,6,gold);line(a.x,a.y,h.x,h.y,3,white);dot(a.x,a.y,4,teal);
            if(g.room==Gym)dot(x+96,y+26,3,red);
        }else{
        auto map=[&](V t){return V{x+96+(t.x+7)*.49f,y+100+(t.y+18)*.49f,0};};
        V shore=map({0,49,0});
        rect(x+7,shore.y,178,y+185-shore.y,0x17627b);
        auto path=[&](V a,V b,Color c,float width){V u=map(a),v=map(b);line(u.x,u.y,v.x,v.y,width,c);};
        for(float xx:{-128.f,108.f})path({xx,-160,0},{xx,35,0},blue,3);
        path({-128,-160,0},{108,-160,0},blue,3);
        path({-128,8,0},{4,8,0},blue,1.6f);
        path({4,8,0},{36,35,0},blue,1.6f);
        path({36,35,0},{108,35,0},blue,1.6f);
        path({10,-6,0},{42,-6,0},paper,2);path({47,-6,0},{47,35,0},paper,1);
        path({-16,-85,0},{-16,-40,0},blue,1);path({-16,-40,0},{35,-40,0},blue,1);
        path({35,-158,0},{35,-40,0},blue,1);
        for(float xx:{-83.f,81.f,104.f})path({xx,48,0},{xx,75,0},paper,2);
        for(auto& b:g.map.walls)if(b.x>1&&fabsf(b.p.x)<130&&b.p.y>-160){
            V t=map(b.p);rect(t.x-.47f*b.x,t.y-.47f*b.y,.94f*b.x,.94f*b.y,0x566d74);
        }
        V track=map({-54,27,0});rect(track.x-24,track.y-7,48,14,0xc96b55);
        rect(track.x-21,track.y-5,42,10,0x638d76);
        for(int i=0;i<8;i++)if(!(g.stamps&(1<<i))){
            V t=map(g.coins[i]);dot(t.x,t.y,2,gold);
        }
        for(V v:{g.car.p,g.boat.p,g.dinghy.p}){V t=map(v);rect(t.x-3,t.y-3,6,6,0xff653b);}
        if(s<Scene::total){V t=map(q);dot(t.x,t.y,7,ink);dot(t.x,t.y,5,gold);}
        V a=map(p);a.y=std::min(a.y,y+181);
        V h=a+dir(g.cam)*12;line(a.x,a.y,h.x,h.y,3,paper);dot(a.x,a.y,5,ink);dot(a.x,a.y,3,teal);
        }
        if(mode){
            panel(W-193,H-111,165,83);
            label(W-174,H-100,13,teal,mode==1?"SPORTWAGEN":g.sailing()?"SEGEL-AG":"MOTORBOOT");
            label(W-174,H-77,29,paper,number(int(fabsf(mode==1?g.car.speed:g.sailing()?g.dinghy.speed:g.boat.speed)*3.6f))+" km/h");
        }
        std::string hint;
        if(!finished&&g.cue().action==Sprint){
            panel(W-204,155,176,39);label(W-183,164,16,gold,"STAFFEL   "+timer(g.lap));
        }else if(!finished&&g.lap>0&&s<52){
            panel(W-204,155,176,39);label(W-183,164,15,teal,"ZIEL     "+timer(g.lap));
        }
        if(g.sailing()){
            panel(W-204,155,176,58);
            label(W-183,173,16,teal,"WIND");
            V windDir=dir(g.wind()-g.cam-pi*.5f);
            V o{W-86,184},h=o+windDir*20;
            line(o.x,o.y,h.x,h.y,3,white);
            for(float sign:{-1.f,1.f}){
                V head=h-windDir*8+up.cross(windDir)*sign*6;
                line(h.x,h.y,head.x,head.y,3,white);
            }
            if(g.atSlip()&&(finished||g.cue().action==Moor))hint="E   Jolle am Steg festmachen";
        }
        if(finished&&g.near()==1)hint=mode?"E   Aussteigen":"E   Einsteigen";
        if(finished&&g.near()==2){
            hint="E   Boot fahren";
            if(mode)hint=g.onPier(p,4.1f)?"E   Anlegen":"Zum Aussteigen an den Steg";
        }
        if(g.reach()&&g.cue().action!=Walk){
            if(g.cue().action==Shoot||g.cue().action==Develop){
                float l=W/2-174,bottom=H-129;
                panel(l-12,bottom-41,372,89);
                label(l+11,bottom-31,16,paper,g.notice<0?"Noch einmal! E im grünen Feld":g.shot>=0?"Der Ball fliegt ...":"E   Drücken, wenn der Punkt grün ist");
                rect(l,bottom,348,14,0x9a4935);
                rect(l+110,bottom,128,14,0x159755);
                dot(l+348*g.meter(),bottom+7,10,g.greenZone()?teal:white);
            }else hint=g.cue().action==Door?"E   Tür öffnen":g.cue().action==Show?"E   Licht an!":g.cue().action==Filter?"E   Folie wählen":"E   Untersuchen";
        }
        if(g.reach()&&g.cue().action==Hop)hint="LEER   Spring ins Kreidefeld";
        if(g.reach()&&g.cue().action==Sprint)hint="UMSCHALT   Sprinten";
        if(g.reach()&&g.cue().action==SailStart)hint="E   In die Jolle steigen";
        if(g.reach()&&g.cue().action==Climb)hint="E   Zur Wendeltreppe";
        if(g.tower)hint=g.ascent<.999f?"W   Hinauf     S   Hinunter":s==37?"E   Panorama aufnehmen":"A / D   Rundblick     E   Zurück";
        if(finished&&!g.room&&!mode&&!g.tower){
            if(flat(p,{74,-107})<1.78f)hint="E   Zum Turm";
            if(flat(p,{-83,66})<2.32f)hint="E   Segeln";
        }
        if(finished&&g.room==Premiere)hint=flat(g.local(),{8,0})<1.8f?"E   Film wiederholen":"Zum Saalausgang oder N für Neustart";
        if(finished&&!g.room&&flat(p,Scene::doors[Premiere])<1.84f)hint="E   Zur Premiere";
        if(!hint.empty()){
            panel(W/2-169,H-130,338,42);label(W/2-152,H-120,16,gold,hint);
        }
        panel(W/2-286,H-66,572,38);
        label(W/2-271,H-56,14,paper,g.tower?"W   Hoch     S   Runter     A / D   Umschauen     E   Aktion":g.sailing()?"W   Segel anziehen     A / D   Steuern     LEER   Bremsen     R   Steg":mode?"WASD   Fahren     LEER   Bremsen     C   Kamera     R   Zurück     P   Pause":"WASD   Laufen     SHIFT   Sprint     LEER   Springen     E   Aktion     P   Pause");
        }
        if(g.aerial){
            static const char* names[]={"Campus am See","Schlossbrücke","Boulderwand","Sportplatz","Schlossportal","Lageplan","Melanchthonkirche","Albrecht-Dürer-Saal"};
            if(g.photo==5){
                static constexpr V markers[]={{-33,-112,11},{9,-128,8},{-36,-58,11},{61,-91,14},{61,-61,8},
                    {-46,-9,9},{-106,-8,8},{-54,27,0},{23,6,0},{63,0,23},{87,16,11},{-83,55,0}};
                static const char* text[]={"Mittelstufe","Unterstufe","Naturwissenschaften","Melanchthonkirche","Musik",
                    "Albrecht-Dürer-Saal","Sporthalle","Sportplatz","Beachvolleyball","Schloss","Lern- und Medienhaus","Wassersport"};
                V forward=(g.aim-g.eye).unit(),side=up.cross(forward).unit(),vertical=forward.cross(side);
                float y=H/2-216;
                panel(18,y,219,430);label(33,y+15,14,teal,"SCHLOSS GAIENHOFEN");
                for(int i=0;i<12;i++){
                    float a=y+60+30.5f*i;
                    label(34,a-9,14,gold,number(i+1));
                    label(63,a-9,14,paper,text[i]);
                    V markerOffset=markers[i]-g.eye;
                    float k=W*.595f/markerOffset.dot(forward);
                    float px=W*.5f+markerOffset.dot(side)*k,py=H*.5f-markerOffset.dot(vertical)*k;
                    if(px>237&&px<W-14&&py>17&&py<H-75){
                        dot(px,py,13,ink);label(px-(i>8?8:4),py-9,14,gold,number(i+1));
                    }
                }
            }
            panel(W/2-392,H-72,784,46);
            label(W/2-374,H-60,17,teal,names[g.photo]);
            label(W/2-166,H-60,16,paper,"F   Ansicht     A · D   Drehen     W · S   Zoom     M   Zurück");
        }else{
            float x=28,y=H-220;
            panel(x,y-38,192,33);
            std::string district=(World::span(p)&&p.z>4)?"Schlossbrücke":(World::span(p)?"Boulderwand":(p.x<11&&p.x>-11&&p.y< -3&&p.y> -38)?"Campusgebäude":p.x>13&&p.x<34&&fabsf(p.y-6)<6?"Beachvolleyball":p.y>49?"Untersee":p.y< -146?"Hauptstraße":p.y< -47?(p.x>40?"Melanchthonkirche":"Schulhof"):p.x< -6?(p.y>9?"Sportplatz":"Campus"):p.y>29?"Hafen":"Schloss");
            if(!g.room&&p.y< -39&&p.y> -81&&p.x<40)district="Pausenhof";
            if(!g.room&&p.y< -80&&p.x>31)district="Kirchplatz";
            if(!g.room&&p.y>1&&p.y<10&&p.x< -24)district="Schulhof";
            if(!g.room&&p.x< -18&&p.y>=10&&p.y<43)district="Sportplatz";
            if(g.tower)district="Kirchturm";
            if(g.sailing())district="Segel-AG";
            if(p.x< -75&&p.y>42&&!g.sailing())district="Wassersport";
            label(x+11,y-31,14,paper,g.room?Scene::rooms[g.room]:district);
            if(!g.room)label(x+142,y-31,14,teal,"L / M");
        }
        if(g.flash>0&&g.tower)rect(0,0,W,H,0xfffcf4,g.flash*1.6f);
        if(g.briefing&&!paused){
            rect(0,0,W,H,0x05162a,.6f);
            float l=W/2-320,t=H/2-207;
            panel(l,t,640,414);rect(l,t,640,6,teal);
            label(l+30,t+28,16,teal,"SCHLOSS GAIENHOFEN    /    AUFTRAG 01");
            label(l+30,t+59,34,gold,"Licht an! Premiere im AD-Saal");
            const char* rows[]={"Der Projektor ist leer. Dreht sieben neue Filmszenen!", "Folge dem Pfeil. Im türkisen Kreis geht es mit E weiter.",
                "1–3   Korbwurf, Kunstatelier und die Aufnahme im Schloss.",
                "4–5   Hüpfe im Schulhof. Fotografiere den See vom Turm.",
                "6–7   Sprinte durch die Tore. Segle zur letzten Boje.",
                "Finale   Im AD-Saal läuft euer Film auf der Leinwand."};
            for(int j=0;j<6;j++)label(l+31,t+122+32*j+(j>=2?17:0),18,paper,rows[j]);
            label(l+31,t+358,17,teal,"H   Weiter     ·     L   Lageplan     ·     I   Intro wiederholen");
        }
        if(paused){
            rect(0,0,W,H,0x08131e,.66f);
            float l=W/2-250,t=H/2-158;
            panel(l,t,500,316);rect(l,t,500,5,teal);
            label(l+32,t+29,15,teal,"GAIENHOFEN TOTAL ACTION VI");
            label(l+30,t+58,36,paper,"Pause");
            label(l+32,t+121,17,paper,"F   Ansichten     L   Lageplan     M   Luftbild");
            label(l+32,t+154,17,paper,"Ziehen oder Pfeile    Blick      R    Zurücksetzen");
            label(l+32,t+187,17,paper,"N    Neue Runde       ESC    Beenden");
            label(l+32,t+252,21,gold,"P    Weiterspielen");
        }
    }
};
}
