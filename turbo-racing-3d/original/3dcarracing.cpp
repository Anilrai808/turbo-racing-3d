// game.cpp
// Compile: g++ game.cpp -o game.exe -lraylib -lopengl32 -lgdi32 -lwinmm

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <raylib.h>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>

using std::fminf;
using std::fabs;
using std::fmod;

int finishDistance = 1200;
bool gameCompleted = false;

using namespace std;

// ------------------- SCORE STRUCT (MUST BE ABOVE) -------------------
struct ScoreEntry {
    string user;
    int score;
    string mode;
};

// ------------------- LOAD SCORES FUNCTION -------------------
vector<ScoreEntry> LoadAllScores() {
    vector<ScoreEntry> list;
    ifstream f("gamescores3d.txt");   // FIXED FILE NAME

    if (!f.is_open()) {
        return list;
    }

    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;

        ScoreEntry e;

        size_t p1 = line.find(',');
        size_t p2 = line.find(',', p1 + 1);

        if (p1 == string::npos || p2 == string::npos) continue;

        e.user  = line.substr(0, p1);
        e.score = stoi(line.substr(p1 + 1, p2 - (p1 + 1)));
        e.mode  = line.substr(p2 + 1);

        list.push_back(e);
    }

    return list;
}



// -------------------------- Menu / File I/O --------------------------
static const string USERS_FILE  = "users.txt";
static const string SCORES_FILE = "gamescores3d.txt";

void SaveUserToFile(const string &user, const string &pass) {
    ofstream f(USERS_FILE, ios::app);
    if (!f.is_open()) return;
    f << user << " " << pass << "\n";
    f.close();
}

bool CheckUserFile(const string &user, const string &pass) {
    ifstream f(USERS_FILE);
    if (!f.is_open()) return false;
    string u, p;
    while (f >> u >> p) {
        if (u == user && p == pass) return true;
    }
    return false;
}




void SaveScoreToFile(const string &user, int score, const string &mode) {
    ofstream f(SCORES_FILE, ios::app);
    if (!f.is_open()) return;
    f << user << "," << score << "," << mode << "\n";
    f.close();
}




vector<string> LoadLines(const string &file) {
    vector<string> out;
    ifstream f(file);
    if (!f.is_open()) return out;
    string line;
    while (getline(f, line)) if (!line.empty()) out.push_back(line);
    return out;
}

void ShowPopup(const string &msg, Color col, float duration = 0.9f) {
    float t = 0.0f;
    while (t < duration && !WindowShouldClose()) {
        t += GetFrameTime();
        BeginDrawing();
        ClearBackground(BLACK);
        int w = GetScreenWidth(), h = GetScreenHeight();
        DrawRectangle((w-700)/2, (h-120)/2, 700, 120, Fade(RAYWHITE, 0.03f));
        DrawRectangle((w-600)/2, (h-80)/2, 600, 80, Fade(BLACK, 0.65f));
        DrawText(msg.c_str(), (w-MeasureText(msg.c_str(), 28))/2, h/2 - 8, 28, col);
        EndDrawing();
    }
}

// -------------------------- Menu Screens --------------------------
bool ScreenSignUp(string &outCreatedUser) {
    string user = "", pass = "";
    bool typingUser = true;
    bool showPass = false;

    while (!WindowShouldClose()) {

        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 126) {
                if (typingUser) user.push_back((char)key);
                else pass.push_back((char)key);
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) typingUser = !typingUser;
        if (IsKeyPressed(KEY_TAB)) showPass = !showPass;

        if (IsKeyPressed(KEY_BACKSPACE)) {
            if (typingUser) {
                if (!user.empty()) user.pop_back();
            } else {
                if (!pass.empty()) pass.pop_back();
            }
        }

        if (IsKeyPressed(KEY_ESCAPE)) return false;

        if (IsKeyPressed(KEY_ENTER)) {
            if (!user.empty() && !pass.empty()) {
                SaveUserToFile(user, pass);
                ShowPopup("Sign up successful!", GREEN);
                outCreatedUser = user;
                return true;
            } else {
                ShowPopup("Enter username and password!", RED);
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("SIGN UP", GetScreenWidth()/2 - 100, 40, 40, YELLOW);

        DrawText("Username:", 140, 160, 22, RAYWHITE);
        DrawText(user.c_str(), 360, 160, 22, typingUser ? GREEN : RAYWHITE);

        DrawText("Password:", 140, 220, 22, RAYWHITE);
        string masked = showPass ? pass : string(pass.size(), '*');
        DrawText(masked.c_str(), 360, 220, 22, typingUser ? RAYWHITE : GREEN);

        DrawText("[UP/DOWN] Switch field   [TAB] Show/Hide   [ENTER] Create   [ESC] Back",
                 120, GetScreenHeight()-60, 18, LIGHTGRAY);

        EndDrawing();
    }
    return false;
}

bool ScreenLogin(string &outUser, const string &prefill = "") {
    string user = prefill;
    string pass = "";
    bool typingUser = prefill.empty();
    bool showPass = false;

    while (!WindowShouldClose()) {

        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 126) {
                if (typingUser) user.push_back((char)key);
                else pass.push_back((char)key);
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) typingUser = !typingUser;
        if (IsKeyPressed(KEY_TAB)) showPass = !showPass;

        if (IsKeyPressed(KEY_BACKSPACE)) {
            if (typingUser) {
                if (!user.empty()) user.pop_back();
            } else {
                if (!pass.empty()) pass.pop_back();
            }
        }

        if (IsKeyPressed(KEY_ESCAPE)) return false;

        if (IsKeyPressed(KEY_ENTER)) {
            if (!user.empty() && !pass.empty()) {
                if (CheckUserFile(user, pass)) {
                    ShowPopup("Login successful!", GREEN);
                    outUser = user;
                    return true;
                } else {
                    ShowPopup("Invalid username or password", RED);
                }
            } else {
                ShowPopup("Enter username and password!", RED);
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("LOGIN", GetScreenWidth()/2 - 80, 40, 40, YELLOW);

        DrawText("Username:", 140, 160, 22, RAYWHITE);
        DrawText(user.c_str(), 360, 160, 22, typingUser ? GREEN : RAYWHITE);

        DrawText("Password:", 140, 220, 22, RAYWHITE);
        string masked = showPass ? pass : string(pass.size(), '*');
        DrawText(masked.c_str(), 360, 220, 22, typingUser ? RAYWHITE : GREEN);

        DrawText("[UP/DOWN] Switch field   [TAB] Show/Hide   [ENTER] Login   [ESC] Back",
                 120, GetScreenHeight()-60, 18, LIGHTGRAY);

        EndDrawing();
    }
    return false;
}

int MainMenuScreen() {
    const char *items[] = { "Login", "Sign Up", "Exit" };
    int sel = 0;
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_DOWN)) sel = (sel + 1) % 3;
        if (IsKeyPressed(KEY_UP)) sel = (sel + 2) % 3;
        if (IsKeyPressed(KEY_ENTER)) return sel;

        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("MAIN MENU", GetScreenWidth()/2 - 160, 40, 46, YELLOW);

        for (int i = 0; i < 3; ++i) {
            DrawText(items[i], GetScreenWidth()/2 - 60, 160 + i*72, 36,
                     (i==sel ? GREEN : RAYWHITE));
        }

        DrawText("[UP/DOWN] Navigate   [ENTER] Select",
                 GetScreenWidth()/2 - 200, GetScreenHeight()-60, 18, LIGHTGRAY);

        EndDrawing();
    }
    return 2;
}




