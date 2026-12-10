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
    bool chapel = false;
};

struct Lamp { Vector3 pos; };

Color Mul(Color c, unsigned char m) {
    return Color{(unsigned char)(c.r*m/255), (unsigned char)(c.g*m/255),
                 (unsigned char)(c.b*m/255), c.a};
}

void DrawBuilding(const Building& b) {
    const float wallH = b.size.y * 0.72f;
    const float roofH = b.size.y - wallH;
    const float halfW = b.size.x*0.53f;
    const float front = b.pos.z + b.size.z*0.5f;
    const float back = b.pos.z - b.size.z*0.5f;
    const float peakY = wallH + roofH*0.9f;
    DrawCube({b.pos.x, wallH/2, b.pos.z}, b.size.x, wallH, b.size.z, b.wall);

    // Triangular gables and two broad roof planes give the buildings a chunky,
    // hand-painted fantasy silhouette instead of a stack of plain boxes.
    DrawTriangle3D({b.pos.x-halfW,wallH,front},{b.pos.x,peakY,front},{b.pos.x+halfW,wallH,front},Mul(b.wall,205));
    DrawTriangle3D({b.pos.x+halfW,wallH,back},{b.pos.x,peakY,back},{b.pos.x-halfW,wallH,back},Mul(b.wall,205));
    const Vector3 lf{b.pos.x-halfW,wallH,front-0.25f}, rf{b.pos.x+halfW,wallH,front-0.25f};
    const Vector3 lb{b.pos.x-halfW,wallH,back+0.25f}, rb{b.pos.x+halfW,wallH,back+0.25f};
    const Vector3 pf{b.pos.x,peakY,front-0.25f}, pb{b.pos.x,peakY,back+0.25f};
    DrawTriangle3D(lf,pf,pb,b.roof); DrawTriangle3D(lf,pb,lb,Mul(b.roof,220));
    DrawTriangle3D(pf,rf,rb,Mul(b.roof,220)); DrawTriangle3D(pf,rb,pb,b.roof);
    DrawCube({b.pos.x,0.18f,front+0.04f},b.size.x+0.18f,0.28f,0.16f,Color{105,72,48,255});
    // Exposed timber beams, bright window trim, and a stout front door.
    for (float x : {-halfW*0.82f,0.0f,halfW*0.82f}) {
        DrawCube({b.pos.x+x,wallH*0.5f,front+0.035f},0.19f,wallH,0.10f,Color{78,48,38,255});
    }
    DrawCube({b.pos.x,wallH*0.55f,front+0.04f},b.size.x*0.92f,0.15f,0.11f,Color{78,48,38,255});
    const Color pane = (static_cast<int>(std::abs(b.pos.x*3+b.pos.z))%3==0)
        ? Color{246,183,91,255} : Color{77,112,119,255};
    for (int i = -1; i <= 1; ++i) {
        if (std::abs(i) > (b.size.x > 8 ? 1 : 0)) continue;
        const float wx=b.pos.x+i*2.2f;
        DrawCube({wx,wallH*0.55f,front+0.055f},1.12f,1.3f,0.12f,Color{93,54,39,255});
        DrawCube({wx,wallH*0.55f,front+0.125f},0.78f,0.94f,0.045f,pane);
        DrawCube({wx,wallH*0.55f,front+0.16f},0.08f,1.0f,0.04f,Color{101,65,45,255});
    }
    DrawCube({b.pos.x, 1.0f, front+0.09f}, 1.25f, 2.0f, 0.14f, Color{81,49,37,255});
    DrawSphere({b.pos.x+0.39f,0.96f,front+0.18f},0.07f,Color{227,170,75,255});
    if (b.chapel) {
        DrawCube({b.pos.x,wallH+1.8f,back-0.3f},2.7f,3.8f,2.7f,Color{95,83,66,255});
        DrawCylinder({b.pos.x,wallH+4.35f,back-0.3f},0.0f,1.9f,2.2f,4,Color{87,52,45,255});
        DrawCube({b.pos.x,wallH+2.0f,back-1.68f},0.22f,1.4f,0.08f,Color{247,188,95,255});
        DrawCube({b.pos.x,wallH+2.0f,back-1.7f},0.9f,0.18f,0.08f,Color{247,188,95,255});
        DrawCube({b.pos.x,wallH+5.75f,back-0.3f},0.16f,1.2f,0.16f,Color{210,174,112,255});
        DrawCube({b.pos.x,wallH+5.85f,back-0.3f},0.75f,0.16f,0.16f,Color{210,174,112,255});
    }
}

