#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include <vector>

// ----- Window -----
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const int TARGET_FPS = 60;

// ----- Camera -----
const Vector3 CAMERA_OFFSET = { 0.0f, 10.0f, 9.0f };
const float CAMERA_FOV = 35.0f;

// ----- Floor -----
const float FLOOR_SIZE = 20.0f;

// ----- Player -----
const float PLAYER_SIZE = 1.0f;
const float PLAYER_SPEED = 6.0f;
const float PLAYER_LIMIT = FLOOR_SIZE / 2 - PLAYER_SIZE / 2;
const float PLAYER_ACCELERATION = 30.0f;
const float PLAYER_FRICTION = 8.0f;
const float SPRINT_SPEED = 10.0f;

// ----- Round -----
const int ROUND_SLICES = 12;
const int ROUND_RINGS = 6;

// ----- Body -----
const Vector3 BODY_BOTTOM = { 0.0f, 0.8f, 0.0f };
const Vector3 BODY_TOP = { 0.0f, 1.0f, 0.0f };
const float BODY_RADIUS = 0.2f;
const Color BODY_COLOR = RED;

// ----- Arms -----
const Vector3 LEFT_SHOULDER = { -0.24f, 1.0f, 0.0f };
const Vector3 RIGHT_SHOULDER = { 0.24f, 1.0f, 0.0f };
const float ARM_RADIUS = 0.035f;
const float HAND_RADIUS = 0.06f;
const float ARM_LENGTH = 0.38f;
const float CARRY_HEIGHT = 0.6f;
const Color ARM_COLOR = BEIGE;
const Color HAND_COLOR = BEIGE;
const float ARM_PART = 0.21f;
const float ARM_SWING = 0.7f;
const float ARM_BACK_DROP = 0.12f;

// ----- Legs -----
const Vector3 LEFT_HIP = { -0.1f, 0.65f, 0.0f };
const Vector3 RIGHT_HIP = { 0.1f, 0.65f, 0.0f };
const float LEG_RADIUS = 0.04f;
const float FOOT_RADIUS = 0.09f;
const float FOOT_HEIGHT = 0.2f;
const float LEG_STRIDE = 0.35f;
const float LEG_LIFT = 0.11f;
const Color LEG_COLOR = BEIGE;
const Color FOOT_COLOR = WHITE;
const float LEG_RATE = 30.0f;
const float LEG_PART = 0.230f;

// ----- Walk -----
const float WALK_STRIDE = 0.2f;
const float WALK_LIFT = 0.16f;
const float WALK_FOOT = 0.1f;
const float WALK_RATE = 10.0f;

// ----- Head -----
const Vector3 HEAD_POSITION = { 0.0f, 1.4f, 0.0f };
const float HEAD_RADIUS = 0.3f;
const Color HEAD_COLOR = BEIGE;

// ----- Eyes -----
const Vector3 LEYE_LOCATION = { -0.1f, 1.5f, 0.2f };
const float LPUPIL_SIZE = 0.05f;
const Vector3 REYE_LOCATION = { 0.1f, 1.5f, 0.2f };
const float RPUPIL_SIZE = 0.07f;
const float PUPIL_FRONT = 0.06f;
const float EYES_SIZE = 0.1f;
const Color EYES_COLOR = WHITE;
const Color PUPIL_COLOR = BLACK;

// ----- Mouth -----
const Vector3 MOUTH_START = { -0.14f, 1.35f, 0.3f };
const int MOUTH_DOTS = 20;
const float MOUTH_STEP = 0.015f;
const float MOUTH_WAVE = 0.6f;
const float MOUTH_HEIGHT = 0.03f;
const float MOUTH_SIZE = 0.025f;
const Color MOUTH_COLOR = BLACK;

// ----- Shadow -----
const float PLAYERSHDW_RADIUS = 0.3f;

// ----- Outline -----
const float OUTLINE = 0.02f;