// void ViewScoresScreen(const string &user) {
//     vector<string> lines = LoadLines(SCORES_FILE);
//     vector<string> userlines;
//     for (auto &l : lines) {
//         if (l.rfind(user + ",", 0) == 0) userlines.push_back(l);
//     }

//     while (!WindowShouldClose()) {
//         if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) break;

//         BeginDrawing();
//         ClearBackground(BLACK);

//         DrawText("Your Scores (user,score,mode)", 30, 30, 22, YELLOW);

//         int y = 80;
//         if (userlines.empty()) {
//             DrawText("No scores saved yet.", 40, y, 20, LIGHTGRAY);
//         } else {
//             for (auto &ln : userlines) {
//                 DrawText(ln.c_str(), 40, y, 20, RAYWHITE);
//                 y += 28;
//                 if (y > GetScreenHeight() - 60) break;
//             }
//         }

//         DrawText("[ENTER]/[ESC] Back",
//                  GetScreenWidth() - 180, GetScreenHeight() - 40,
//                  18, LIGHTGRAY);

//         EndDrawing();
//     }
// }




// void ViewScoresScreen(const string &user) {
//     vector<string> lines = LoadLines(SCORES_FILE);
//     vector<string> userlines;

//     // FIXED FILTER:
//     for (auto &l : lines) {
//         if (l.find(user + ",") != string::npos)   // <-- FIXED
//             userlines.push_back(l);
//     }

//     while (!WindowShouldClose()) {
//         if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) break;

//         BeginDrawing();
//         ClearBackground(BLACK);

//         DrawText("Your Scores (user,score,mode)", 30, 30, 22, YELLOW);

//         int y = 80;

//         if (userlines.empty()) {
//             DrawText("No scores saved yet.", 40, y, 20, LIGHTGRAY);
//         } 
//         else {
//             for (auto &ln : userlines) {
//                 DrawText(ln.c_str(), 40, y, 20, RAYWHITE);
//                 y += 28;
//                 if (y > GetScreenHeight() - 60) break;
//             }
//         }

//         DrawText("[ENTER]/[ESC] Back",
//                  GetScreenWidth() - 180, GetScreenHeight() - 40,
//                  18, LIGHTGRAY);

//         EndDrawing();
//     }
// }




// void ViewScoresScreen(const string &user) {

//     vector<string> lines = LoadLines(SCORES_FILE);
//     vector<string> userlines;

//     // Correct matching: line must START with "username,"
//     string prefix = user + ",";

//     for (auto &l : lines) {
//         if (l.rfind(prefix, 0) == 0) {   // rfind(prefix, 0) means "starts with prefix"
//             userlines.push_back(l);
//         }
//     }

//     while (!WindowShouldClose()) {
//         if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE))
//             break;

//         BeginDrawing();
//         ClearBackground(BLACK);

//         DrawText("Your Scores:", 30, 30, 26, YELLOW);

//         int y = 80;

//         if (userlines.empty()) {
//             DrawText("No scores found for this user.", 40, y, 20, LIGHTGRAY);
//         } else {
//             for (auto &ln : userlines) {
//                 DrawText(ln.c_str(), 40, y, 20, RAYWHITE);
//                 y += 28;
//                 if (y > GetScreenHeight() - 60) break;
//             }
//         }

//         DrawText("[ENTER]/[ESC] Back",
//                  GetScreenWidth() - 160, GetScreenHeight() - 40,
//                  18, LIGHTGRAY);

//         EndDrawing();
//     }
// }




void ViewScoresScreen(const string &loggedUser) {
    // Resize window to menu size
    SetWindowSize(900, 800);

    vector<ScoreEntry> scores = LoadAllScores();

    while (!WindowShouldClose()) {

        if (IsKeyPressed(KEY_ESCAPE)) return;

        BeginDrawing();
        ClearBackground(BLACK);

        DrawText("SCORES", 360, 40, 40, YELLOW);
        DrawText(TextFormat("User: %s", loggedUser.c_str()), 40, 120, 28, GREEN);

        int y = 180;
        int found = 0;

        for (auto &s : scores) {
            if (s.user == loggedUser) {
                DrawText(TextFormat("%s   |   %s   |   %d",
                                    s.user.c_str(), s.mode.c_str(), s.score),
                                    80, y, 26, RAYWHITE);
                y += 40;
                found++;
            }
        }

        if (found == 0) {
            DrawText("No scores recorded yet!", 80, 200, 30, RED);
        }

        DrawText("Press ESC to return", 300, 740, 24, LIGHTGRAY);

        EndDrawing();
    }
}





// -------------------------- Racing (TurboARacing3D) --------------------------
// --- CONFIG ---
static const int SCREEN_W = 1280;
static const int SCREEN_H = 720;

static const int NUM_LANES = 4;
static const float LANE_WIDTH = 3.0f;
static const float ROAD_WIDTH = NUM_LANES * LANE_WIDTH;
static const float ROAD_HALF = ROAD_WIDTH * 0.5f;

static const float SEGMENT_LEN = 8.0f;
static const int SEGMENTS_AHEAD = 260;