void DrawTree(Vector3 p, float scale) {
    DrawCylinder({p.x,p.y+1.0f*scale,p.z}, 0.28f*scale, 0.43f*scale, 2.0f*scale, 7, Color{111,70,48,255});
    DrawCylinderEx({p.x,p.y+1.4f*scale,p.z},{p.x-1.0f*scale,p.y+2.5f*scale,p.z+0.15f*scale},0.21f*scale,0.12f*scale,6,Color{105,68,47,255});
    DrawSphereEx({p.x,p.y+2.8f*scale,p.z},1.45f*scale,5,6,Color{46,100,70,255});
    DrawSphereEx({p.x-0.82f*scale,p.y+2.35f*scale,p.z+0.12f*scale},0.98f*scale,5,6,Color{63,119,75,255});
    DrawSphereEx({p.x+0.78f*scale,p.y+2.5f*scale,p.z-0.1f*scale},0.92f*scale,5,6,Color{52,107,75,255});
}

void DrawLamp(const Lamp& l) {
    DrawCylinder({l.pos.x,1.9f,l.pos.z}, 0.12f,0.09f,3.8f,8,Color{42,43,42,255});
    DrawSphere({l.pos.x,3.92f,l.pos.z},0.23f,Color{206,157,92,255});
    DrawSphere({l.pos.x,3.92f,l.pos.z},0.34f,Color{184,129,67,42});
}