// ----- Lean -----
const float LEAN_HEIGHT = 0.65f;
const float SPRINT_LEAN = 22.0f;
const float SKID_LEAN = -15.0f;

// ----- Trail -----
const int TRAIL_GHOSTS = 8;
const float TRAIL_GAP = 0.35f;

// ----- Stack -----
const float STACK_BOX_SIZE = 0.35f;
const float STACK_BOTTOM = 0.75f;
const float STACK_FRONT = 0.4f;

// ----- Box -----
const float BOX_SIZE = 0.8f;
const float BOX_START_HEIGHT = 14.0f;
const float BOX_FALL_SPEED = 3.0f;
const int BOX_RANGE = 5;
const float SHADOW_RADIUS = 0.5f;
const float SHADOW_HEIGHT = 0.02f;
const float BOX_SPEED_UP = 0.15f;
const float BOX_MAX_SPEED = 7.0f;

// ----- Catch -----
const float CATCH_DISTANCE = 1.4f;

// ----- Shoes -----
struct Shoe
{
    const char* name;
    Color color;
    int price;
};

const std::vector<Shoe> SHOE_MODELS = {
    { "Tabi", BLACK, 1022 },
    { "Gats", WHITE, 720 },
    { "Ramone", LIGHTGRAY, 703 },
    { "Strike Boots", BROWN, 995 },
    { "Krueger", GREEN, 3604 },
    { "YE BAPESTA", PINK, 2665 },
    { "Karhu", BEIGE, 107 },
    { "Futures", GRAY, 440 },
    { "Fake Bapesta", RED, -550 },
    { "Fake Ricks", RED, -350 }
};

// ----- Dust -----
struct Puff
{
    Vector3 place;
    float age;
    Color color;
};

const float DUST_SPEED = 7.0f;
const float PUFF_RADIUS = 0.35f;
const float PUFF_HEIGHT = 0.1f;
const float PUFF_LIFE = 0.4f;
const float SKID_SPEED = 1.0f;
const Color DUST_COLOR = WHITE;
const Color SMOKE_COLOR = GRAY;

// ----- Misses -----
const int MAX_MISSES = 5;

// ----- Shop -----
const Vector3 SHOP_PLACE = { 0.0f, 1.0f, 8.0f };
const Vector3 SHOP_SIZE = { 5.5f, 2.0f, 2.5f };
const float SELL_DISTANCE = 2.0f;

// ----- Upgrades -----
const int SPEED_PRICE = 7000;
const float SPEED_STEP = 3.0f;
const int OFFER_Y = 250;
const int OFFER_SIZE = 90;

// ----- Game over -----
const int GAMEOVER_SIZE = 90;
const int MONEY_Y = 255;
const int GAMEOVER_Y = 355;
const int PRESSR_Y = 455;

// ----- Start screen -----
const int TITLE_Y = 40;
const int PRESS_START_Y = 300;
const int TITLE_BOUNCE = 10;
const float TITLE_SPEED = 3.0f;

// ----- UI -----
const Color UI_TEXT = RAYWHITE;
const Color UI_ACCENT = VIOLET;
const float UI_SHADE = 0.5f;
const int UI_BIG = 140;
const int UI_MEDIUM = 40;
const int UI_SMALL = 26;
const float UI_FAINT = 0.3f;

// ----- HUD -----
const int HUD_X = 20;
const int HUD_Y = 20;
const int HUD_GAP = 50;
const int HUD_PAD = 10;
const int HUD_WIDTH = 380;
const int HUD_DOT_X = 180;
const int HUD_DOT_GAP = 36;
const float HUD_DOT_RADIUS = 12.0f;

// ----- How to play -----
const int HOWTO_BOTTOM = 20;
const int HOWTO_GAP = 35;
const int HOWTO_KEY_X = 380;
const int HOWTO_TEXT_X = 560;

struct Tip
{
    const char* key;
    const char* text;
};