static const float GOAL_DISTANCE = 1200.0f;

static const float PLAYER_MAX_SPEED = 60.0f;
static const float PLAYER_ACCEL = 40.0f;
static const float PLAYER_BRAKE = 70.0f;
static const float COAST_DECAY = 12.0f;

static const float CAMERA_LERP = 0.12f;
static const float CAMERA_HEIGHT = 6.0f;
static const float CAMERA_BACK = 14.0f;

// --- TYPES ---
enum VehicleType { VT_CAR = 0, VT_BUS = 1 };

struct Traffic {
    VehicleType type;
    int lane;
    float worldZ;
    float speed;
    float length;
    float width;
    Color color;
    bool scored;
};

struct Racer {
    int lane;
    float x;
    float speed;
    Color color;
    bool spinning;
    float spinTimer;
};

static Camera3D camera3d;

static Racer playerRacer;
static Racer enemyRacer;
static vector<Traffic> traffics;

static float worldOffsetZ = 0.0f;
static float distanceTravelled = 0.0f;

static int scoreValue = 0;
static bool raceStarted = false;
static int countdownVal = 3;
static float countdownTimer = 0.0f;
static bool raceFinished = false;
static bool crashed = false;

static float cameraShake = 0.0f;
static float roadNoiseSeed = 0.0f;

static Texture2D texPlayer = {0};
static Texture2D texEnemy = {0};
static Texture2D texTrafficCar = {0};
static Texture2D texBus = {0};
static Texture2D texRoad = {0};
static bool texPlayerLoaded=false, texEnemyLoaded=false, texTrafficLoaded=false, texBusLoaded=false, texRoadLoaded=false;

// speed multiplier set by mode
static float speedMultiplier = 1.0f;

// helpers
static inline float laneX(int lane) {
    return -ROAD_HALF + LANE_WIDTH * 0.5f + lane * LANE_WIDTH;
}
static inline int ClampI(int v, int a, int b) { return (v < a ? a : (v > b ? b : v)); }
static inline float ClampF(float v, float a, float b) { return (v < a ? a : (v > b ? b : v)); }
static float RandF(float a, float b) { return a + (float)GetRandomValue(0,10000)/10000.0f*(b-a); }
static string fmtf(float v, int p=1){ std::ostringstream o; o<<std::fixed<<std::setprecision(p)<<v; return o.str(); }

// road + decor
void InitHighQualityRoad() {
    roadNoiseSeed = (float)GetRandomValue(0,10000) * 0.001f;
}
static float RoadNoise(float x) {
    return (sinf(x*0.03f + roadNoiseSeed) * 0.06f) + (cosf(x*0.017f + roadNoiseSeed*1.7f) * 0.03f);
}
void DrawLampPost(float x, float z) {
    DrawCylinder((Vector3){x, 1.2f, z}, 0.06f, 0.06f, 2.2f, 8, (Color){100,60,40,255});
    DrawCube((Vector3){x, 2.35f, z + 0.6f}, 0.36f, 0.12f, 0.6f, (Color){230,220,160,255});
    DrawSphere((Vector3){x,2.35f,z+0.9f}, 0.06f, Fade(YELLOW, 0.12f));
}
void DrawTreeBillboard(float x, float z, float scale = 1.0f) {
    DrawCube((Vector3){x, 1.2f * scale, z}, 0.12f, 1.8f*scale, 0.02f, (Color){80,50,30,255});
    DrawSphere((Vector3){x, 2.3f*scale, z}, 0.9f*scale, (Color){50,150,70,255});
}

void DrawHighQualityRoad(float playerZ, float worldOffsetZ_local) {
    const float roadHalfWidth = ROAD_WIDTH * 0.5f;
    const int SEGMENTS = SEGMENTS_AHEAD;
    const float SEG_LEN = SEGMENT_LEN;

    DrawPlane((Vector3){0.0f, -0.6f, playerZ + SEG_LEN*8}, (Vector2){4000.0f, 4000.0f}, (Color){84,160,72,255});

    for (int s = -8; s < SEGMENTS; ++s) {
        float segZ = playerZ + (s * SEG_LEN) - fmodf(worldOffsetZ_local, SEG_LEN);
        float h = RoadNoise((float)s);
        Vector3 center = {0.0f, h, segZ};

        Color asphalt = (s % 3 == 0) ? (Color){46,46,46,255} : (Color){52,52,52,255};
        DrawCube(center, ROAD_WIDTH + 2.0f, 0.03f, SEG_LEN, asphalt);

        DrawCube((Vector3){0.0f, h + 0.01f, segZ}, ROAD_WIDTH * 0.9f, 0.018f, SEG_LEN * 0.9f, Fade((Color){36,36,36,255}, 0.92f));

        for (int li = 1; li < NUM_LANES; ++li) {
            float lx = -ROAD_WIDTH/2.0f + li * LANE_WIDTH;
            int dashCount = 2;
            float dashLen = SEG_LEN / (float)dashCount * 0.5f;
            float gapLen  = SEG_LEN / (float)dashCount * 0.5f;
            float startZ = segZ - SEG_LEN/2.0f + 0.2f;
            for (int d=0; d<dashCount; ++d) {
                if (((s + d) % 2) == 0) {
                    DrawCube((Vector3){lx, h + 0.035f, startZ + d*(dashLen+gapLen)}, 0.18f, 0.02f, dashLen, Fade(RAYWHITE, 0.95f));
                }
            }
        }

        if ((s % 2) == 0) {
            DrawCube((Vector3){-roadHalfWidth - 0.35f, h + 0.02f, segZ}, 0.6f, 0.02f, SEG_LEN*0.5f, RED);
            DrawCube((Vector3){ roadHalfWidth + 0.35f, h + 0.02f, segZ}, 0.6f, 0.02f, SEG_LEN*0.5f, RED);
        } else {
            DrawCube((Vector3){-roadHalfWidth - 0.35f, h + 0.02f, segZ}, 0.6f, 0.02f, SEG_LEN*0.5f, WHITE);
            DrawCube((Vector3){ roadHalfWidth + 0.35f, h + 0.02f, segZ}, 0.6f, 0.02f, SEG_LEN*0.5f, WHITE);
        }

        if ((s % 4) == 0) {
            DrawCube((Vector3){-roadHalfWidth - 0.9f, h + 0.45f, segZ}, 0.2f, 0.9f, 0.6f, (Color){190,190,190,255});
            DrawCube((Vector3){ roadHalfWidth + 0.9f, h + 0.45f, segZ}, 0.2f, 0.9f, 0.6f, (Color){190,190,190,255});
        }

        if ((s % 6) == 0) {
            DrawLampPost(-roadHalfWidth - 3.0f, segZ + SEG_LEN*0.2f);
            DrawLampPost( roadHalfWidth + 3.0f, segZ + SEG_LEN*0.2f);
        }

        if ((s % 9) == 0) {
            DrawTreeBillboard(-roadHalfWidth - 5.0f, segZ + SEG_LEN*0.5f, 1.0f + (s%3)*0.1f);
            DrawTreeBillboard( roadHalfWidth + 5.0f, segZ - SEG_LEN*0.3f, 0.9f);
        }
    }
}