void DrawPlayer(Vector3 p, float yaw) {
    const Vector3 forward{std::sin(yaw), 0.0f, std::cos(yaw)};
    const Vector3 torso = Vector3Add(p, {0,1.12f,0});
    const Vector3 right{forward.z,0,-forward.x};
    DrawCube(torso,0.76f,1.05f,0.48f,Color{83,54,47,255});
    DrawCube(Vector3Add(p,{0,0.78f,0}),0.82f,0.2f,0.52f,Color{173,127,71,255});
    DrawCube(Vector3Add(p,Vector3Add(Vector3Scale(forward,-0.34f),{0,1.15f,0})),0.2f,0.9f,0.18f,Color{117,67,47,255});
    DrawSphere(Vector3Add(p,{0,1.91f,0}),0.32f,Color{195,146,103,255});
    DrawSphere(Vector3Add(p,Vector3Add(Vector3Scale(forward,0.22f),{0,2.08f,0})),0.27f,Color{120,77,48,255});
    DrawCylinderEx(Vector3Add(p,Vector3Add(Vector3Scale(right,-0.24f),{0,0.72f,0})),Vector3Add(p,Vector3Add(Vector3Scale(right,-0.33f),{0,0.08f,0})),0.15f,0.11f,6,Color{66,47,42,255});
    DrawCylinderEx(Vector3Add(p,Vector3Add(Vector3Scale(right,0.24f),{0,0.72f,0})),Vector3Add(p,Vector3Add(Vector3Scale(right,0.33f),{0,0.08f,0})),0.15f,0.11f,6,Color{66,47,42,255});
    DrawCube(Vector3Add(p,Vector3Scale(forward,0.48f)),0.08f,0.12f,0.08f,Color{246,184,83,255});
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
    const Color walls[] = {{151,112,73,255},{120,124,104,255},{157,105,75,255},{113,130,124,255}};
    const Color roofs[] = {{91,55,47,255},{111,63,48,255},{68,79,77,255}};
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
    buildings.push_back({{29,0,22},{9,6,9},Color{133,128,103,255},Color{76,65,67,255},true}); // chapel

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
    float playerYaw = PI;
    float cameraYaw = PI;
    float pitch = 0.22f;
    float cameraDistance = 6.5f;
    bool firstPerson = false;
    Camera3D camera{};
    camera.up = {0,1,0}; camera.fovy = 55; camera.projection = CAMERA_PERSPECTIVE;
    bool showHelp = true;

    while (!WindowShouldClose()) {
        const float dt = std::min(GetFrameTime(),0.05f);
        Vector2 md = GetMouseDelta();
        const bool leftDrag = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
        const bool rightDrag = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
        if (IsKeyPressed(KEY_V)) {
            firstPerson = !firstPerson;
            if (firstPerson) playerYaw = cameraYaw;
        }
        if (firstPerson) {
            cameraYaw -= md.x*0.003f;
            playerYaw = cameraYaw;
            pitch = std::clamp(pitch-md.y*0.0025f,-0.75f,0.75f);
        } else if (leftDrag || rightDrag) {
            cameraYaw -= md.x*0.003f;
            pitch = std::clamp(pitch-md.y*0.0025f,-0.12f,0.62f);
            if (rightDrag) playerYaw = cameraYaw;
        }
        if (!firstPerson) cameraDistance = std::clamp(cameraDistance-GetMouseWheelMove()*0.7f,3.5f,10.0f);
        if (IsKeyPressed(KEY_TAB)) showHelp = !showHelp;

        const float turnSpeed = 2.2f*dt;
        if (IsKeyDown(KEY_Q)) { playerYaw -= turnSpeed; cameraYaw -= turnSpeed; }
        if (IsKeyDown(KEY_E)) { playerYaw += turnSpeed; cameraYaw += turnSpeed; }
        Vector3 forward{std::sin(playerYaw),0,std::cos(playerYaw)};
        Vector3 right{std::cos(playerYaw),0,-std::sin(playerYaw)};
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

        const Vector3 focus = Vector3Add(player,{0,1.35f,0});
        if (firstPerson) {
            camera.position = Vector3Add(player,{0,1.75f,0});
            const Vector3 look{std::sin(cameraYaw)*std::cos(pitch),std::sin(pitch),std::cos(cameraYaw)*std::cos(pitch)};
            camera.target = Vector3Add(camera.position,Vector3Scale(look,12.0f));
        } else {
            const float horizontal = cameraDistance*std::cos(pitch);
            camera.position = Vector3Add(focus,{-std::sin(cameraYaw)*horizontal,
                                                 cameraDistance*std::sin(pitch)+1.0f,
                                                 -std::cos(cameraYaw)*horizontal});
            camera.target = focus;
        }

        BeginDrawing();
        ClearBackground(Color{27,31,50,255});
        DrawRectangleGradientV(0,0,GetScreenWidth(),GetScreenHeight(),Color{24,29,49,255},Color{116,105,94,255});
        BeginMode3D(camera);
        DrawPlane({0,-0.04f,0},{110,110},Color{81,96,65,255});
        // Road and branching lanes.
        DrawCube({0,0.005f,0},7.0f,0.025f,100.0f,Color{89,77,62,255});
        DrawCube({0,0.02f,0},0.08f,0.012f,100.0f,Color{160,139,96,255});
        DrawCube({0,0.008f,-16},100,0.025f,4.2f,Color{91,78,62,255});
        DrawCube({0,0.008f,16},100,0.025f,4.2f,Color{91,78,62,255});
        for (int i=-5;i<=5;++i) {
            const float x=i*8.0f;
            DrawCube({x,0.006f,-31},3.0f,0.025f,34.0f,Color{89,77,62,255});
            DrawCube({x,0.006f,31},3.0f,0.025f,34.0f,Color{89,77,62,255});
        }
        for (int i=-4;i<=4;++i) {
            DrawCube({i*8.0f,0.025f,0},0.10f,0.012f,0.55f,Color{196,168,111,255});
        }
        for (int x=-48;x<=48;x+=6) for (int z=-46;z<=46;z+=6) {
            if (((x*13+z*7)%5)==0) DrawSphere({x*0.93f,0.005f,z*0.93f},0.12f,Color{117,130,74,255});
        }
        for (const auto& b:buildings) DrawBuilding(b);
        for (Vector3 p:trees) DrawTree(p,0.85f + (std::abs((int)(p.x+p.z))%4)*0.09f);
        for (const auto& l:lamps) DrawLamp(l);
        if (!firstPerson) DrawPlayer(player,playerYaw);
        EndMode3D();

        // Light, restrained UI: a small location label and controls for the prototype.
        DrawRectangleGradientV(0,0,GetScreenWidth(),130,Color{8,12,14,205},Color{8,12,14,0});
        DrawText("DUSKWOOD COUNTY  /  11:47 PM",28,22,18,Color{239,194,119,255});
        DrawText("MURKY",28,48,30,Color{249,228,184,255});
        DrawText("WALK THE TOWN",30,85,13,Color{151,163,160,220});
        const char* prompt = "WASD move   Q/E turn   Hold right mouse to turn   V first person   Shift run   Tab notes";
        DrawText(prompt,26,GetScreenHeight()-34,16,Color{204,204,194,210});
        if (firstPerson) {
            DrawLine(GetScreenWidth()/2-7,GetScreenHeight()/2,GetScreenWidth()/2+7,GetScreenHeight()/2,Color{245,221,172,230});
            DrawLine(GetScreenWidth()/2,GetScreenHeight()/2-7,GetScreenWidth()/2,GetScreenHeight()/2+7,Color{245,221,172,230});
        }
        if (showHelp) {
            const int bx=GetScreenWidth()-314, by=24;
            DrawRectangle(bx,by,286,167,Color{34,30,36,225});
            DrawRectangleLines(bx,by,286,167,Color{183,133,78,230});
            DrawText("FIELD NOTES",bx+16,by+14,15,Color{244,194,113,255});
            DrawText("WASD   walk / strafe",bx+16,by+42,14,Color{231,221,201,245});
            DrawText("Q / E   turn",bx+16,by+64,14,Color{231,221,201,245});
            DrawText("RIGHT DRAG   turn & face",bx+16,by+86,14,Color{231,221,201,245});
            DrawText("LEFT DRAG   orbit camera",bx+16,by+108,14,Color{231,221,201,245});
            DrawText("V   toggle first person",bx+16,by+130,14,Color{231,221,201,245});
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
