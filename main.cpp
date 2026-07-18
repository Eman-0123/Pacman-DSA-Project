#include "raylib.h"
#include <math.h>
#include <queue>
#include <vector>

using namespace std;

const int ROWS = 15;
const int COLS = 19;

// --- LEVEL 1: STANDARD OPEN MAZE ---
int mazeL1[ROWS][COLS] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 0, 1},
    {1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1},
    {1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
    {1, 2, 1, 1, 2, 1, 2, 1, 1, 1, 1, 1, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 2, 1},
    {1, 1, 1, 1, 2, 1, 1, 1, 0, 1, 0, 1, 1, 1, 2, 1, 1, 1, 1},
    {0, 0, 0, 1, 2, 1, 0, 0, 0, 0, 0, 0, 0, 1, 2, 1, 0, 0, 0},
    {1, 1, 1, 1, 2, 1, 0, 1, 1, 0, 1, 1, 0, 1, 2, 1, 1, 1, 1},
    {1, 2, 2, 2, 2, 2, 2, 1, 0, 0, 0, 1, 2, 2, 2, 2, 2, 2, 1},
    {1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 1, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 1, 2, 2, 1},
    {1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// --- LEVEL 2: NEW CUSTOM BALANCED MAZE (100% OPEN PATHS) ---
int mazeL2[ROWS][COLS] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 1},
    {1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1},
    {1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1},
    {1, 1, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 1},
    {1, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 1},
    {1, 2, 1, 2, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 2, 1, 2, 1},
    {0, 2, 1, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 1, 2, 0},
    {1, 2, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 2, 2, 1, 0, 0, 0, 1, 2, 2, 2, 2, 2, 2, 1},
    {1, 2, 1, 1, 2, 1, 2, 1, 1, 1, 1, 1, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 1, 2, 1, 2, 2, 2, 2, 2, 2, 2, 1, 2, 1, 2, 2, 1},
    {1, 1, 2, 2, 2, 1, 1, 1, 2, 1, 2, 1, 1, 1, 2, 2, 2, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

int activeMaze[ROWS][COLS];

int pacmanRow = 1, pacmanCol = 1;
int ghostRow = 10, ghostCol = 9;
Vector3 visualPacmanPos = { 1.0f, 0.15f, 1.0f };

float moveTimer = 0.0f;
const float moveDelay = 0.14f;
float ghostTimer = 0.0f;
float ghostDelay = 0.45f;
float animationTime = 0.0f;

// Ghost Freeze Mechanics
float ghostFreezeTimer = 0.0f;
bool isGhostFrozen = false;

enum GameScene { SCENE_HOME, SCENE_LEVEL_SELECT, SCENE_GAMEPLAY };
GameScene currentScene = SCENE_HOME;

int currentLevel = 1;
bool levelUnlocked[5] = { false, true, false, false, false };

bool gameOver = false;
bool gameWon = false;
bool isPaused = false;
int score = 0;
int lives = 3;

struct BonusItem {
    int r, c;
    int type; // 1 = Cherry, 2 = Heart
    bool active;
};
vector<BonusItem> levelBonuses;

struct Node { int r, c; };
vector<Node> liveBFSPath;

// Forward Declaration of sound variable so it can be used inside LoadLevelData if needed
// Sound variable will be loaded in main
Sound levelUpSound;

int CountRemainingFood() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (activeMaze[i][j] == 2) count++;
        }
    }
    return count;
}

void LoadLevelData(int lvl) {
    currentLevel = lvl;
    gameOver = false; gameWon = false; isPaused = false;
    isGhostFrozen = false; ghostFreezeTimer = 0.0f;
    pacmanRow = 1; pacmanCol = 1;
    ghostRow = 10; ghostCol = 9;
    visualPacmanPos = { 1.0f, 0.15f, 1.0f };
    moveTimer = 0.0f; ghostTimer = 0.0f;
    ghostDelay = 0.45f - (lvl * 0.05f);

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (lvl == 1) activeMaze[i][j] = mazeL1[i][j];
            else if (lvl == 2) activeMaze[i][j] = mazeL2[i][j];
            else activeMaze[i][j] = mazeL1[i][j];
        }
    }

    levelBonuses.clear();
    if (lvl == 2) {
        levelBonuses.push_back({ 4, 4, 1, true });
    }
    else if (lvl == 3) {
        levelBonuses.push_back({ 4, 4, 1, true });
        levelBonuses.push_back({ 12, 16, 2, true });
    }
    else if (lvl == 4) {
        levelBonuses.push_back({ 6, 4, 1, true });
        levelBonuses.push_back({ 12, 16, 2, true });
    }
}