// Init and Unload - note: InitGame accepts speed multiplier by setting global
void InitGame() {
    SetRandomSeed((unsigned)time(NULL));
    InitHighQualityRoad();

    // player
    playerRacer.lane = 1;
    playerRacer.x = laneX(playerRacer.lane);
    playerRacer.speed = 0.0f;
    playerRacer.color = BLUE;
    playerRacer.spinning = false;
    playerRacer.spinTimer = 0.0f;

    // enemy (racer) - optional competitor
    enemyRacer.lane = 2;
    enemyRacer.x = laneX(enemyRacer.lane);
    // base speed scaled by speedMultiplier (will be adjusted dynamically in UpdateEnemyAI)
    enemyRacer.speed = 28.0f * speedMultiplier;
    enemyRacer.color = MAROON;
    enemyRacer.spinning = false;
    enemyRacer.spinTimer = 0.0f;

    worldOffsetZ = 0.0f;
    distanceTravelled = 0.0f;
    scoreValue = 0;
    raceStarted = false;
    countdownVal = 3;
    countdownTimer = 0.0f;
    raceFinished = false;
    crashed = false;
    cameraShake = 0.0f;

    traffics.clear();
    for (int i=0;i<14;i++) {
        Traffic t;
        t.type = (GetRandomValue(0,6) == 0) ? VT_BUS : VT_CAR;
        t.lane = GetRandomValue(0, NUM_LANES-1);
        t.worldZ = worldOffsetZ + 80.0f + i * 40.0f + RandF(0.0f, 60.0f);
        if (t.type == VT_BUS) { t.length = 12.0f + GetRandomValue(0,4); t.width = 2.8f; t.speed = (10.0f + GetRandomValue(0,8)) * speedMultiplier; t.color = ORANGE; }
        else { t.length = 3.6f + GetRandomValue(0,3); t.width = 1.8f; t.speed = (12.0f + GetRandomValue(0,12)) * speedMultiplier; t.color = YELLOW; }
        t.scored = false;
        traffics.push_back(t);
    }

    // camera initial (camera3d global)
    camera3d.position = { playerRacer.x, CAMERA_HEIGHT, /* camera behind player in world coords */ 3.0f - CAMERA_BACK };
    camera3d.target = { playerRacer.x, 0.9f, 3.0f };
    camera3d.up = {0,1,0};
    camera3d.fovy = 60.0f;
    camera3d.projection = CAMERA_PERSPECTIVE;

    // optionally load textures if present
    if (FileExists("player_car.png"))  { texPlayer = LoadTexture("player_car.png"); texPlayerLoaded = true; }
    if (FileExists("enemy_car.png"))   { texEnemy  = LoadTexture("enemy_car.png");  texEnemyLoaded = true; }
    if (FileExists("traffic_car.png")) { texTrafficCar = LoadTexture("traffic_car.png"); texTrafficLoaded = true; }
    if (FileExists("bus.png"))         { texBus = LoadTexture("bus.png"); texBusLoaded = true; }
    if (FileExists("road_texture.png")){ texRoad = LoadTexture("road_texture.png"); texRoadLoaded = true; }
}

void UnloadGame() {
    if (texPlayerLoaded) UnloadTexture(texPlayer);
    if (texEnemyLoaded) UnloadTexture(texEnemy);
    if (texTrafficLoaded) UnloadTexture(texTrafficCar);
    if (texBusLoaded) UnloadTexture(texBus);
    if (texRoadLoaded) UnloadTexture(texRoad);
}

void SpawnTrafficIfNeeded() {
    if ((int)traffics.size() < 20 && GetRandomValue(0,100) < 6) {
        Traffic t;
        t.type = (GetRandomValue(0,6) == 0) ? VT_BUS : VT_CAR;
        t.lane = GetRandomValue(0, NUM_LANES-1);
        t.worldZ = worldOffsetZ + 400.0f + GetRandomValue(0, 600);
        if (t.type == VT_BUS) { t.length = 12.0f + GetRandomValue(0,4); t.width = 2.8f; t.speed = (10.0f + GetRandomValue(0,8)) * speedMultiplier; t.color = ORANGE; }
        else { t.length = 3.6f + GetRandomValue(0,3); t.width = 1.8f; t.speed = (12.0f + GetRandomValue(0,12)) * speedMultiplier; t.color = YELLOW; }
        t.scored = false;
        traffics.push_back(t);
    }
}

void UpdateTraffic(float dt) {
    for (auto &t : traffics) {
        t.worldZ += t.speed * dt;
        if (t.worldZ > worldOffsetZ + 2000.0f) {
            t.worldZ = worldOffsetZ + 400.0f + RandF(0.0f, 800.0f);
            t.lane = GetRandomValue(0, NUM_LANES-1);
            t.scored = false;
        }
        if (!t.scored && (t.worldZ < worldOffsetZ - 1.0f)) {
            scoreValue += (t.type == VT_BUS ? 6 : 3);
            t.scored = true;
        }
        if (!crashed && t.lane == playerRacer.lane) {
            float relAhead = t.worldZ - worldOffsetZ;
            if (relAhead > 0.2f && relAhead < 6.0f) {
                crashed = true;
                playerRacer.spinning = true;
                playerRacer.spinTimer = 1.2f;
                cameraShake = 1.2f;
                playerRacer.speed *= 0.2f;
            }
        }
    }
    SpawnTrafficIfNeeded();
}