const std::vector<Tip> HOW_TO_PLAY = {
    { "ARROWS", "move" },
    { "SHIFT", "sprint" },
    { "GLIDE", "let go of sprint" },
    { "SHOP", "walk in to sell" },
    { "1", "buy faster legs at the shop" },
    { "MISS", "you drop every box" },
    { "RED BOX", "fake, let it fall" }
};

Vector3 ReadDirection()
{
    Vector3 direction = { 0.0f, 0.0f, 0.0f };

    if (IsKeyDown(KEY_RIGHT))
    {
        direction.x += 1.0f;
    }

    if (IsKeyDown(KEY_LEFT))
    {
        direction.x -= 1.0f;
    }

    if (IsKeyDown(KEY_UP))
    {
        direction.z -= 1.0f;
    }

    if (IsKeyDown(KEY_DOWN))
    {
        direction.z += 1.0f;
    }

    return Vector3Normalize(direction);
}

float ReadSpeed(int speedLevel)
{
    float bonus = speedLevel * SPEED_STEP;

    if (IsKeyDown(KEY_LEFT_SHIFT))
    {
        return SPRINT_SPEED + bonus;
    }

    return PLAYER_SPEED + bonus;
}

void UpdateVelocity(Vector3& velocity, Vector3 direction, float speed, float deltaTime)
{
    Vector3 target = Vector3Scale(direction, speed);
    float step = PLAYER_FRICTION;

    if (direction.x != 0.0f || direction.z != 0.0f)
    {
        step = PLAYER_ACCELERATION;
    }

    velocity = Vector3MoveTowards(velocity, target, step * deltaTime);
}

void MovePlayer(Vector3& position, Vector3& velocity, float deltaTime)
{
    position.x += velocity.x * deltaTime;
    position.z += velocity.z * deltaTime;

    if (position.x > PLAYER_LIMIT)
    {
        position.x = PLAYER_LIMIT;
    }

    if (position.x < -PLAYER_LIMIT)
    {
        position.x = -PLAYER_LIMIT;
    }

    if (position.z > PLAYER_LIMIT)
    {
        position.z = PLAYER_LIMIT;
    }

    if (position.z < -PLAYER_LIMIT)
    {
        position.z = -PLAYER_LIMIT;
    }
}

Shoe PickShoe()
{
    int number = GetRandomValue(0, (int)SHOE_MODELS.size() - 1);
    return SHOE_MODELS[number];
}

void ResetBox(Vector3& position, Shoe& shoe)
{
    position.x = (float)GetRandomValue(-BOX_RANGE, BOX_RANGE);
    position.y = BOX_START_HEIGHT;
    position.z = (float)GetRandomValue(-BOX_RANGE, BOX_RANGE);
    shoe = PickShoe();
}

bool IsFake(Shoe shoe)
{
    return shoe.price < 0;
}

void DropStack(std::vector<Shoe>& carried, std::vector<Puff>& puffs, Vector3 player)
{
    int count = (int)carried.size();

    for (int i = 0; i < count; i++)
    {
        Puff puff = { { player.x, STACK_BOTTOM + i * STACK_BOX_SIZE, player.z }, 0.0f, carried[i].color };
        puffs.push_back(puff);
    }

    carried.clear();
}

void UpdateBox(Vector3& position, Shoe& shoe, int& misses, float deltaTime, float fallSpeed, std::vector<Shoe>& carried, std::vector<Puff>& puffs, Vector3 player)
{
    position.y -= fallSpeed * deltaTime;

    if (position.y < BOX_SIZE / 2)
    {
        if (!IsFake(shoe))
        {
            DropStack(carried, puffs, player);
            misses += 1;
        }

        ResetBox(position, shoe);
    }
}

void CheckCatch(Vector3& box, Shoe& shoe, Vector3 player, std::vector<Shoe>& carried, float& fallSpeed)
{
    float distance = Vector3Distance(box, player);

    if (distance < CATCH_DISTANCE)
    {
        fallSpeed += BOX_SPEED_UP;

        if (fallSpeed > BOX_MAX_SPEED)
        {
            fallSpeed = BOX_MAX_SPEED;
        }

        carried.push_back(shoe);
        ResetBox(box, shoe);
    }
}