vector<Node> GetNextBFSStep(int startR, int startC, int targetR, int targetC) {
    if (startR == targetR && startC == targetC) return { Node{startR, startC} };
    queue<vector<Node>> q;
    vector<vector<bool>> visited(ROWS, vector<bool>(COLS, false));
    q.push({ {startR, startC} });
    visited[startR][startC] = true;
    int dRow[] = { -1, 1, 0, 0 };
    int dCol[] = { 0, 0, -1, 1 };

    while (!q.empty()) {
        auto path = q.front(); q.pop();
        Node curr = path.back();
        if (curr.r == targetR && curr.c == targetC) return path;

        for (int i = 0; i < 4; i++) {
            int nr = curr.r + dRow[i];
            int nc = curr.c + dCol[i];
            if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS) {
                if (activeMaze[nr][nc] != 1 && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    auto newPath = path;
                    newPath.push_back({ nr, nc });
                    q.push(newPath);
                }
            }
        }
    }
    return { Node{startR, startC} };
}
int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    int screenWidth = 1100; int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "Smart 3D Pac-Man: Route Navigator Pro");
    InitAudioDevice();

    Texture2D ghostTex = LoadTexture("ghost1.png");
    Texture2D heartTex = LoadTexture("heart.png");
    Texture2D cherryTex = LoadTexture("cherry.png");

    Sound eatSound = LoadSound("eat.wav");
    Sound deathSound = LoadSound("death.wav");
    Sound clickSound = LoadSound("click.wav");
    Sound moveSound = LoadSound("move.wav");
    levelUpSound = LoadSound("levelup.wav"); // Assigned globally

    Camera3D camera = { 0 };
    camera.position = Vector3{ 10.5f, 19.5f, 20.0f };
    camera.target = Vector3{ 10.5f, 0.0f, 7.5f };
    camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
    camera.fovy = 52.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    SetTargetFPS(60);

    Color customCyan = Color{ 0, 180, 255, 255 };
    Color customDarkBlue = Color{ 10, 30, 70, 255 };
    Color customGold = Color{ 255, 220, 0, 255 };
    Color customYellow = Color{ 253, 249, 0, 255 };

    while (!WindowShouldClose()) {
        screenWidth = GetScreenWidth();
        screenHeight = GetScreenHeight();

        if (IsKeyPressed(KEY_F)) {
            if (!IsWindowFullscreen()) {
                int monitor = GetCurrentMonitor();
                SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
                ToggleFullscreen();
            }
            else {
                ToggleFullscreen(); SetWindowSize(1100, 800);
            }
        }

        // SCENE INPUT STATE ROUTING
        if (currentScene == SCENE_HOME) {
            if (IsKeyPressed(KEY_ENTER)) { PlaySound(clickSound); currentScene = SCENE_LEVEL_SELECT; }
        }
        else if (currentScene == SCENE_LEVEL_SELECT) {
            if (IsKeyPressed(KEY_ONE) && levelUnlocked[1]) { PlaySound(clickSound); LoadLevelData(1); currentScene = SCENE_GAMEPLAY; }
            if (IsKeyPressed(KEY_TWO) && levelUnlocked[2]) { PlaySound(clickSound); LoadLevelData(2); currentScene = SCENE_GAMEPLAY; }
            if (IsKeyPressed(KEY_THREE) && levelUnlocked[3]) { PlaySound(clickSound); LoadLevelData(3); currentScene = SCENE_GAMEPLAY; }
            if (IsKeyPressed(KEY_FOUR) && levelUnlocked[4]) { PlaySound(clickSound); LoadLevelData(4); currentScene = SCENE_GAMEPLAY; }
            if (IsKeyPressed(KEY_B)) { PlaySound(clickSound); currentScene = SCENE_HOME; }
        }
        else if (currentScene == SCENE_GAMEPLAY) {
            if (IsKeyPressed(KEY_P)) isPaused = !isPaused;

            if (!gameOver && !gameWon && !isPaused) {
                animationTime += GetFrameTime();
                moveTimer += GetFrameTime();

                if (isGhostFrozen) {
                    ghostFreezeTimer -= GetFrameTime();
                    if (ghostFreezeTimer <= 0.0f) isGhostFrozen = false;
                }
                else {
                    ghostTimer += GetFrameTime();
                }

                Vector3 finalGridPos = { (float)pacmanCol, 0.15f, (float)pacmanRow };
                visualPacmanPos.x += (finalGridPos.x - visualPacmanPos.x) * 12.0f * GetFrameTime();
                visualPacmanPos.z += (finalGridPos.z - visualPacmanPos.z) * 12.0f * GetFrameTime();

                if (moveTimer >= moveDelay) {
                    int nextRow = pacmanRow, nextCol = pacmanCol;
                    bool isMoving = false;
                    if (IsKeyDown(KEY_W)) { nextRow--; isMoving = true; }
                    if (IsKeyDown(KEY_S)) { nextRow++; isMoving = true; }
                    if (IsKeyDown(KEY_A)) { nextCol--; isMoving = true; }
                    if (IsKeyDown(KEY_D)) { nextCol++; isMoving = true; }

                    if (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS) {
                        if (activeMaze[nextRow][nextCol] != 1) {
                            pacmanRow = nextRow; pacmanCol = nextCol;

                            if (isMoving && !IsSoundPlaying(moveSound)) PlaySound(moveSound);

                            if (activeMaze[pacmanRow][pacmanCol] == 2) {
                                activeMaze[pacmanRow][pacmanCol] = 0;
                                score += 10; PlaySound(eatSound);
                                if (CountRemainingFood() == 0) {
                                    gameWon = true;
                                    PlaySound(levelUpSound); // Play Level Up Sound on Clear
                                    if (currentLevel < 4) levelUnlocked[currentLevel + 1] = true;
                                }
                            }

                            for (size_t b = 0; b < levelBonuses.size(); b++) {
                                if (levelBonuses[b].active && levelBonuses[b].r == pacmanRow && levelBonuses[b].c == pacmanCol) {
                                    levelBonuses[b].active = false;
                                    PlaySound(eatSound);
                                    if (levelBonuses[b].type == 1) {
                                        score += 50;
                                        isGhostFrozen = true;
                                        ghostFreezeTimer = 2.0f;
                                    }
                                    if (levelBonuses[b].type == 2) lives++;
                                }
                            }
                        }
                    }
                    moveTimer = 0.0f;
                }

                liveBFSPath = GetNextBFSStep(ghostRow, ghostCol, pacmanRow, pacmanCol);
                if (!isGhostFrozen && ghostTimer >= ghostDelay) {
                    if (liveBFSPath.size() > 1) { ghostRow = liveBFSPath[1].r; ghostCol = liveBFSPath[1].c; }
                    ghostTimer = 0.0f;
                }

                if (pacmanRow == ghostRow && pacmanCol == ghostCol) {
                    lives--; PlaySound(deathSound);
                    if (lives <= 0) gameOver = true;
                    else {
                        pacmanRow = 1; pacmanCol = 1; ghostRow = 10; ghostCol = 9;
                        visualPacmanPos = { 1.0f, 0.15f, 1.0f };
                        moveTimer = 0.0f; ghostTimer = 0.0f; isGhostFrozen = false;
                    }
                }
            }
            else if (gameOver || gameWon) {
                if (IsKeyPressed(KEY_R)) { PlaySound(clickSound); lives = 3; score = 0; LoadLevelData(currentLevel); }
                if (IsKeyPressed(KEY_H)) { PlaySound(clickSound); lives = 3; score = 0; currentScene = SCENE_HOME; }
                if (gameWon && IsKeyPressed(KEY_N) && currentLevel < 4) { PlaySound(clickSound); LoadLevelData(currentLevel + 1); }
            }
        }

        // --- RENDER PROCESSING ZONE ---
        BeginDrawing();
        ClearBackground(BLACK);

        if (currentScene == SCENE_HOME) {
            DrawRectangle(40, 40, screenWidth - 80, screenHeight - 80, Color{ 6, 10, 26, 255 });
            DrawRectangleLines(40, 40, screenWidth - 80, screenHeight - 80, customCyan);
            DrawText("PAC-MAN: 3D ROUTE NAVIGATOR", screenWidth / 2 - 315, 150, 34, customYellow);
            DrawText("DSA PREMIUM FINAL PROJECT PRESENTATION", screenWidth / 2 - 245, 210, 20, LIGHTGRAY);
            DrawRectangle(screenWidth / 2 - 200, 360, 400, 60, Color{ 14, 45, 14, 255 });
            DrawRectangleLines(screenWidth / 2 - 200, 360, 400, 60, GREEN);
            DrawText("Press [ ENTER ] to Start", screenWidth / 2 - 125, 380, 20, GREEN);
        }
        else if (currentScene == SCENE_LEVEL_SELECT) {
            DrawRectangle(40, 40, screenWidth - 80, screenHeight - 80, Color{ 8, 12, 28, 255 });
            DrawRectangleLines(40, 40, screenWidth - 80, screenHeight - 80, customCyan);
            DrawText("CHOOSE ROUTE LEVEL NAVIGATION", screenWidth / 2 - 240, 100, 26, customGold);

            for (int l = 1; l <= 4; l++) {
                int boxY = 180 + (l * 90);
                Color boxColor = levelUnlocked[l] ? Color{ 16, 28, 64, 255 } : Color{ 35, 35, 45, 255 };
                Color borderColor = levelUnlocked[l] ? customCyan : GRAY;
                DrawRectangle(screenWidth / 2 - 250, boxY, 500, 65, boxColor);
                DrawRectangleLines(screenWidth / 2 - 250, boxY, 500, 65, borderColor);
                DrawText(TextFormat("LEVEL 0%d", l), screenWidth / 2 - 210, boxY + 20, 22, WHITE);
                if (levelUnlocked[l]) DrawText(TextFormat("Press Key [ %d ] to Launch", l), screenWidth / 2 + 30, boxY + 22, 16, LIME);
                else DrawText("LOCKED", screenWidth / 2 + 100, boxY + 22, 16, RED);
            }
        }
        else if (currentScene == SCENE_GAMEPLAY) {
            BeginMode3D(camera);
            float xShift = 1.0f; float zShift = 0.0f;

            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    Vector3 position = { (float)j + xShift, 0.4f, (float)i + zShift };
                    if (activeMaze[i][j] == 1) {
                        DrawCube(position, 0.85f, 0.8f, 0.85f, customDarkBlue);
                        DrawCubeWires(position, 0.85f, 0.8f, 0.85f, customCyan);
                    }
                    else if (activeMaze[i][j] == 2) {
                        float floatOffset = sinf(animationTime * 6.0f) * 0.04f;
                        DrawCube(Vector3{ position.x, 0.35f + floatOffset, position.z }, 0.15f, 0.15f, 0.15f, customGold);
                    }
                }
            }

            // Billboard Sprite Rendering Layer
            for (size_t b = 0; b < levelBonuses.size(); b++) {
                if (levelBonuses[b].active) {
                    Vector3 bonusPos = { (float)levelBonuses[b].c + xShift, 0.45f + (sinf(animationTime * 5.0f) * 0.05f), (float)levelBonuses[b].r + zShift };
                    if (levelBonuses[b].type == 1 && cherryTex.id > 0) {
                        DrawBillboardRec(camera, cherryTex, Rectangle{ 0,0,(float)cherryTex.width,(float)cherryTex.height }, bonusPos, Vector2{ 0.75f, 0.75f }, WHITE);
                    }
                    else if (levelBonuses[b].type == 2 && heartTex.id > 0) {
                        DrawBillboardRec(camera, heartTex, Rectangle{ 0,0,(float)heartTex.width,(float)heartTex.height }, bonusPos, Vector2{ 0.75f, 0.75f }, WHITE);
                    }
                }
            }
            Color pathColor = isGhostFrozen ? GRAY : LIME;
            if (liveBFSPath.size() > 1) {
                for (size_t i = 0; i < liveBFSPath.size() - 1; i++) {
                    Vector3 p1 = { (float)liveBFSPath[i].c + xShift, 0.4f, (float)liveBFSPath[i].r + zShift };
                    Vector3 p2 = { (float)liveBFSPath[i + 1].c + xShift, 0.4f, (float)liveBFSPath[i + 1].r + zShift };
                    DrawCylinderEx(p1, p2, 0.05f, 0.05f, 6, pathColor);
                }
            }
            Vector3 adjustedPacmanPos = { visualPacmanPos.x + xShift, 0.4f, visualPacmanPos.z + zShift };
            DrawSphere(adjustedPacmanPos, 0.42f, customYellow);
            DrawSphere(Vector3{ adjustedPacmanPos.x - 0.14f, adjustedPacmanPos.y + 0.18f, adjustedPacmanPos.z - 0.15f }, 0.06f, BLACK);
            DrawSphere(Vector3{ adjustedPacmanPos.x + 0.14f, adjustedPacmanPos.y + 0.18f, adjustedPacmanPos.z - 0.15f }, 0.06f, BLACK);
            DrawCube(Vector3{ adjustedPacmanPos.x, adjustedPacmanPos.y, adjustedPacmanPos.z + 0.15f }, 0.15f, 0.2f, fabsf(sinf(animationTime * 8.0f)) * 0.15f, BLACK);

            float ghostFloat = cosf(animationTime * 5.0f) * 0.06f;
            Vector3 ghostPos = { (float)ghostCol + xShift, 0.60f + ghostFloat, (float)ghostRow + zShift };
            Color ghostTint = isGhostFrozen ? BLUE : WHITE;
            DrawBillboardRec(camera, ghostTex, Rectangle{ 0.0f, 0.0f, (float)ghostTex.width, (float)ghostTex.height }, ghostPos, Vector2{ 0.85f, 0.85f }, ghostTint);

            EndMode3D();

            // --- PREMIUM RESPONSIVE HUD PANEL ---
            int padding = 15;
            DrawRectangle(padding, padding, screenWidth - (padding * 2), 65, Color{ 8, 14, 32, 220 });
            DrawRectangleLines(padding, padding, screenWidth - (padding * 2), 65, customCyan);

            DrawText(TextFormat("LEVEL 0%d", currentLevel), padding + 25, padding + 20, 22, customCyan);

            if (isGhostFrozen) DrawText(TextFormat("GHOST FROZEN: %.1fs", ghostFreezeTimer), screenWidth / 2 - 130, padding + 20, 22, SKYBLUE);
            else DrawText(TextFormat("SCORE: %04d", score), screenWidth / 2 - 80, padding + 20, 22, customGold);

            DrawText("LIVES: ", screenWidth - 280, padding + 20, 22, WHITE);
            for (int i = 0; i < lives; i++) {
                float heartX = (float)(screenWidth - 195 + (i * 35));
                if (heartTex.id > 0) DrawTexturePro(heartTex, Rectangle{ 0, 0, (float)heartTex.width, (float)heartTex.height }, Rectangle{ heartX, (float)(padding + 18), 26, 26 }, Vector2{ 0, 0 }, 0.0f, WHITE);
            }

            if (isPaused) DrawText("GAME PAUSED", screenWidth / 2 - 95, screenHeight / 2 - 20, 28, customYellow);
            if (gameOver) {
                DrawRectangle(0, 0, screenWidth, screenHeight, Color{ 20, 0, 0, 230 });
                DrawText("GAME OVER", screenWidth / 2 - 130, screenHeight / 2 - 80, 48, RED);
                DrawText("Press 'R' to Retry Level  |  Press 'H' for Home Screen", screenWidth / 2 - 240, screenHeight / 2 + 20, 18, LIGHTGRAY);
            }
            if (gameWon) {
                DrawRectangle(0, 0, screenWidth, screenHeight, Color{ 0, 20, 0, 230 });
                DrawText("ROUTE CLEARED!", screenWidth / 2 - 170, screenHeight / 2 - 80, 48, LIME);
                if (currentLevel < 4) DrawText("Press 'N' for Next Level  |  Press 'H' for Home Screen", screenWidth / 2 - 240, screenHeight / 2 + 20, 18, LIGHTGRAY);
                else DrawText("CAMPAIGN COMPLETE!", screenWidth / 2 - 140, screenHeight / 2 + 20, 24, customGold);
            }
        } // Closes else (SCENE_GAMEPLAY)
        EndDrawing();
    } // Closes while (!WindowShouldClose())

    UnloadTexture(ghostTex); UnloadTexture(heartTex); UnloadTexture(cherryTex);
    UnloadSound(eatSound); UnloadSound(deathSound); UnloadSound(clickSound); UnloadSound(moveSound); UnloadSound(levelUpSound);
    CloseAudioDevice(); CloseWindow();
    return 0;
} // Closes int main()