void UpdateEnemyAI(float dt) {
    if (!raceStarted || raceFinished || crashed) return;

    float target = (30.0f + GetRandomValue(-5, 10)) * speedMultiplier;
    if (enemyRacer.speed < target) enemyRacer.speed += 10.0f * dt;
    else enemyRacer.speed -= 4.0f * dt;
    enemyRacer.speed = ClampF(enemyRacer.speed, 12.0f * speedMultiplier, 45.0f * speedMultiplier);

    enemyRacer.x += (laneX(enemyRacer.lane) - enemyRacer.x)
                    * ClampF(8.0f * dt, 0.0f, 1.0f);
}

void UpdatePlayer(float dt) {
    if (!raceStarted || raceFinished || crashed) return;

    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
        playerRacer.speed += PLAYER_ACCEL * dt;
        if (playerRacer.speed > PLAYER_MAX_SPEED) playerRacer.speed = PLAYER_MAX_SPEED;
    } else {
        playerRacer.speed -= COAST_DECAY * dt;
        if (playerRacer.speed < 0.0f) playerRacer.speed = 0.0f;
    }
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
        playerRacer.speed -= PLAYER_BRAKE * dt;
        if (playerRacer.speed < 0.0f) playerRacer.speed = 0.0f;
    }

    if (IsKeyPressed(KEY_COMMA) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
        playerRacer.lane = ClampI(playerRacer.lane - 1, 0, NUM_LANES-1);
    }
    if (IsKeyPressed(KEY_PERIOD) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        playerRacer.lane = ClampI(playerRacer.lane + 1, 0, NUM_LANES-1);
    }

    float targetX = laneX(playerRacer.lane);
    playerRacer.x += (targetX - playerRacer.x) * ClampF(12.0f * dt, 0.0f, 1.0f);

    worldOffsetZ += playerRacer.speed * dt;
    distanceTravelled += playerRacer.speed * dt;

    if (playerRacer.x < -ROAD_HALF - 0.5f || playerRacer.x > ROAD_HALF + 0.5f) {
        crashed = true;
        playerRacer.spinning = true;
        playerRacer.spinTimer = 1.2f;
        cameraShake = 1.2f;
        playerRacer.speed *= 0.2f;
    }
}

// draw helpers (traffic + racer)
void DrawTrafficMesh(const Traffic &t) {
    float drawZ = 3.0f + (t.worldZ - worldOffsetZ);
    Vector3 pos = { laneX(t.lane), 0.9f, drawZ };

    if (t.type == VT_BUS && texBusLoaded) {
        DrawBillboard(camera3d, texBus, pos, t.length * 0.6f, WHITE);
        return;
    } else if (t.type == VT_CAR && texTrafficLoaded) {
        DrawBillboard(camera3d, texTrafficCar, pos, t.length * 0.32f, WHITE);
        return;
    }

    float bodyW = t.width;
    float bodyL = t.length;
    float baseY  = 0.6f;
    Color bodyCol = t.color;
    Color glassCol = (Color){130,180,220,200};
    Color trimCol  = (Color){40,40,40,255};
    Color wheelCol = BLACK;

    if (t.type == VT_CAR) {
        float carH = 0.9f;
        Vector3 bodyPos = { pos.x, baseY, pos.z };
        DrawCube(bodyPos, bodyW, carH * 0.65f, bodyL * 0.92f, bodyCol);

        Vector3 cabin = { pos.x, baseY + 0.45f, pos.z - bodyL*0.08f };
        DrawCube(cabin, bodyW * 0.72f, carH * 0.6f, bodyL * 0.44f, bodyCol);
        Vector3 wind = { pos.x, baseY + 0.56f, pos.z - bodyL*0.28f };
        DrawCube(wind, bodyW * 0.68f, 0.02f, bodyL * 0.18f, glassCol);

        Vector3 spoiler = { pos.x, baseY + 0.48f, pos.z + bodyL*0.32f };
        DrawCube(spoiler, bodyW * 0.5f, 0.06f, bodyL * 0.06f, trimCol);

        Vector3 frontB = { pos.x, baseY + 0.12f, pos.z - bodyL*0.5f + 0.12f };
        Vector3 rearB  = { pos.x, baseY + 0.12f, pos.z + bodyL*0.5f - 0.12f };
        DrawCube(frontB, bodyW * 0.9f, 0.18f, 0.08f, trimCol);
        DrawCube(rearB,  bodyW * 0.9f, 0.18f, 0.08f, trimCol);

        Vector3 hlL = { pos.x - bodyW*0.28f, baseY + 0.22f, pos.z - bodyL*0.55f + 0.08f };
        Vector3 hlR = { pos.x + bodyW*0.28f, baseY + 0.22f, pos.z - bodyL*0.55f + 0.08f };
        DrawSphere(hlL, 0.06f, (Color){255,240,180,255});
        DrawSphere(hlR, 0.06f, (Color){255,240,180,255});

        float wheelRadius = ClampF(bodyW * 0.18f, 0.12f, 0.30f);
        float wheelWidth  = ClampF(bodyL * 0.12f, 0.08f, 0.22f);
        float wheelY = 0.18f;
        float wheelX = bodyW * 0.48f;
        float wheelFrontZ = pos.z - bodyL*0.28f;
        float wheelRearZ  = pos.z + bodyL*0.28f;

        DrawCylinder((Vector3){pos.x - wheelX, wheelY, wheelFrontZ}, wheelRadius, wheelRadius, wheelWidth, 12, wheelCol);
        DrawCylinder((Vector3){pos.x + wheelX, wheelY, wheelFrontZ}, wheelRadius, wheelRadius, wheelWidth, 12, wheelCol);
        DrawCylinder((Vector3){pos.x - wheelX, wheelY, wheelRearZ},  wheelRadius, wheelRadius, wheelWidth, 12, wheelCol);
        DrawCylinder((Vector3){pos.x + wheelX, wheelY, wheelRearZ},  wheelRadius, wheelRadius, wheelWidth, 12, wheelCol);

        Vector3 ml = { pos.x - bodyW*0.62f, baseY + 0.42f, pos.z - bodyL*0.08f };
        Vector3 mr = { pos.x + bodyW*0.62f, baseY + 0.42f, pos.z - bodyL*0.08f };
        DrawCube(ml, 0.10f, 0.04f, 0.14f, trimCol);
        DrawCube(mr, 0.10f, 0.04f, 0.14f, trimCol);
    }
    else {
        float busW = bodyW * 1.05f;
        float busH = 1.6f;
        float busL = bodyL;
        Vector3 busPos = { pos.x, baseY + 0.5f, pos.z };
        DrawCube(busPos, busW, busH, busL, bodyCol);

        Vector3 roof = { pos.x, baseY + 1.05f, pos.z };
        DrawCube(roof, busW * 0.96f, 0.2f, busL * 0.9f, (Color){200,200,200,255});

        int windowCount = ClampI((int)(busL / 2.2f), 3, 10);
        float windowW = busL * 0.85f / (float)windowCount;
        float windowH = 0.4f;
        float startZ = pos.z - busL*0.42f + windowW*0.5f;
        for (int i = 0; i < windowCount; ++i) {
            float wz = startZ + i * windowW;
            Vector3 winL = { pos.x - busW*0.52f, baseY + 0.55f, wz };
            DrawCube(winL, 0.02f, windowH, windowW*0.86f, glassCol);
            Vector3 winR = { pos.x + busW*0.52f, baseY + 0.55f, wz };
            DrawCube(winR, 0.02f, windowH, windowW*0.86f, glassCol);
        }

        Vector3 fwind = { pos.x, baseY + 0.7f, pos.z - busL*0.48f };
        DrawCube(fwind, busW * 0.92f, 0.02f, busL * 0.12f, glassCol);

        Vector3 fhL = { pos.x - busW*0.28f, baseY + 0.28f, pos.z - busL*0.55f + 0.08f };
        Vector3 fhR = { pos.x + busW*0.28f, baseY + 0.28f, pos.z - busL*0.55f + 0.08f };
        DrawSphere(fhL, 0.08f, (Color){255,240,180,255});
        DrawSphere(fhR, 0.08f, (Color){255,240,180,255});
        Vector3 thL = { pos.x - busW*0.28f, baseY + 0.28f, pos.z + busL*0.55f - 0.08f };
        Vector3 thR = { pos.x + busW*0.28f, baseY + 0.28f, pos.z + busL*0.55f - 0.08f };
        DrawSphere(thL, 0.07f, RED);
        DrawSphere(thR, 0.07f, RED);

        float wheelRadius = ClampF(busW * 0.2f, 0.18f, 0.34f);
        float wheelWidth  = ClampF(busL * 0.12f, 0.12f, 0.30f);
        float wheelY = 0.18f;
        float wheelX = busW * 0.62f;
        float frontZ = pos.z - busL*0.35f;
        float midZ   = pos.z + 0.0f;
        float rearZ  = pos.z + busL*0.35f;

        DrawCylinder((Vector3){pos.x - wheelX, wheelY, frontZ}, wheelRadius, wheelRadius, wheelWidth, 12, wheelCol);
        DrawCylinder((Vector3){pos.x + wheelX, wheelY, frontZ}, wheelRadius, wheelRadius, wheelWidth, 12, wheelCol);
        DrawCylinder((Vector3){pos.x - wheelX, wheelY, midZ},   wheelRadius, wheelRadius, wheelWidth, 12, wheelCol);
        DrawCylinder((Vector3){pos.x + wheelX, wheelY, midZ},   wheelRadius, wheelRadius, wheelWidth, 12, wheelCol);
        DrawCylinder((Vector3){pos.x - wheelX, wheelY, rearZ},  wheelRadius, wheelRadius, wheelWidth, 12, wheelCol);
        DrawCylinder((Vector3){pos.x + wheelX, wheelY, rearZ},  wheelRadius, wheelRadius, wheelWidth, 12, wheelCol);

        Vector3 door = { pos.x + busW*0.52f - 0.06f, baseY - 0.02f, pos.z + busL*0.02f };
        DrawCube(door, 0.04f, 0.9f, busL * 0.28f, (Color){220,220,220,255});
    }
}

