#include "raylib.h"
#include "raymath.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace {
constexpr int ScreenWidth = 1440;
constexpr int ScreenHeight = 900;
constexpr float TownHalf = 42.0f;
constexpr float WalkSpeed = 5.2f;
constexpr float RunSpeed = 8.0f;
constexpr float PlayerRadius = 0.55f;

struct Building {
    Vector3 pos;
    Vector3 size;
    Color wall;
    Color roof;
};

struct Lamp { Vector3 pos; };

Color Mul(Color c, unsigned char m) {
    return Color{(unsigned char)(c.r*m/255), (unsigned char)(c.g*m/255),
                 (unsigned char)(c.b*m/255), c.a};
}

void DrawBuilding(const Building& b) {
    const float wallH = b.size.y * 0.72f;
    const float roofH = b.size.y - wallH;
    DrawCube({b.pos.x, wallH/2, b.pos.z}, b.size.x, wallH, b.size.z, b.wall);
    DrawCube({b.pos.x, wallH + roofH/2, b.pos.z}, b.size.x*1.12f, roofH, b.size.z*1.12f, b.roof);
    // Warm, dim windows establish the town's lonely late-night mood.
    const float front = b.pos.z + b.size.z/2 + 0.012f;
    for (int i = -1; i <= 1; ++i) {
        if (std::abs(i) > (b.size.x > 8 ? 1 : 0)) continue;
        DrawCube({b.pos.x + i*2.2f, wallH*0.56f, front}, 0.9f, 1.0f, 0.035f,
                 (i == 0 && ((int)(b.pos.x*3) % 3 == 0)) ? Color{184,132,77,255} : Color{49,57,61,255});
    }
    DrawCube({b.pos.x, 1.05f, b.pos.z - b.size.z/2 - 0.015f}, 1.15f, 2.1f, 0.04f, Color{37,35,33,255});
}

void DrawTree(Vector3 p, float scale) {
    DrawCylinder({p.x,p.y+1.0f*scale,p.z}, 0.22f*scale, 0.34f*scale, 2.0f*scale, 7, Color{51,43,38,255});
    DrawSphere({p.x,p.y+2.5f*scale,p.z}, 1.25f*scale, Color{32,47,43,255});
    DrawSphere({p.x-0.65f*scale,p.y+2.0f*scale,p.z+0.08f*scale}, 0.85f*scale, Color{36,51,45,255});
}

void DrawLamp(const Lamp& l) {
    DrawCylinder({l.pos.x,1.9f,l.pos.z}, 0.12f,0.09f,3.8f,8,Color{42,43,42,255});
    DrawSphere({l.pos.x,3.92f,l.pos.z},0.23f,Color{206,157,92,255});
    DrawSphere({l.pos.x,3.92f,l.pos.z},0.34f,Color{184,129,67,42});
}

void DrawPlayer(Vector3 p, float yaw) {
    const Vector3 forward{std::sin(yaw), 0.0f, std::cos(yaw)};
    const Vector3 torso = Vector3Add(p, {0,1.15f,0});
    DrawCube(torso,0.72f,1.05f,0.42f,Color{43,49,51,255});
    DrawSphere(Vector3Add(p,{0,1.9f,0}),0.31f,Color{108,92,76,255});
    DrawCube(Vector3Add(p,Vector3Scale(forward,0.58f)),0.12f,0.13f,0.12f,Color{196,149,84,255});
    DrawCylinder(Vector3Add(p,{0,0.18f,0}),0.28f,0.34f,0.36f,8,Color{35,35,34,255});
}