bool IsAtShop(Vector3 player)
{
    return Vector3Distance(player, SHOP_PLACE) < SELL_DISTANCE;
}

void CheckBuy(Vector3 player, int& money, int& speedLevel)
{
    if (IsAtShop(player) && IsKeyPressed(KEY_ONE) && money >= SPEED_PRICE)
    {
        money -= SPEED_PRICE;
        speedLevel += 1;
    }
}

void CheckSell(Vector3 player, std::vector<Shoe>& carried, int& money)
{
    if (IsAtShop(player))
    {
        for (int i = 0; i < (int)carried.size(); i++)
        {
            money += carried[i].price;
        }

        carried.clear();
    }
}

void FollowPlayer(Camera3D& camera, Vector3 player)
{
    camera.target = player;
    camera.position = Vector3Add(CAMERA_OFFSET, player);
}

void BeginOutline()
{
    rlDrawRenderBatchActive();
    rlSetCullFace(RL_CULL_FACE_FRONT);
}

void EndOutline()
{
    rlDrawRenderBatchActive();
    rlSetCullFace(RL_CULL_FACE_BACK);
}

void Ball(Vector3 place, float radius, Color color)
{
    DrawSphere(place, radius, color);
    BeginOutline();
    DrawSphere(place, radius + OUTLINE, BLACK);
    EndOutline();
}

void Pill(Vector3 start, Vector3 end, float radius, Color color)
{
    DrawCapsule(start, end, radius, ROUND_SLICES, ROUND_RINGS, color);
    BeginOutline();
    DrawCapsule(start, end, radius + OUTLINE, ROUND_SLICES, ROUND_RINGS, BLACK);
    EndOutline();
}

void DrawStack(std::vector<Shoe>& carried)
{
    int count = (int)carried.size();

    for (int i = 0; i < count; i++)
    {
        Vector3 place = { 0.0f, STACK_BOTTOM + i * STACK_BOX_SIZE, STACK_FRONT };
        DrawCube(place, STACK_BOX_SIZE, STACK_BOX_SIZE, STACK_BOX_SIZE, carried[i].color);
        DrawCubeWires(place, STACK_BOX_SIZE, STACK_BOX_SIZE, STACK_BOX_SIZE, BLACK);
    }
}

void DrawBody()
{
    Pill(BODY_BOTTOM, BODY_TOP, BODY_RADIUS, BODY_COLOR);
}

Vector3 SprintPlace(Vector3 hip, float angle)
{
    float z = sinf(angle) * LEG_STRIDE;
    float y = FOOT_HEIGHT + sinf(angle * 2.0f) * LEG_LIFT;
    return { hip.x, y, z };
}

Vector3 StandPlace(Vector3 hip)
{
    return { hip.x, WALK_FOOT, 0.0f };
}

Vector3 WalkPlace(Vector3 hip, float angle)
{
    float z = sinf(angle) * WALK_STRIDE;
    float y = WALK_FOOT + fmaxf(0.0f, cosf(angle)) * WALK_LIFT;
    return { hip.x, y, z };
}

Vector3 KneePlace(Vector3 hip, Vector3 foot)
{
    Vector3 middle = Vector3Lerp(hip, foot, 0.5f);
    float half = Vector3Distance(hip, foot) / 2.0f;
    float bend = 0.0f;

    if (half < LEG_PART)
    {
        bend = sqrtf(LEG_PART * LEG_PART - half * half);
    }

    Vector3 forward = Vector3Normalize({ 0.0f, foot.z - hip.z, hip.y - foot.y });
    return Vector3Add(middle, Vector3Scale(forward, bend));
}

Vector3 HangHand(Vector3 shoulder)
{
    return { shoulder.x, shoulder.y - ARM_LENGTH, 0.0f };
}