void DrawRacerMesh(const Racer &r, float relZ, bool isPlayer) {
    Vector3 pos = { r.x, 1.22f, relZ };

    if (isPlayer && texPlayerLoaded) {
        DrawBillboard(camera3d, texPlayer, pos, 3.0f, WHITE);
    }
    else if (!isPlayer && texEnemyLoaded) {
        DrawBillboard(camera3d, texEnemy, pos, 3.0f, WHITE);
    }
    else {
        DrawCube(pos, 2.2f, 1.0f, 3.2f, r.color);
    }

    float wheelY = 0.42f;
    float wheelX  = 0.38f;
    float rearZ   = -0.62f;
    float frontZ  =  0.48f;
    float wheelRadius = 0.20f;
    float wheelWidth  = 0.14f;

    DrawCylinder((Vector3){pos.x - wheelX, wheelY, pos.z + frontZ},
                 wheelRadius, wheelRadius, wheelWidth, 12, BLACK);
    DrawCylinder((Vector3){pos.x + wheelX, wheelY, pos.z + frontZ},
                 wheelRadius, wheelRadius, wheelWidth, 12, BLACK);
}

// ---------------- RunRacingGame wrapper ----------------
// Returns final score (int) and saves internally
int RunRacingGame(const string &user, const string &modeName, float modeSpeedMultiplier) {
    // set global speed multiplier
    speedMultiplier = modeSpeedMultiplier;

    // Resize window to racing resolution (keeps same window)
    SetWindowSize(SCREEN_W, SCREEN_H);
    SetWindowTitle("TurboARacing3D — Full");

    InitGame();

    float enemyAbsZ = worldOffsetZ + 220.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Input: reset & quit
        if (IsKeyPressed(KEY_R)) {
            UnloadGame();
            InitGame();
            enemyAbsZ = worldOffsetZ + 220.0f;
        }
        if (IsKeyPressed(KEY_ESCAPE)) {
            break;
        }

        // Countdown before race start
        if (!raceStarted && !crashed && !raceFinished) {
            countdownTimer += dt;
            if (countdownTimer >= 1.0f) {
                countdownTimer = 0.0f;
                countdownVal--;
                if (countdownVal < 0) {
                    raceStarted = true;
                }
            }
        }

        // Update player & AI & traffic
        UpdatePlayer(dt);
        UpdateTraffic(dt);
        UpdateEnemyAI(dt);

        if (raceStarted && !crashed && !raceFinished) {
            enemyAbsZ += enemyRacer.speed * dt;
            if (enemyAbsZ > worldOffsetZ + 2000.0f) enemyAbsZ = worldOffsetZ + 400.0f + RandF(0.0f,800.0f);
        }

        // Finish detection
        if (!raceFinished && distanceTravelled >= GOAL_DISTANCE) {
            raceFinished = true;
            raceStarted = false;
        }

        // camera smoothing and shake
        Vector3 camPos = { playerRacer.x, CAMERA_HEIGHT, 3.0f - CAMERA_BACK };
        Vector3 camTarget = { playerRacer.x, 0.9f, 3.0f };
        float sx = 0.0f, sy = 0.0f, sz = 0.0f;
        if (cameraShake > 0.001f) {
            sx = RandF(-cameraShake, cameraShake)*0.3f;
            sy = RandF(-cameraShake, cameraShake)*0.15f;
            sz = RandF(-cameraShake, cameraShake)*0.3f;
            cameraShake -= dt * 0.9f;
            if (cameraShake < 0.0f) cameraShake = 0.0f;
        }
        camera3d.position.x += (camPos.x - camera3d.position.x) * CAMERA_LERP + sx;
        camera3d.position.y += (camPos.y - camera3d.position.y) * CAMERA_LERP + sy;
        camera3d.position.z += (camPos.z - camera3d.position.z) * CAMERA_LERP + sz;
        camera3d.target.x += (camTarget.x - camera3d.target.x) * CAMERA_LERP;
        camera3d.target.y += (camTarget.y - camera3d.target.y) * CAMERA_LERP;
        camera3d.target.z += (camTarget.z - camera3d.target.z) * CAMERA_LERP;

        // DRAW
        BeginDrawing();
        ClearBackground((Color){135,206,235,255});

        BeginMode3D(camera3d);

        DrawHighQualityRoad(3.0f, worldOffsetZ);

        float finishWorldZ = worldOffsetZ + GOAL_DISTANCE;
        float finishDrawZ = 3.0f + (finishWorldZ - worldOffsetZ);
        DrawCube((Vector3){0.0f, 0.2f, finishDrawZ}, ROAD_WIDTH + 1.0f, 0.3f, 1.0f, RED);
        DrawText("FINISH", (int)(GetScreenWidth()/2 - MeasureText("FINISH", 30)/2), 36, 30, BLACK);

        for (auto &t : traffics) DrawTrafficMesh(t);

        float enemyDrawZ = 3.0f + (enemyAbsZ - worldOffsetZ);
        DrawRacerMesh(enemyRacer, enemyDrawZ, false);

        DrawRacerMesh(playerRacer, 3.0f, true);

        EndMode3D();

        DrawRectangle(10,10,420,110, Fade(BLACK, 0.35f));
        DrawText(TextFormat("Speed: %.1f", playerRacer.speed), 22, 16, 18, RAYWHITE);
        DrawText(TextFormat("Distance: %.0f / %.0f", distanceTravelled, GOAL_DISTANCE), 22, 44, 18, RAYWHITE);
        DrawText(TextFormat("Score: %d", scoreValue), 22, 72, 18, GOLD);

        if (!raceStarted && !crashed && !raceFinished) {
            if (countdownVal > 0) {
                DrawText(TextFormat("%d", countdownVal), GetScreenWidth()/2 - MeasureText("0",140)/2, GetScreenHeight()/2 - 80, 140, RED);
            } else {
                DrawText("GO!", GetScreenWidth()/2 - MeasureText("GO!",140)/2, GetScreenHeight()/2 - 80, 140, GREEN);
            }
        }

        if (crashed) {
            DrawRectangle(0, GetScreenHeight()/2 - 40, GetScreenWidth(), 80, Fade(BLACK, 0.6f));
            DrawText("CRASHED! Press R to Retry or ESC to Quit", GetScreenWidth()/2 - MeasureText("CRASHED! Press R to Retry or ESC to Quit", 20)/2, GetScreenHeight()/2 - 8, 20, RAYWHITE);
        }

        if (raceFinished) {
            DrawRectangle(0, GetScreenHeight()/2 - 80, GetScreenWidth(), 160, Fade(WHITE, 0.9f));
            DrawText("RACE FINISHED!", GetScreenWidth()/2 - MeasureText("RACE FINISHED!", 40)/2, GetScreenHeight()/2 - 28, 40, BLACK);
            DrawText("Press R to play again or ESC to exit", GetScreenWidth()/2 - MeasureText("Press R to play again or ESC to exit", 18)/2, GetScreenHeight()/2 + 18, 18, DARKGRAY);
        }

        EndDrawing();

        // Save score & exit to menu after race finishes (once)
     // SCORE SAVE LOGIC (Finish OR Crash)
// FINAL SCORE SAVE LOGIC (Finish OR Crash)
if (raceFinished || crashed) {

    // Always save actual scoreValue
    SaveScoreToFile(user, scoreValue, modeName);

    ShowPopup(TextFormat("Score Saved: %d", scoreValue), GREEN, 1.0f);

    break;
}


    }

    UnloadGame();

    // restore window to menu-ish size (keeps same window)
    SetWindowSize(900, 800);
    SetWindowTitle("Menu System With Difficulty Modes");

    return scoreValue;
}

