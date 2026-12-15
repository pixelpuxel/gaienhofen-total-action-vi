#pragma once
#include "SeeMesh.h"
namespace see {
// New routes may reuse the world without changing its meshes or renderer.
// Points are in metres. Start on foot, board the car, pass the road gates,
// change to the boat and finish through the buoy gates.
struct Seepost {
    static constexpr const char* name="Seepost";
    static constexpr int boardCar=1,boardBoat=10;
    static constexpr int total=16;
    static constexpr V route[total]={
        {47,-6,5.4f},{47,30,0},{108,35,0},{108,-20,0},{108,-160,0},{-128,-160,0},
        {-128,8,0},{4,8,0},{36,35,0},{81,35,0},{77,66,0},
        {51,98,0},{-46,119,0},{-117,86,0},{-39,72,0},{76,80,0}};
    static constexpr int roadCount=boardBoat-boardCar-1;
    static constexpr int waterCount=total-boardBoat-1;
};
}