Vector3 CarryHand(Vector3 shoulder)
{
    return { shoulder.x, CARRY_HEIGHT, STACK_FRONT };
}

Vector3 SwingHand(Vector3 shoulder, float angle)
{
    float swing = sinf(angle) * ARM_SWING;
    float y = shoulder.y - cosf(swing) * ARM_LENGTH;
    float z = sinf(swing) * ARM_LENGTH;
    return { shoulder.x, y, z };
}

Vector3 BackHand(Vector3 shoulder)
{
    return { shoulder.x, shoulder.y - ARM_BACK_DROP, -ARM_LENGTH };
}

Vector3 ElbowPlace(Vector3 shoulder, Vector3 hand)
{
    Vector3 middle = Vector3Lerp(shoulder, hand, 0.5f);
    float half = Vector3Distance(shoulder, hand) / 2.0f;
    float bend = 0.0f;

    if (half < ARM_PART)
    {
        bend = sqrtf(ARM_PART * ARM_PART - half * half);
    }

    Vector3 backward = Vector3Normalize({ 0.0f, shoulder.z - hand.z, hand.y - shoulder.y });
    return Vector3Add(middle, Vector3Scale(backward, bend));
}

void DrawLeg(Vector3 hip, Vector3 foot)
{
    Vector3 knee = KneePlace(hip, foot);
    Pill(hip, knee, LEG_RADIUS, LEG_COLOR);
    Pill(knee, foot, LEG_RADIUS, LEG_COLOR);
    Ball(foot, FOOT_RADIUS, FOOT_COLOR);
}

void DrawArm(Vector3 shoulder, Vector3 hand)
{
    Vector3 elbow = ElbowPlace(shoulder, hand);
    Pill(shoulder, elbow, ARM_RADIUS, ARM_COLOR);
    Pill(elbow, hand, ARM_RADIUS, ARM_COLOR);
    Ball(hand, HAND_RADIUS, HAND_COLOR);
}

void DrawArms(float runTime, bool sprinting, bool carrying)
{
    if (carrying)
    {
        DrawArm(LEFT_SHOULDER, CarryHand(LEFT_SHOULDER));
        DrawArm(RIGHT_SHOULDER, CarryHand(RIGHT_SHOULDER));
    }
    else if (runTime == 0.0f)
    {
        DrawArm(LEFT_SHOULDER, HangHand(LEFT_SHOULDER));
        DrawArm(RIGHT_SHOULDER, HangHand(RIGHT_SHOULDER));
    }
    else if (sprinting)
    {
        DrawArm(LEFT_SHOULDER, BackHand(LEFT_SHOULDER));
        DrawArm(RIGHT_SHOULDER, BackHand(RIGHT_SHOULDER));
    }
    else
    {
        float angle = runTime * WALK_RATE;
        DrawArm(LEFT_SHOULDER, SwingHand(LEFT_SHOULDER, angle + PI));
        DrawArm(RIGHT_SHOULDER, SwingHand(RIGHT_SHOULDER, angle));
    }
}

void DrawTrail(Vector3 hip, float angle)
{
    for (int i = 1; i <= TRAIL_GHOSTS; i++)
    {
        float strength = 1.0f - (float)i / (TRAIL_GHOSTS + 1);
        Vector3 ghost = SprintPlace(hip, angle - i * TRAIL_GAP);
        DrawSphere(ghost, FOOT_RADIUS * strength, Fade(FOOT_COLOR, strength));
    }
}

void DrawLegs(float runTime, bool sprinting)
{
    if (runTime == 0.0f)
    {
        DrawLeg(LEFT_HIP, StandPlace(LEFT_HIP));
        DrawLeg(RIGHT_HIP, StandPlace(RIGHT_HIP));
    }
    else if (sprinting)
    {
        float angle = runTime * LEG_RATE;
        DrawLeg(LEFT_HIP, SprintPlace(LEFT_HIP, angle));
        DrawLeg(RIGHT_HIP, SprintPlace(RIGHT_HIP, angle + PI));
        DrawTrail(LEFT_HIP, angle);
        DrawTrail(RIGHT_HIP, angle + PI);
    }
    else
    {
        float angle = runTime * WALK_RATE;
        DrawLeg(LEFT_HIP, WalkPlace(LEFT_HIP, angle));
        DrawLeg(RIGHT_HIP, WalkPlace(RIGHT_HIP, angle + PI));
    }
}