// ---------------- Main: Menu -> Mode -> Run race ----------------
// int main() {
//     // initialize window to menu size (we will resize when playing)
//     InitWindow(900, 800, "Menu System With Difficulty Modes");
//     SetTargetFPS(60);

//     srand((unsigned)time(nullptr));

//     while (!WindowShouldClose()) {

//         int choice = MainMenuScreen();

//         if (choice == 0) {
//             string loggedUser;
//             if (ScreenLogin(loggedUser)) {
//                 // Mode menu loop
//                 bool back = false;
//                 while (!back && !WindowShouldClose()) {
//                     const char *modes[] = {
//                         "Easy Mode",
//                         "Medium Mode",
//                         "Hard Mode",
//                         "View Scores",
//                         "Logout"
//                     };
//                     int sel = 0;
//                     const int count = 5;

//                     // Simple menu loop for mode selection (single-key navigation like before)
//                     // We'll show it and allow selection. This re-uses ModeMenu() behavior but inline so we can directly start race.
//                     bool inModeMenu = true;
//                     while (inModeMenu && !WindowShouldClose()) {
//                         if (IsKeyPressed(KEY_DOWN)) sel = (sel + 1) % count;
//                         if (IsKeyPressed(KEY_UP))   sel = (sel + count - 1) % count;