bool HitsBuilding(Vector3 p, const std::vector<Building>& buildings) {
    for (const auto& b : buildings) {
        const float hx = b.size.x*0.5f + PlayerRadius;
        const float hz = b.size.z*0.5f + PlayerRadius;
        if (std::abs(p.x-b.pos.x) < hx && std::abs(p.z-b.pos.z) < hz) return true;
    }
    return false;
}

} // namespace

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(ScreenWidth,ScreenHeight,"MURKY — A small town after dark");
    SetTargetFPS(60);
    DisableCursor();

    std::vector<Building> buildings;
    const Color walls[] = {{76,68,59,255},{67,70,68,255},{81,68,57,255},{64,66,65,255}};
    const Color roofs[] = {{42,42,42,255},{48,43,39,255},{38,43,43,255}};
    // Buildings border a central road, with short lanes branching into walkable blocks.
    const float rows[] = {-31,-21,-11,11,21,31};
    for (int r=0; r<6; ++r) {
        for (float side : {-1.0f,1.0f}) {
            const float z = rows[r];
            const float x = side*(12.0f + (r%2)*1.5f);
            const float w = (r%3==0) ? 8.0f : 6.5f;
            buildings.push_back({{x,0,z},{w,5.0f+(r%2),7.0f},walls[(r+(side>0?1:0))%4],roofs[(r+1)%3]});
        }
    }
    // A few landmarks give the player recognizable silhouettes to navigate by.
    buildings.push_back({{-28,0,-23},{10,7,11},Color{72,63,52,255},Color{44,40,37,255}}); // inn
    buildings.push_back({{29,0,22},{9,6,9},Color{66,69,66,255},Color{41,44,42,255}}); // chapel

    std::vector<Lamp> lamps;
    for (int z=-36; z<=36; z+=12) lamps.push_back({{0,0,(float)z}});
    for (int z=-30; z<=30; z+=15) {
        lamps.push_back({{-19,0,(float)z}}); lamps.push_back({{19,0,(float)z}});
    }

    std::vector<Vector3> trees;
    for (int z=-46; z<=46; z+=9) {
        trees.push_back({-49.0f,0,(float)z}); trees.push_back({49.0f,0,(float)z});
    }
    for (int x=-44; x<=44; x+=11) {
        trees.push_back({(float)x,0,-48.0f}); trees.push_back({(float)x,0,48.0f});
    }

    Vector3 player{0,0,5};
    float yaw = PI;
    float pitch = 0.22f;
    float cameraDistance = 6.5f;
    Camera3D camera{};
    camera.up = {0,1,0}; camera.fovy = 55; camera.projection = CAMERA_PERSPECTIVE;
    bool showHelp = true;

    while (!WindowShouldClose()) {
        const float dt = std::min(GetFrameTime(),0.05f);
        Vector2 md = GetMouseDelta();
        yaw -= md.x*0.003f;
        pitch = std::clamp(pitch-md.y*0.0025f,-0.12f,0.62f);
        cameraDistance = std::clamp(cameraDistance-GetMouseWheelMove()*0.7f,3.5f,9.0f);
        if (IsKeyPressed(KEY_TAB)) showHelp = !showHelp;

        Vector3 forward{std::sin(yaw),0,std::cos(yaw)};
        Vector3 right{std::cos(yaw),0,-std::sin(yaw)};
        Vector3 wish{0,0,0};
        if (IsKeyDown(KEY_W)) wish = Vector3Add(wish,forward);
        if (IsKeyDown(KEY_S)) wish = Vector3Subtract(wish,forward);
        if (IsKeyDown(KEY_D)) wish = Vector3Add(wish,right);
        if (IsKeyDown(KEY_A)) wish = Vector3Subtract(wish,right);
        const bool moving = Vector3Length(wish)>0.01f;
        if (moving) wish = Vector3Normalize(wish);
        const float speed = IsKeyDown(KEY_LEFT_SHIFT) ? RunSpeed : WalkSpeed;
        Vector3 next = player;
        next.x += wish.x*speed*dt;
        if (!HitsBuilding(next,buildings)) player.x = next.x;
        next = player; next.z += wish.z*speed*dt;
        if (!HitsBuilding(next,buildings)) player.z = next.z;
        player.x = std::clamp(player.x,-TownHalf,TownHalf);
        player.z = std::clamp(player.z,-TownHalf,TownHalf);

        const float lookHeight = 1.25f;
        Vector3 focus = Vector3Add(player,{0,lookHeight,0});
        const float horizontal = cameraDistance*std::cos(pitch);
        camera.position = Vector3Add(focus,{-std::sin(yaw)*horizontal,
                                             cameraDistance*std::sin(pitch)+1.0f,
                                             -std::cos(yaw)*horizontal});
        camera.target = focus;

        BeginDrawing();
        ClearBackground(Color{16,22,25,255});
        BeginMode3D(camera);
        DrawPlane({0,-0.04f,0},{110,110},Color{37,43,41,255});
        // Road and branching lanes.
        DrawCube({0,0.005f,0},7.0f,0.025f,100.0f,Color{35,38,39,255});
        DrawCube({0,0.02f,0},0.08f,0.012f,100.0f,Color{75,69,57,255});
        DrawCube({0,0.008f,-16},100,0.025f,4.2f,Color{34,37,38,255});
        DrawCube({0,0.008f,16},100,0.025f,4.2f,Color{34,37,38,255});
        for (int i=-5;i<=5;++i) {
            const float x=i*8.0f;
            DrawCube({x,0.006f,-31},3.0f,0.025f,34.0f,Color{33,37,38,255});
            DrawCube({x,0.006f,31},3.0f,0.025f,34.0f,Color{33,37,38,255});
        }
        for (int i=-4;i<=4;++i) {
            DrawCube({i*8.0f,0.025f,0},0.10f,0.012f,0.55f,Color{125,116,93,255});
        }
        for (int x=-48;x<=48;x+=6) for (int z=-46;z<=46;z+=6) {
            if (((x*13+z*7)%5)==0) DrawSphere({x*0.93f,0.005f,z*0.93f},0.12f,Color{63,68,62,255});
        }
        for (const auto& b:buildings) DrawBuilding(b);
        for (Vector3 p:trees) DrawTree(p,0.85f + (std::abs((int)(p.x+p.z))%4)*0.09f);
        for (const auto& l:lamps) DrawLamp(l);
        DrawPlayer(player,yaw);
        EndMode3D();

        // Light, restrained UI: a small location label and controls for the prototype.
        DrawRectangleGradientV(0,0,GetScreenWidth(),130,Color{8,12,14,205},Color{8,12,14,0});
        DrawText("DUSKWOOD COUNTY  /  11:47 PM",28,22,18,Color{191,170,133,235});
        DrawText("MURKY",28,48,30,Color{224,220,205,245});
        DrawText("WALK THE TOWN",30,85,13,Color{151,163,160,220});
        const char* prompt = "WASD move   Mouse look   Wheel camera   Shift run   Tab controls";
        DrawText(prompt,26,GetScreenHeight()-34,16,Color{204,204,194,210});
        DrawCircle(GetScreenWidth()/2,GetScreenHeight()/2,2,Color{216,197,162,170});
        if (showHelp) {
            const int bx=GetScreenWidth()-314, by=24;
            DrawRectangle(bx,by,286,123,Color{13,18,20,205});
            DrawRectangleLines(bx,by,286,123,Color{121,112,91,120});
            DrawText("FIELD NOTES",bx+16,by+14,15,Color{207,181,133,245});
            DrawText("WASD   walk",bx+16,by+42,14,Color{211,214,207,235});
            DrawText("MOUSE   look around",bx+16,by+64,14,Color{211,214,207,235});
            DrawText("SHIFT   move faster",bx+16,by+86,14,Color{211,214,207,235});
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