void DrawHead()
{
    Ball(HEAD_POSITION, HEAD_RADIUS, HEAD_COLOR);
}

void DrawEyes()
{
    Ball(LEYE_LOCATION, EYES_SIZE, EYES_COLOR);
    Ball(REYE_LOCATION, EYES_SIZE, EYES_COLOR);

    Vector3 leftPupil = { LEYE_LOCATION.x, LEYE_LOCATION.y, LEYE_LOCATION.z + PUPIL_FRONT };
    DrawSphere(leftPupil, LPUPIL_SIZE, PUPIL_COLOR);
    Vector3 rightPupil = { REYE_LOCATION.x, REYE_LOCATION.y, REYE_LOCATION.z + PUPIL_FRONT };
    DrawSphere(rightPupil, RPUPIL_SIZE, PUPIL_COLOR);
}

void DrawMouth()
{
    for (int i = 0; i < MOUTH_DOTS; i++)
    {
        float x = MOUTH_START.x + i * MOUTH_STEP;
        float y = MOUTH_START.y + sinf(i * -MOUTH_WAVE) * MOUTH_HEIGHT;
        Vector3 dot = { x, y, MOUTH_START.z };
        DrawSphere(dot, MOUTH_SIZE, MOUTH_COLOR);
    }
}

void DrawShadow()
{
    DrawCylinder({ 0.0f, 0.0f, 0.0f }, PLAYERSHDW_RADIUS, PLAYERSHDW_RADIUS, SHADOW_HEIGHT, ROUND_SLICES, BLACK);
}

float LeanAngle(float runTime, bool sprinting)
{
    if (!sprinting)
    {
        return 0.0f;
    }

    if (runTime == 0.0f)
    {
        return SKID_LEAN;
    }

    return SPRINT_LEAN;
}

void DrawUpperBody(std::vector<Shoe>& carried, float runTime, bool sprinting)
{
    float lean = LeanAngle(runTime, sprinting);

    rlPushMatrix();
    rlTranslatef(0.0f, LEAN_HEIGHT, 0.0f);
    rlRotatef(lean, -1.0f, 0.0f, 0.0f);
    rlTranslatef(0.0f, -LEAN_HEIGHT, 0.0f);

    DrawStack(carried);
    DrawBody();
    DrawHead();
    DrawEyes();
    DrawMouth();
    DrawArms(runTime, sprinting, !carried.empty());

    rlPopMatrix();
}

void DrawPlayer(Vector3 position, std::vector<Shoe>& carried, float facing, float runTime, bool sprinting)
{
    rlPushMatrix();
    rlTranslatef(position.x, 0.0f, position.z);
    rlRotatef(facing, 0.0f, 1.0f, 0.0f);

    DrawUpperBody(carried, runTime, sprinting);
    DrawShadow();
    DrawLegs(runTime, sprinting);

    rlPopMatrix();
}

void UpdateFacing(float& facing, Vector3 direction)
{
    if (direction.x != 0.0f || direction.z != 0.0f)
    {
        facing = atan2f(direction.x, direction.z) * RAD2DEG;
    }
}

bool IsSprinting(Vector3 velocity)
{
    return Vector3Length(velocity) > DUST_SPEED;
}

void AddDust(std::vector<Puff>& puffs, Vector3 player, Vector3 direction, Vector3 velocity)
{
    float moving = Vector3Length(velocity);
    bool sprinting = IsSprinting(velocity);
    bool skidding = direction.x == 0.0f && direction.z == 0.0f && moving > SKID_SPEED;
    Color color = DUST_COLOR;

    if (skidding)
    {
        color = SMOKE_COLOR;
    }

    if (sprinting || skidding)
    {
        Puff puff = { { player.x, PUFF_HEIGHT, player.z }, 0.0f, color };
        puffs.push_back(puff);
    }
}