//                         if (IsKeyPressed(KEY_ENTER)) {
//                             if (sel == 0) {
//                                 ShowPopup("Easy Mode Selected!", GREEN);
//                                 // set speeds and run game
//                                 RunRacingGame(loggedUser, "Easy", 1.0f);
//                             } else if (sel == 1) {
//                                 ShowPopup("Medium Mode Selected!", YELLOW);
//                                 RunRacingGame(loggedUser, "Medium", 1.6f);
//                             } else if (sel == 2) {
//                                 ShowPopup("Hard Mode Selected!", RED);
//                                 RunRacingGame(loggedUser, "Hard", 2.2f);
//                             } else if (sel == 3) {
//                                 ViewScoresScreen(loggedUser);
//                             } else if (sel == 4) {
//                                 inModeMenu = false;
//                                 back = true;
//                             }
//                         }

//                         BeginDrawing();
//                         ClearBackground(BLACK);
//                         DrawText(TextFormat("Welcome, %s", loggedUser.c_str()), 40, 30, 22, LIGHTGRAY);
//                         DrawText("MODE MENU", GetScreenWidth()/2 - 120, 80, 32, YELLOW);

//                         for (int i = 0; i < count; ++i) {
//                             DrawText(modes[i],
//                                      GetScreenWidth()/2 - 80,
//                                      160 + i * 60,
//                                      30,
//                                      (i == sel ? GREEN : RAYWHITE));
//                         }

//                         DrawText("[UP/DOWN] Navigate   [ENTER] Select   [ESC] Back",
//                                  40, GetScreenHeight() - 50, 18, LIGHTGRAY);

//                         EndDrawing();

//                         if (IsKeyPressed(KEY_ESCAPE)) { inModeMenu = false; back = true; }
//                     } // end mode menu
//                 } // end while back
//             }
//         } else if (choice == 1) {
//             string created;
//             if (ScreenSignUp(created)) {
//                 string loggedUser;
//                 if (ScreenLogin(loggedUser, created)) {
//                     // goto mode menu directly after signup
//                     RunRacingGame(loggedUser, "Easy", 1.0f); // optionally auto-run easy or show mode menu; we'll show menu:
//                     // In this code we simply re-loop to MainMenu which will allow Login -> Mode selection
//                 }
//             }
//         } else {
//             break;
//         }
//     }

//     CloseWindow();
//     return 0;
// }


// ---------------- Main: Menu -> Mode -> Run race ----------------
int main() {
    // Menu-size window first
    InitWindow(900, 800, "Menu System With Difficulty Modes");
    SetTargetFPS(60);

    srand((unsigned)time(nullptr));

    while (!WindowShouldClose()) {

        int choice = MainMenuScreen();   // Login / SignUp

        // ---------------- LOGIN ----------------
        if (choice == 0) {
            string loggedUser;

            if (ScreenLogin(loggedUser)) {

                bool back = false;

                while (!back && !WindowShouldClose()) {

                    const char* modes[] = {
                        "Easy Mode",
                        "Medium Mode",
                        "Hard Mode",
                        "View Scores",
                        "Logout"
                    };
                    const int count = 5;
                    int sel = 0;

                    bool inModeMenu = true;

                    while (inModeMenu && !WindowShouldClose()) {

                        // navigation
                        if (IsKeyPressed(KEY_DOWN)) sel = (sel + 1) % count;
                        if (IsKeyPressed(KEY_UP))   sel = (sel + count - 1) % count;

                        // selection
                        if (IsKeyPressed(KEY_ENTER)) {

                            // EASY
                            if (sel == 0) {
                                ShowPopup("Easy Mode Selected!", GREEN);
                                RunRacingGame(loggedUser, "Easy", 1.0f);
                            }
                            // MEDIUM
                            else if (sel == 1) {
                                ShowPopup("Medium Mode Selected!", YELLOW);
                                RunRacingGame(loggedUser, "Medium", 1.6f);
                            }
                            // HARD
                            else if (sel == 2) {
                                ShowPopup("Hard Mode Selected!", RED);
                                RunRacingGame(loggedUser, "Hard", 2.2f);
                            }
                            // VIEW SCORES (FIXED!)
                            else if (sel == 3) {
                                ViewScoresScreen(loggedUser);

                                // WAIT HERE until ESC pressed so user can read score
                                while (!IsKeyPressed(KEY_ESCAPE) && !WindowShouldClose()) {
                                    BeginDrawing();
                                    ClearBackground(BLACK);
                                    DrawText("Press ESC to return", 300, 740, 22, YELLOW);
                                    EndDrawing();
                                }
                            }
                            // LOGOUT
                            else if (sel == 4) {
                                inModeMenu = false;
                                back = true;
                            }
                        }

                        // MENU DRAW
                        BeginDrawing();
                        ClearBackground(BLACK);

                        DrawText(TextFormat("Welcome, %s", loggedUser.c_str()), 30, 25, 22, LIGHTGRAY);
                        DrawText("MODE MENU", GetScreenWidth()/2 - 120, 80, 32, YELLOW);

                        for (int i = 0; i < count; i++) {
                            DrawText(modes[i],
                                     GetScreenWidth()/2 - 85,
                                     160 + i * 60,
                                     30,
                                     (i == sel ? GREEN : RAYWHITE));
                        }

                        DrawText("[UP/DOWN] Navigate   [ENTER] Select   [ESC] Back",
                                 40, 750, 18, LIGHTGRAY);

                        EndDrawing();

                        if (IsKeyPressed(KEY_ESCAPE)) {
                            inModeMenu = false;
                            back = true;
                        }
                    }
                }
            }
        }

        // ---------------- SIGN UP ----------------
        else if (choice == 1) {
            string created;

            if (ScreenSignUp(created)) {
                string loggedUser;

                if (ScreenLogin(loggedUser, created)) {
                    RunRacingGame(loggedUser, "Easy", 1.0f);
                }
            }
        }

        // EXIT GAME
        else {
            break;
        }
    }

    CloseWindow();
    return 0;
}
