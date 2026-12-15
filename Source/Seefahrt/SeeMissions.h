#pragma once
#include "SeeMesh.h"
namespace see {
enum Place { Yard, Lunch, Gym, Forum, Studio, Castle, Premiere };
enum Activity { Pick, Door, Walk, Shoot, Filter, Develop, Show };
struct Cue {
    Place room;
    V local;
    Activity action;
    const char* title;
    const char* instruction;
    Place next=Yard;
};
struct LichtAn {
    static constexpr const char* rooms[]={"Schulcampus","AD-Saal · Mensa","Turnhalle","Schulhaus · Forum","Kunstraum","Schloss","AD-Saal · Bühne"};
    static constexpr Cue script[]={
        {Lunch,{-3,0},Pick,"Der leere Projektor","E   Prüfe den Projektor im Mittelgang."},
        {Lunch,{8,0},Pick,"Drei fehlende Szenen","E   Hol die Filmklappe vor der Bühne."},
        {Lunch,{-13,0},Door,"Der erste Dreh","E   Durch den Saalausgang zur Turnhalle."},
        {Yard,{-106,2.4f},Door,"Zum Sportplatz","E   Betritt die alte Turnhalle.",Gym},
        {Gym,{-4,0},Pick,"Ein letzter Wurf","E   Nimm den Basketball auf."},
        {Gym,{7,0},Shoot,"Szene 1 · Korbleger","Am Kreis mit E im grünen Bereich werfen."},
        {Gym,{-13,0},Door,"Treffer im Kasten!","E   Verlasse die Halle Richtung Schulhaus."},
        {Yard,{-6,7.8f},Walk,"Zur Schultreppe","Zum Fuß der Treppe am Campusgebäude."},
        {Yard,{-5.5f,-5.7f,5.4f},Walk,"Auf die Terrasse","Geradeaus die Treppe hoch."},
        {Yard,{0,-9.6f,5.4f},Door,"Zur Filmwerkstatt","E   Betritt das Schulhaus.",Forum},
        {Forum,{-3,0},Pick,"Das leere Storyboard","E   Lies den Farbschlüssel am Pult."},
        {Forum,{11,0},Door,"Ins Atelier","E   Öffne den Kunstraum.",Studio},
        {Studio,{3,-4},Filter,"Szene 2 · Der See","E   Wähle zuerst die blaue Folie."},
        {Studio,{7,0},Filter,"Szene 2 · Die Sonne","E   Wähle die goldene Folie."},
        {Studio,{3,4},Filter,"Szene 2 · Das Ufer","E   Wähle die grüne Folie."},
        {Studio,{-11,0},Door,"Die Farben stimmen","E   Zurück ins Forum.",Forum},
        {Forum,{-11,0},Door,"Auf zum Schloss","E   Geh durch die Tür zur Terrasse."},
        {Yard,{9,-6,5.4f},Walk,"Schlossbrücke","Lauf über die Terrasse zur Brücke."},
        {Yard,{46,-6,5.4f},Walk,"Schlossbrücke","Über die Brücke bis zum Schlosshof."},
        {Yard,{49.5f,0,5.4f},Door,"Das alte Filmdöschen","E   Betritt das Schloss.",Castle},
        {Castle,{-3,0},Pick,"Ein Bild von früher","E   Untersuche das Album im Vorzimmer."},
        {Castle,{7,0},Develop,"Szene 3 · Zeitreise","E   Stelle das Bild im grünen Bereich scharf."},
        {Castle,{-11,0},Door,"Der Film ist fertig!","E   Nimm den Film mit zur Premiere."},
        {Yard,{46,-6,5.4f},Walk,"Zurück zum AD-Saal","Zum Eingang der Schlossbrücke."},
        {Yard,{-5.5f,-6,5.4f},Walk,"Über die Brücke","Gerade über die Brücke bis zur Treppe."},
        {Yard,{-5.5f,7.6f},Walk,"Zum Saal","Die Treppe zum Sportplatz hinunter."},
        {Yard,{-46,1.5f},Door,"Die Gäste warten","E   Öffne den Albrecht-Dürer-Saal.",Premiere},
        {Premiere,{-3,0},Pick,"Film ab!","E   Lege die drei Szenen in den Projektor."},
        {Premiere,{8,0},Show,"Licht an!","E   Starte die Show vor der Bühne."}
    };
    static constexpr int total=int(sizeof(script)/sizeof(Cue));
    static V center(int room){return room?V{float(60*room),0,-36}:V{};}
    static constexpr V doors[]={{},{-46,1.5f},{-106,2.4f},{0,-9.6f,5.4f},{0,-9.6f,5.4f},{49.5f,0,5.4f},{-46,1.5f}};
};
}