void DrawDust(std::vector<Puff>& puffs)
{
    for (int i = 0; i < (int)puffs.size(); i++)
    {
        float size = PUFF_RADIUS * (1.0f - puffs[i].age / PUFF_LIFE);
        DrawSphere(puffs[i].place, size, puffs[i].color);
    }
}

void UpdateDust(std::vector<Puff>& puffs, float deltaTime)
{
    for (int i = 0; i < (int)puffs.size(); i++)
    {
        puffs[i].age += deltaTime;
    }

    while (!puffs.empty() && puffs[0].age > PUFF_LIFE)
    {
        puffs.erase(puffs.begin());
    }
}

void ResetGame(int& misses, int& money, std::vector<Shoe>& carried, Vector3& box, Shoe& shoe, Vector3& position, Vector3& velocity, float& fallSpeed, int& speedLevel)
{
    misses = 0;
    money = 0;
    carried.clear();
    position.x = 0;
    position.z = 0;
    velocity = { 0.0f, 0.0f, 0.0f };
    fallSpeed = BOX_FALL_SPEED;
    speedLevel = 0;
    ResetBox(box, shoe);
}

void DrawShade()
{
    DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, Fade(BLACK, UI_SHADE));
}

void DrawCentered(const char* text, int y, int size, Color color)
{
    int width = MeasureText(text, size);
    int x = (WINDOW_WIDTH - width) / 2;
    DrawText(text, x, y, size, color);
}

void DrawHud(std::vector<Shoe>& carried, int money, int misses, Shoe boxShoe)
{
    DrawRectangle(HUD_X - HUD_PAD, HUD_Y - HUD_PAD, HUD_WIDTH, 4 * HUD_GAP + HUD_PAD, Fade(BLACK, UI_SHADE));

    DrawText(TextFormat("Boxes: %i", (int)carried.size()), HUD_X, HUD_Y + 0 * HUD_GAP, UI_MEDIUM, UI_TEXT);
    DrawText(TextFormat("Money: %i", money), HUD_X, HUD_Y + 1 * HUD_GAP, UI_MEDIUM, UI_ACCENT);
    DrawText("Misses", HUD_X, HUD_Y + 2 * HUD_GAP, UI_MEDIUM, UI_TEXT);

    for (int i = 0; i < MAX_MISSES; i++)
    {
        Color color = Fade(UI_TEXT, UI_FAINT);

        if (i < misses)
        {
            color = RED;
        }

        int x = HUD_X + HUD_DOT_X + i * HUD_DOT_GAP;
        int y = HUD_Y + 2 * HUD_GAP + UI_MEDIUM / 2;
        DrawCircle(x, y, HUD_DOT_RADIUS, color);
    }

    DrawText(TextFormat("%s %i", boxShoe.name, boxShoe.price), HUD_X, HUD_Y + 3 * HUD_GAP, UI_MEDIUM, UI_TEXT);
}

void DrawStartScreen()
{
    DrawShade();

    int bounce = (int)(sinf((float)GetTime() * TITLE_SPEED) * TITLE_BOUNCE);
    DrawCentered("DROP DAY", TITLE_Y + bounce, UI_BIG, UI_ACCENT);
    DrawCentered("Press ENTER to start", PRESS_START_Y, UI_MEDIUM, UI_TEXT);

    int count = (int)HOW_TO_PLAY.size();

    for (int i = 0; i < count; i++)
    {
        int y = WINDOW_HEIGHT - HOWTO_BOTTOM - (count - i) * HOWTO_GAP;
        DrawText(HOW_TO_PLAY[i].key, HOWTO_KEY_X, y, UI_SMALL, UI_ACCENT);
        DrawText(HOW_TO_PLAY[i].text, HOWTO_TEXT_X, y, UI_SMALL, UI_TEXT);
    }
}

