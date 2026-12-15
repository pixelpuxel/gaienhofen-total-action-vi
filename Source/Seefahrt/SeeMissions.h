#pragma once
#include "SeeMesh.h"
namespace see {
enum Place { Yard, Lunch, Gym, Forum, Studio, Castle, Premiere };
enum Activity { Pick, Door, Walk, Shoot, Filter, Develop, Show, Hop, Climb, Photograph, Downstairs, Sprint, SailStart, Buoy, Moor };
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
        {Castle,{-11,0},Door,"Die Aufnahme ist da!","E   Nimm die Kamera mit nach draußen."},
        {Yard,{46,-6,5.4f},Walk,"Weiter zum Pausenhof","Zum Eingang der Schlossbrücke."},
        {Yard,{-5.5f,-6,5.4f},Walk,"Über die Brücke","Gerade über die Brücke bis zur Treppe."},
        {Yard,{-5.5f,7.6f},Walk,"Zum Saal","Die Treppe zum Sportplatz hinunter."},
        {Yard,{-14,6},Walk,"Draußen weiterdrehen","Vor dem Schulhaus nach links."},
        {Yard,{-14,-41},Walk,"Drehort Pausenhof","Am Schulhaus entlang in den Hof."},
        {Yard,{-5,-46},Pick,"Die Kreidespur","E   Schnapp dir die Kreide beim Rucksack."},
        {Yard,{0,-46},Hop,"Hüpfspiel · 1 von 3","Spring im ersten Feld mit LEER."},
        {Yard,{5,-46},Hop,"Hüpfspiel · 2 von 3","Spring im zweiten Feld mit LEER."},
        {Yard,{10,-46},Hop,"Hüpfspiel · 3 von 3","Spring im letzten Feld mit LEER."},
        {Yard,{26,-53},Pick,"Klappe, die vierte!","E   Hol die Kamera am Pausentisch."},
        {Yard,{35,-55},Walk,"Zur Melanchthonkirche","Folge der Markierung über den Hof."},
        {Yard,{36,-109},Walk,"An der Kirche","Bis zum Platz hinter der Kirche."},
        {Yard,{46,-110},Walk,"Zum Aussichtsturm","Am Baum vorbei nach rechts."},
        {Yard,{74,-107},Climb,"Auf den Kirchturm","E   Betritt den Turm und halte W."},
        {Yard,{74,-109,22},Photograph,"Panorama vom Turm","Mit W hoch, oben mit E fotografieren."},
        {Yard,{74,-109,22},Downstairs,"Über den Dächern","Umschauen oder mit E zurück zum Hof."},
        {Yard,{46,-110},Walk,"Zur Sportstunde","Zurück über den Kirchplatz."},
        {Yard,{36,-109},Walk,"An der Kirche","Am Baum vorbei zum Weg."},
        {Yard,{35,-44},Walk,"Über den Hof","Zurück zum Pausenhof."},
        {Yard,{-14,-41},Walk,"Laufbahn am See","Links am Schulhaus vorbei."},
        {Yard,{-14,7},Walk,"Zum Sportplatz","Am Schulhaus entlang bis zur Laufbahn."},
        {Yard,{-26,12.6f},Pick,"Staffel am See","E   Nimm den Staffelstab am Start."},
        {Yard,{-47,12.6f},Sprint,"Sprint · 1 von 4","Mit Umschalt durchs erste Tor."},
        {Yard,{-79,12.6f},Sprint,"Sprint · 2 von 4","Bleib auf der roten Laufbahn."},
        {Yard,{-98,18},Sprint,"Sprint · 3 von 4","Nimm die Kurve am Sportplatz."},
        {Yard,{-102.3f,30},Sprint,"Sprint · 4 von 4","Durchs Ziel zum Wassersport."},
        {Yard,{-101,45.9f},Walk,"Die Segel-AG","Hinter dem Ballfangzaun zum Ufer."},
        {Yard,{-83,46},Pick,"Am Wassersportgelände","E   Hol die Schwimmweste am Steg."},
        {Yard,{-83,66},SailStart,"Klar zum Ablegen","E   Steig vom Steg in die Jolle."},
        {Yard,{-69,86},Buoy,"Segel-AG · 1 von 4","W   Segel anziehen     A / D   Steuern"},
        {Yard,{-45,92},Buoy,"Segel-AG · 2 von 4","Steuere zur zweiten Boje."},
        {Yard,{-21,74},Buoy,"Segel-AG · 3 von 4","Dreh nach rechts, zurück zum Ufer."},
        {Yard,{-56,65},Buoy,"Segel-AG · 4 von 4","Parallel zum Sportplatz zurück."},
        {Yard,{-78,66},Moor,"Zurück an den Steg","Im Zielkreis mit E anlegen."},
        {Yard,{-83,46},Walk,"Der Film ist fertig!","Lauf den Steg zurück zum Ufer."},
        {Yard,{-101,46},Walk,"Zur Premiere","Am Zaun entlang bis zur Ecke."},
        {Yard,{-105,8},Walk,"Zur Premiere","Am Sportplatz vorbei zum Saal."},
        {Yard,{-46,1.5f},Door,"Die Gäste warten","E   Öffne den Albrecht-Dürer-Saal.",Premiere},
        {Premiere,{-3,0},Pick,"Film ab!","E   Lege alle sieben Szenen ein."},
        {Premiere,{8,0},Show,"Licht an!","E   Starte die Show vor der Bühne."}
    };
    static constexpr int total=int(sizeof(script)/sizeof(Cue));
    static constexpr int indexOf(Activity action){
        for(int i=0;i<total;i++)if(script[i].action==action)return i;
        return -1;
    }
    static V center(int room){return room?V{float(60*room),0,-36}:V{};}
    static constexpr V doors[]={{},{-46,1.5f},{-106,2.4f},{0,-9.6f,5.4f},{0,-9.6f,5.4f},{49.5f,0,5.4f},{-46,1.5f}};
};
}
