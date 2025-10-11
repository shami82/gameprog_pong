/**
* Author: Nishat Shamiha
* Assignment: Pong Clone
* Date due: 2025-10-13, 11:59pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/cs3113.h"
#include <raymath.h>

// Global Constants
constexpr int   SCREEN_WIDTH  = 1200,
                SCREEN_HEIGHT = 700,
                FPS           = 60,
                SIZE          = 200,
                MAX_BALLS     = 3;

constexpr Vector2 ORIGIN         = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 },
                  BASE_SIZE      = { (float) SIZE, (float) SIZE },
                  BLUE_INIT_POS  = { ORIGIN.x - 550.0f, ORIGIN.y },
                  RED_INIT_POS = { ORIGIN.x + 550.0f, ORIGIN.y },
                  BALL_INIT_POS = { ORIGIN.x, ORIGIN.y },
                  BG_INIT_POS = { ORIGIN.x, ORIGIN.y };

const float BALL_START_DELAY = 0.75f, // small delay everytime game starts
            WIN_TEXT_DELAY = 0.5f;

Vector2 gBlueWandPosition  = BLUE_INIT_POS,
        gBlueWandMovement  = { 0.0f, 0.0f },
        gBlueWandScale     = BASE_SIZE,

        gRedWandPosition = RED_INIT_POS,
        gRedWandMovement = { 0.0f, 0.0f },
        gRedWandScale    = BASE_SIZE,

        gBallPositions[MAX_BALLS],
        gBallMovements[MAX_BALLS],
        gBallScales[MAX_BALLS],

        gBGPosition = BG_INIT_POS,
        gBGMovement = { 0.0f, 0.0f },
        gBGScale    = {SCREEN_WIDTH, SCREEN_HEIGHT},
        
        gBlueSparkPosition = { ORIGIN.x - 540.0f, ORIGIN.y },
        gBlueSparkScale = BASE_SIZE * 2,
        
        gRedSparkPosition = { ORIGIN.x + 540.0f, ORIGIN.y },
        gRedSparkScale = BASE_SIZE * 2;

constexpr char BG[] = "assets/pongbg.png";
constexpr char BLUE_WAND[] = "assets/bluewand.PNG";
constexpr char RED_WAND[] = "assets/redwand.PNG";
constexpr char BALL[] = "assets/spellball.PNG";
constexpr char BLUE_SPARK[] = "assets/blue_sparkle.PNG";
constexpr char RED_SPARK[] = "assets/red_sparkle.PNG";
constexpr char BLUE_WIN[] = "assets/blue_win.PNG";
constexpr char RED_WIN[] = "assets/red_win.PNG";

// Global Variables
AppStatus gAppStatus     = RUNNING;
float     gAngle         = 0.0f,
          gPreviousTicks = 0.0f,
          
          gSparkTimer = 0.0f,
          sparkDuration = 0.2f, // how long the sparkles sparkle :D
          gBallStartDelayTimer = 0.0f,
          
          gWinScreenTimer = 0.0f;

bool      gBlueSparkleShown = false,
          gRedSparkleShown = false,
          gRoundStarted = false,
          gOnePlayerMode = false,
          gBallActive[MAX_BALLS] = {true, false, false},
          gShowWinScreen = false,
          gBlueWins = false;

int       gBallCount = 1;

// variables for textures
Texture2D gBGTexture,
          gBlueWandTexture,
          gRedWandTexture,
          gBallTexture,
          gBlueSparkTexture,
          gRedSparkTexture,
          gBlueWinTexture,
          gRedWinTexture;

// ui variables
char gModeMessage[64] = "Multiplayer Mode";
char gBallCountMessage[64] = "1 Ball Now";

// Function Declarations
void initialise();
void processInput();
void update();
void render();
void shutdown();
bool isColliding(const Vector2 *positionA, const Vector2 *scaleA, 
                 const Vector2 *positionB, const Vector2 *scaleB);

// Function Definitions
bool isColliding(const Vector2 *positionA,  const Vector2 *scaleA, 
                 const Vector2 *positionB, const Vector2 *scaleB)
{
    float xDistance = fabs(positionA->x - positionB->x) - ((scaleA->x + scaleB->x) / 2.0f);
    float yDistance = fabs(positionA->y - positionB->y) - ((scaleA->y + scaleB->y) / 2.0f);

    if (xDistance < 0.0f && yDistance < 0.0f) return true;

    return false;
}

void renderObject(const Texture2D *texture, const Vector2 *position, 
                  const Vector2 *scale)
{
    // Whole texture (UV coordinates)
    Rectangle textureArea = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(texture->width),
        static_cast<float>(texture->height)
    };

    // Destination rectangle – centred on gPosition
    Rectangle destinationArea = {
        position->x,
        position->y,
        static_cast<float>(scale->x),
        static_cast<float>(scale->y)
    };

    // Origin inside the source texture (centre of the texture)
    Vector2 originOffset = {
        static_cast<float>(scale->x) / 2.0f,
        static_cast<float>(scale->y) / 2.0f
    };

    // Render the texture on screen
    DrawTexturePro(
        *texture, 
        textureArea, destinationArea, originOffset,
        gAngle, WHITE
    );
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Project 2 - Wizard Pong");

    gBGTexture = LoadTexture(BG);
    gBlueWandTexture = LoadTexture(BLUE_WAND);
    gRedWandTexture  = LoadTexture(RED_WAND);
    gBallTexture = LoadTexture(BALL);
    gBlueSparkTexture = LoadTexture(BLUE_SPARK);
    gRedSparkTexture  = LoadTexture(RED_SPARK);
    gBlueWinTexture = LoadTexture(BLUE_WIN);
    gRedWinTexture = LoadTexture(RED_WIN);

    gBlueWandScale = {(float)gBlueWandTexture.width * 0.5f, (float)gBlueWandTexture.height * 0.5f};
    gRedWandScale = {(float)gRedWandTexture.width * 0.5f, (float)gRedWandTexture.height * 0.5f};

    gSparkTimer = 0.0f;

    // setting all the balls to be inactive
    for (int i = 0; i < MAX_BALLS; i++){
        gBallPositions[i] = BALL_INIT_POS;
        gBallMovements[i] = { 0.0f, 0.0f };
        gBallScales[i] = {
            (float)gBallTexture.width * 0.5f,
            (float)gBallTexture.height * 0.5f
        };
        gBallActive[i] = (i == 0); // first ball always active
    }

    SetTargetFPS(FPS);
}

void processInput() 
{
    if (WindowShouldClose()) gAppStatus = TERMINATED;

    // controls for the blue wand
    if (IsKeyDown(KEY_W)) gBlueWandMovement.y = -1.0f;
    if (IsKeyDown(KEY_S)) gBlueWandMovement.y =  1.0f;

    // controls for the red wand
    if (IsKeyDown(KEY_UP)) gRedWandMovement.y = -1.0f;
    if (IsKeyDown(KEY_DOWN)) gRedWandMovement.y =  1.0f;

    if (IsKeyPressed(KEY_SPACE) && !gRoundStarted && gBallStartDelayTimer <= 0.0f){
        gBallStartDelayTimer = BALL_START_DELAY;
        for (int i = 0; i < gBallCount; ++i){ // reset the balls, no movement
            gBallActive[i] = true;
            gBallMovements[i] = { 0.0f, 0.0f };

            float verticalOffset = 75.0f * (i - (gBallCount - 1) / 2.0f);
            gBallPositions[i] = { BALL_INIT_POS.x, BALL_INIT_POS.y + verticalOffset };
        }
    }

    // restart the game
    if (gShowWinScreen && IsKeyPressed(KEY_SPACE)){
        gShowWinScreen = false;
    }

    // changing number of balls
    if (IsKeyPressed(KEY_ONE)){
        gBallCount = 1;
        sprintf(gBallCountMessage, "1 Ball Now");
        if (!gRoundStarted){
            for (int i = 0; i < MAX_BALLS; i++){
                gBallActive[i] = (i < gBallCount);
                gBallPositions[i] = BALL_INIT_POS;
            }
        }
    }
    if (IsKeyPressed(KEY_TWO)){
        gBallCount = 2;
        sprintf(gBallCountMessage, "2 Balls Now");
        if (!gRoundStarted){
            for (int i = 0; i < MAX_BALLS; i++){
                gBallActive[i] = (i < gBallCount);
                float verticalOffset = 75.0f * (i - 1);
                gBallPositions[i] = { BALL_INIT_POS.x, BALL_INIT_POS.y + verticalOffset };
            }
        }
    }
    if (IsKeyPressed(KEY_THREE)){
        gBallCount = 3;
        sprintf(gBallCountMessage, "3 Balls Now");
        if (!gRoundStarted){
            for (int i = 0; i < MAX_BALLS; i++){
                gBallActive[i] = (i < gBallCount);
                float verticalOffset = 75.0f * (i - 1);
                gBallPositions[i] = { BALL_INIT_POS.x, BALL_INIT_POS.y + verticalOffset };
            }
        }
    }

    // one player mode toggling
    if (IsKeyPressed(KEY_T)){
        gOnePlayerMode = !gOnePlayerMode;
        if (gOnePlayerMode){
            sprintf(gModeMessage, "Single-Player Mode");
        }
        else{
            sprintf(gModeMessage, "Multiplayer Mode");
        }
    }

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update() 
{
    // delta time
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;

    if (gShowWinScreen){
        gWinScreenTimer += deltaTime;
    }

    if (gBallStartDelayTimer > 0.0f){ // ball movement delay when round starts
        gBallStartDelayTimer -= deltaTime;

        if (gBallStartDelayTimer <= 0.0f){
            gRoundStarted = true;
            gSparkTimer = 0.0f;

            for (int i = 0; i < gBallCount; ++i){
                float xDirection = (GetRandomValue(0, 1) == 0 ? -1.0f : 1.0f);
                float yDirection = ((float)GetRandomValue(-200, 200)) / 100.0f;
                gBallMovements[i] = Vector2Normalize({ xDirection, yDirection });
            }
        }
    }

    gBlueWandMovement = {0.0f, 0.0f};
    gRedWandMovement = {0.0f, 0.0f};

    // blue movemnet
    if (IsKeyDown(KEY_W)) gBlueWandMovement.y = -1.0f;
    if (IsKeyDown(KEY_S)) gBlueWandMovement.y =  1.0f;

    // red movemnet based on toggle for one player mode
    if (!gOnePlayerMode){
        if (IsKeyDown(KEY_UP)) gRedWandMovement.y = -1.0f;
        if (IsKeyDown(KEY_DOWN)) gRedWandMovement.y =  1.0f;
    }
    else{ // one player mode w/ ball tracking movement for red
        float ballY = SCREEN_HEIGHT / 2.0f;
        float tolerance = 10.0f;

        for (int i = 0; i < gBallCount; ++i){
            if (gBallActive[i]){
                ballY = gBallPositions[i].y;
                break;
            }
        }

        if (fabs(ballY - gRedWandPosition.y) > tolerance){
            gRedWandMovement.y = (ballY > gRedWandPosition.y) ? 1.0f : -1.0f;
        }
        else{
            gRedWandMovement.y = 0.0f;
        }

        float botSpeed = 0.8f; // slower speed
        gRedWandMovement = Vector2Scale(gRedWandMovement, botSpeed);
    }

    // normalize
    if (Vector2Length(gBlueWandMovement) > 1.0f){
        gBlueWandMovement = Vector2Normalize(gBlueWandMovement);
    }
    if (Vector2Length(gRedWandMovement) > 1.0f){
        gRedWandMovement = Vector2Normalize(gRedWandMovement);
    }

    float wandSpeed = 400.0f;

    // limiting out of bounds for wands
    gBlueWandPosition.y += gBlueWandMovement.y * wandSpeed * deltaTime;
    float halfBlueHeight = gBlueWandScale.y / 2.0f;
    if (gBlueWandPosition.y - halfBlueHeight < 0){
        gBlueWandPosition.y = halfBlueHeight;
    }
    else if (gBlueWandPosition.y + halfBlueHeight > SCREEN_HEIGHT){
        gBlueWandPosition.y = SCREEN_HEIGHT - halfBlueHeight;
    }
    
    gRedWandPosition.y += gRedWandMovement.y * wandSpeed * deltaTime;
    float halfRedHeight = gRedWandScale.y / 2.0f;
    if (gRedWandPosition.y - halfRedHeight < 0){
        gRedWandPosition.y = halfRedHeight;
    }
    else if (gRedWandPosition.y + halfRedHeight > SCREEN_HEIGHT){
        gRedWandPosition.y = SCREEN_HEIGHT - halfRedHeight;
    }

    // number of balls
    // DOUBLE CHECK IF THESE SHOULD BE ONLY WHEN ROUND STARTED OR NOT
    if (IsKeyPressed(KEY_ONE)) gBallCount = 1;
    if (IsKeyPressed(KEY_TWO)) gBallCount = 2;
    if (IsKeyPressed(KEY_THREE)) gBallCount = 3;
    if (gBallCount > MAX_BALLS) gBallCount = MAX_BALLS;

    float ballSpeed = 600.0f;
    
    // updating each of the balls movements
    for (int i = 0; i < gBallCount; i++){
        if (!gBallActive[i]) continue;

        Vector2& position = gBallPositions[i];
        Vector2& movement = gBallMovements[i];
        Vector2& scale = gBallScales[i];

        position.x += movement.x * ballSpeed * deltaTime;
        position.y += movement.y * ballSpeed * deltaTime;

        // ball hitting top and bottom of screen
        if (position.y - scale.y / 2 < 0 || position.y + scale.y / 2 > SCREEN_HEIGHT){
            movement.y *= -1;
        }
        // ball hitting the sides of the screen
        if (position.x - scale.x / 2 < 0 || position.x + scale.x / 2 > SCREEN_WIDTH){
            gBallActive[i] = false;
        }

        // collide with blue wand
        if (isColliding(&position, &scale, &gBlueWandPosition, &gBlueWandScale)){
            movement.x = fabs(movement.x); // ball move right
            gBlueSparkleShown = true;
            gSparkTimer = 0.0f;
            gBlueSparkPosition = { gBlueWandPosition.x + 10.0f, gBlueWandPosition.y };;
        }

        // collide with red wand
        if (isColliding(&position, &scale, &gRedWandPosition, &gRedWandScale)){
            movement.x = -fabs(movement.x); // ball move left
            gRedSparkleShown = true;
            gSparkTimer = 0.0f;
            gRedSparkPosition = gRedWandPosition;
        }
    }
    
    // logic for ending game + declaring winner
    bool allBallsInactive = true;
    for (int i = 0; i < gBallCount; ++i){
        if (gBallActive[i]){
            allBallsInactive = false;
            break;
        }
    }
    if (allBallsInactive && gRoundStarted){
        gRoundStarted = false;
        int leftHits = 0;
        int rightHits = 0;

        //SINGLE WORKS
        if (gBallCount == 1){ // winner based on which wall the ball hits
            for (int i = 0; i < gBallCount; ++i){
                if (!gBallActive[i]){ 
                    if (gBallPositions[i].x < SCREEN_WIDTH / 2){
                        gBlueWins = false; // hit the left side
                    } 
                    else{ 
                        gBlueWins = true;  // hit the right side
                    }
                }
            }
        }

        // DOUBLE WORKS
        else if (gBallCount == 2){ // winner based on whihc get both, if tie then "random"
            for (int i = 0; i < gBallCount; ++i){
                if (!gBallActive[i]){ 
                    if (gBallPositions[i].x < SCREEN_WIDTH / 2){
                        gBlueWins = false; // hit the left side
                    } 
                    else{ 
                        gBlueWins = true;  // hit the right side
                    }
                }
            }
        }

        // TRIPLE WORKS
        else if (gBallCount == 3){ // winner based on who got more hits by balls
            for (int i = 0; i < gBallCount; ++i){
                if (gBallPositions[i].x < SCREEN_WIDTH / 2){
                    leftHits++;
                } 
                else{
                    rightHits++;
                }
            }
            if (leftHits < rightHits){
                gBlueWins = true;
            } 
            else {
                gBlueWins = false;
            } 
        }
        gShowWinScreen = true;
        gWinScreenTimer = 0.0f;

        // reset the balls
        for (int i = 0; i < gBallCount; ++i){
            gBallActive[i] = false;
            gBallMovements[i] = {0.0f, 0.0f};
            float verticalOffset = 75.0f * (i - 1);
            gBallPositions[i] = { BALL_INIT_POS.x, BALL_INIT_POS.y + verticalOffset };
        }
        for (int i = gBallCount; i < MAX_BALLS; ++i){
            gBallActive[i] = false;
            gBallMovements[i] = { 0.0f, 0.0f };
            gBallPositions[i] = BALL_INIT_POS;
        }
    }

    // sparkles
    gSparkTimer += deltaTime;
    if (gSparkTimer >= sparkDuration){
        gBlueSparkleShown = false;
        gRedSparkleShown = false;
    }

    //TODO: FIX BUGS
    // - single player mode, blue wins even when the alst ball goes on blues side
    //   - when 
    
}

void render()
{
    BeginDrawing();
    ClearBackground(BLACK); // def to black if bg no work

    if (gShowWinScreen){
        Texture2D* winTexture = gBlueWins ? &gBlueWinTexture : &gRedWinTexture;
        renderObject(winTexture, &gBGPosition, &gBGScale);

        if (gWinScreenTimer >= WIN_TEXT_DELAY){ // show the restart message
            const char* restartMsg = "Press [SPACE] to restart | Press [1]/[2]/[3] to change number of balls";
            int fontSize = 20;
            int textWidth = MeasureText(restartMsg, fontSize);
            DrawText(restartMsg, (SCREEN_WIDTH - textWidth) / 2, SCREEN_HEIGHT - 50, fontSize, WHITE);
        }

        EndDrawing();
        return; // skip rendering everything else
    }

    renderObject(&gBGTexture, &gBGPosition, &gBGScale); // background
    renderObject(&gBlueWandTexture, &gBlueWandPosition, &gBlueWandScale); // blue wand
    renderObject(&gRedWandTexture, &gRedWandPosition, &gRedWandScale); // red wand
    for (int i = 0; i < gBallCount; ++i){ // balls
        if (!gBallActive[i]) continue;
        else{
            renderObject(&gBallTexture, &gBallPositions[i], &gBallScales[i]);
        }
    }

    if (gBlueSparkleShown){ // blue sparkles
        renderObject(&gBlueSparkTexture, &gBlueSparkPosition, &gBlueSparkScale);
    }

    if (gRedSparkleShown){ // red sparkles
        renderObject(&gRedSparkTexture, &gRedSparkPosition, &gRedSparkScale);
    }

    // instruction messages
    const char* instructions =  "Player 1 (Blue): W/S | Player 2 (Red): UP/DOWN\n   T: Toggle Single Player | 1/2/3: Ball Count";
    int fontSize = 20;
    int instructionWidth = MeasureText(instructions, fontSize);
    if (!gRoundStarted && gBallStartDelayTimer <= 0.0f && !gShowWinScreen){ // hide instrs when playing
        DrawText(instructions, (SCREEN_WIDTH - instructionWidth) / 2, 30, fontSize, WHITE);
    }

    // bottom center messages (mode/ball count)
    int bottomFontSize = 24;

    // mode message
    int modeTextWidth = MeasureText(gModeMessage, bottomFontSize);
    DrawText(gModeMessage, (SCREEN_WIDTH - modeTextWidth) / 2, SCREEN_HEIGHT - 60, bottomFontSize, LIGHTGRAY);

    // ball count message
    int ballTextWidth = MeasureText(gBallCountMessage, bottomFontSize);
    DrawText(gBallCountMessage, (SCREEN_WIDTH - ballTextWidth) / 2, SCREEN_HEIGHT - 30, bottomFontSize, LIGHTGRAY);

    EndDrawing();
}

void shutdown() { 
    CloseWindow(); 
    UnloadTexture(gBGTexture);
    UnloadTexture(gBlueWandTexture);
    UnloadTexture(gRedWandTexture);
    UnloadTexture(gBallTexture);
    UnloadTexture(gBlueSparkTexture);
    UnloadTexture(gRedSparkTexture);
    UnloadTexture(gBlueWinTexture);
    UnloadTexture(gRedWinTexture);
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();

    return 0;
}