void DrawShop(Vector3 player)
{
    if (IsAtShop(player))
    {
        DrawCentered(TextFormat("1: FASTER LEGS  %i", SPEED_PRICE), OFFER_Y, OFFER_SIZE, GOLD);
    }
}

void UpdateRunTime(float& runTime, Vector3 direction, float deltaTime)
{
    if (direction.x != 0.0f || direction.z != 0.0f)
    {
        runTime += deltaTime;
    }
    else
    {
        runTime = 0.0f;
    }
}

int main()
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Drop Day");
    SetTargetFPS(TARGET_FPS);

    Camera3D camera = {};
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = CAMERA_FOV;
    camera.projection = CAMERA_PERSPECTIVE;

    // ----- State -----
    Vector3 boxPosition = { 0.0f, BOX_START_HEIGHT, 0.0f };
    Vector3 playerPosition = { 0.0f, PLAYER_SIZE / 2, 0.0f };
    int money = 0;
    Shoe boxShoe = PickShoe();
    float facing = 0.0f;
    std::vector<Shoe> carried;
    Vector3 velocity = { 0.0f, 0.0f, 0.0f };
    std::vector<Puff> puffs;
    int misses = 0;
    float fallSpeed = BOX_FALL_SPEED;
    bool started = false;
    float runTime = 0.0f;
    int speedLevel = 0;

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        bool gameOver = misses >= MAX_MISSES;

        if (!started && IsKeyPressed(KEY_ENTER))
        {
            started = true;
        }

        if (started && !gameOver)
        {
            Vector3 direction = ReadDirection();
            float speed = ReadSpeed(speedLevel);
            UpdateVelocity(velocity, direction, speed, deltaTime);
            MovePlayer(playerPosition, velocity, deltaTime);
            AddDust(puffs, playerPosition, direction, velocity);
            UpdateDust(puffs, deltaTime);
            UpdateFacing(facing, direction);
            UpdateRunTime(runTime, direction, deltaTime);
            UpdateBox(boxPosition, boxShoe, misses, deltaTime, fallSpeed, carried, puffs, playerPosition);
            CheckCatch(boxPosition, boxShoe, playerPosition, carried, fallSpeed);
            CheckSell(playerPosition, carried, money);
            CheckBuy(playerPosition, money, speedLevel);
            FollowPlayer(camera, playerPosition);
        }

        if (gameOver && IsKeyPressed(KEY_R))
        {
            ResetGame(misses, money, carried, boxPosition, boxShoe, playerPosition, velocity, fallSpeed, speedLevel);
        }

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode3D(camera);
        DrawPlane({ 0.0f, 0.0f, 0.0f }, { FLOOR_SIZE, FLOOR_SIZE }, DARKGRAY);
        DrawCubeV(SHOP_PLACE, SHOP_SIZE, DARKPURPLE);
        DrawCylinder({ boxPosition.x, 0.0f, boxPosition.z }, SHADOW_RADIUS, SHADOW_RADIUS, SHADOW_HEIGHT, 16, BLACK);
        DrawDust(puffs);
        DrawPlayer(playerPosition, carried, facing, runTime, IsSprinting(velocity));
        DrawCube(boxPosition, BOX_SIZE, BOX_SIZE, BOX_SIZE, boxShoe.color);
        EndMode3D();

        if (started && !gameOver)
        {
            DrawHud(carried, money, misses, boxShoe);
            DrawShop(playerPosition);
        }

        if (!started)
        {
            DrawStartScreen();
        }

        if (gameOver)
        {
            DrawCentered("GAME OVER", GAMEOVER_Y, GAMEOVER_SIZE, WHITE);
            DrawCentered(TextFormat("Money: %i", money), MONEY_Y, GAMEOVER_SIZE, GREEN);
            DrawCentered(TextFormat("Press R to Reset"), PRESSR_Y, GAMEOVER_SIZE, PURPLE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}