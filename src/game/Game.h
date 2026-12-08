
#pragma once

#include "raylib.h"
#include "Player.h"
#include "Traffic.h"

#include <vector>
#include <algorithm>
#include <cmath>

enum class GameState
{
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER
};

struct Game
{
    Player player;
    std::vector<Traffic> traffic;

    GameState state = GameState::MENU;

    float distance = 0.0f;
    float roadSpeed = 300.0f;
    float spawnTimer = 0.0f;
    float pickupTimer = 0.0f;
    float nextPickupTime = 2.0f;
    float nitroTimer = 0.0f;
    float roadOffset = 0.0f;
    float pickupY = -100.0f;

    int pickupLane = 1;
    int nitroCharges = 1;
    int nextLaneToSpawn = 0;

    bool pickupActive = false;
    bool shouldQuit = false;

    void reset()
    {
        player = Player{};
        traffic.clear();

        distance = 0.0f;
        roadSpeed = 300.0f;
        spawnTimer = 0.0f;
        pickupTimer = 0.0f;
        nextPickupTime = 2.0f;
        nitroTimer = 0.0f;
        roadOffset = 0.0f;
        pickupY = -100.0f;

        pickupLane = 1;
        nitroCharges = 1;
        nextLaneToSpawn = 0;

        pickupActive = false;
        state = GameState::PLAYING;
    }

    Rectangle pickupBounds() const
    {
        float x = 60.0f + pickupLane * 140.0f + 50.0f;
        return {x, pickupY, 40.0f, 40.0f};
    }

    bool isLaneSafe(int lane) const
    {
        for (const auto& car : traffic)
        {
            if (car.lane == lane &&
                car.y > -350.0f &&
                car.y < 1000.0f &&
                std::fabs(car.y + 110.0f) < 260.0f)
            {
                return false;
            }
        }

        return true;
    }

    bool laneHasTrafficNearSpawn(int lane) const
    {
        for (const auto& car : traffic)
        {
            if (car.lane == lane &&
                car.y > -300.0f &&
                car.y < 180.0f)
            {
                return true;
            }
        }

        return false;
    }

    void spawnTraffic()
    {
        if (traffic.size() >= 8)
            return;

        // Try all three lanes, starting with the next
        // lane in the rotation.
        for (int attempt = 0; attempt < 3; attempt++)
        {
            int lane = (nextLaneToSpawn + attempt) % 3;

            if (!isLaneSafe(lane))
                continue;

            // Do not block all three lanes at the
            // same incoming traffic level.
            int other1 = (lane + 1) % 3;
            int other2 = (lane + 2) % 3;

            if (laneHasTrafficNearSpawn(other1) &&
                laneHasTrafficNearSpawn(other2))
            {
                continue;
            }

            Color colors[] = {
                BLUE, YELLOW, WHITE, PURPLE, ORANGE
            };

            int colorChoice = GetRandomValue(0, 4);

            traffic.emplace_back(
                lane,
                -110.0f,
                50.0f,
                colors[colorChoice]
            );

            nextLaneToSpawn = (lane + 1) % 3;
            return;
        }
    }

    void spawnPickup()
    {
        if (pickupActive)
            return;

        std::vector<int> safeLanes;

        for (int lane = 0; lane < 3; lane++)
        {
            if (!laneHasTrafficNearSpawn(lane))
                safeLanes.push_back(lane);
        }

        if (safeLanes.empty())
            return;

        int selected = GetRandomValue(
            0,
            (int)safeLanes.size() - 1
        );

        pickupLane = safeLanes[selected];
        pickupY = -60.0f;
        pickupActive = true;
    }

    void update(float dt)
    {
        if (shouldQuit)
            return;

        if (state == GameState::MENU)
        {
            Rectangle playButton = {150, 420, 240, 70};
            Rectangle quitButton = {150, 520, 240, 70};
            Vector2 mouse = GetMousePosition();

            if (IsKeyPressed(KEY_ENTER) ||
                (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                 CheckCollisionPointRec(mouse, playButton)))
            {
                reset();
            }

            if (IsKeyPressed(KEY_Q) ||
                (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                 CheckCollisionPointRec(mouse, quitButton)))
            {
                shouldQuit = true;
            }

            return;
        }

        if (state == GameState::GAME_OVER)
        {
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_R))
                reset();

            if (IsKeyPressed(KEY_Q))
                shouldQuit = true;

            return;
        }

        if (state == GameState::PAUSED)
        {
            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER))
                state = GameState::PLAYING;

            if (IsKeyPressed(KEY_Q))
                shouldQuit = true;

            return;
        }

        if (IsKeyPressed(KEY_ESCAPE))
        {
            state = GameState::PAUSED;
            return;
        }

        player.update();

        // Normal speed increases with distance.
        float normalSpeed = 300.0f + distance * 100.0f;

        if (normalSpeed > 500.0f)
            normalSpeed = 500.0f;

        roadSpeed = normalSpeed;

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
            roadSpeed += 100.0f;
        else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
            roadSpeed -= 100.0f;

        if (roadSpeed > 500.0f)
            roadSpeed = 500.0f;

        if (roadSpeed < 180.0f)
            roadSpeed = 180.0f;

        // Nitro boost.
        if (IsKeyPressed(KEY_SPACE) &&
            nitroCharges > 0 &&
            nitroTimer <= 0.0f)
        {
            nitroCharges--;
            nitroTimer = 2.0f;
        }

        if (nitroTimer > 0.0f)
        {
            roadSpeed = 700.0f;
            nitroTimer -= dt;

            if (nitroTimer < 0.0f)
                nitroTimer = 0.0f;
        }

        // Scrolling road.
        roadOffset += roadSpeed * dt;

        while (roadOffset >= 80.0f)
            roadOffset -= 80.0f;

        distance += roadSpeed * dt / 3600.0f;

        // Traffic spawn interval becomes shorter.
        float spawnInterval = 0.75f - distance * 0.08f;

        if (spawnInterval < 0.45f)
            spawnInterval = 0.45f;

        spawnTimer += dt;

        if (spawnTimer >= spawnInterval)
        {
            spawnTraffic();
            spawnTimer = 0.0f;
        }

        // Random nitro pickups.
        pickupTimer += dt;

        if (pickupTimer >= nextPickupTime && !pickupActive)
        {
            spawnPickup();
            pickupTimer = 0.0f;

            nextPickupTime =
                (float)GetRandomValue(15, 25) / 10.0f;
        }

        // Update traffic and collision detection.
        for (auto& car : traffic)
        {
            car.update(dt, roadSpeed);

            if (CheckCollisionRecs(
                player.bounds(),
                car.bounds()))
            {
                state = GameState::GAME_OVER;
                return;
            }
        }

        // Move and collect nitro coins.
        if (pickupActive)
        {
            pickupY += roadSpeed * 0.85f * dt;

            if (CheckCollisionRecs(
                player.bounds(),
                pickupBounds()))
            {
                if (nitroCharges < 2)
                    nitroCharges++;

                pickupActive = false;
            }

            if (pickupY > 1000.0f)
                pickupActive = false;
        }

        traffic.erase(
            std::remove_if(
                traffic.begin(),
                traffic.end(),
                [](const Traffic& car)
                {
                    return car.y > 1000.0f;
                }
            ),
            traffic.end()
        );
    }

    void drawRoad() const
    {
        DrawRectangle(0, 0, 540, 960, DARKGRAY);
        DrawRectangle(60, 0, 420, 960, BLACK);

        DrawRectangle(55, 0, 5, 960, SKYBLUE);
        DrawRectangle(480, 0, 5, 960, SKYBLUE);

        for (int y = -80; y < 1040; y += 80)
        {
            int movingY = y + (int)roadOffset;

            DrawRectangle(198, movingY, 4, 40, LIGHTGRAY);
            DrawRectangle(338, movingY, 4, 40, LIGHTGRAY);
        }

        for (int y = -100; y < 1040; y += 100)
        {
            int movingY = (y + (int)(roadOffset * 1.25f)) % 1000;

            DrawRectangle(25, movingY, 18, 5, SKYBLUE);
            DrawRectangle(497, movingY, 18, 5, SKYBLUE);
        }
    }

    void drawPickup() const
    {
        if (!pickupActive)
            return;

        Rectangle coin = pickupBounds();

        int centerX = (int)(coin.x + 20);
        int centerY = (int)(coin.y + 20);

        DrawCircle(centerX, centerY, 23, GOLD);
        DrawCircle(centerX, centerY, 17, YELLOW);

        DrawText("N", centerX - 7, centerY - 11,
                 22, DARKGRAY);
    }

    void drawHUD() const
    {
        DrawText(
            TextFormat("SCORE: %i", (int)(distance * 1000)),
            20, 20, 25, WHITE
        );

        DrawText(
            TextFormat("SPEED: %i KM/H", (int)roadSpeed),
            20, 55, 22, WHITE
        );

        DrawText(
            TextFormat("NITRO: %i", nitroCharges),
            20, 90, 20, SKYBLUE
        );

        DrawText("SPACE: BOOST", 20, 118, 16, WHITE);
        DrawText("ESC: PAUSE", 390, 25, 16, WHITE);
    }

    void draw() const
    {
        if (state == GameState::MENU)
        {
            ClearBackground(BLACK);

            DrawText("NEON DRIVE", 105, 260, 48, SKYBLUE);

            DrawRectangle(150, 420, 240, 70, DARKGRAY);
            DrawText("PLAY", 220, 440, 35, WHITE);

            DrawRectangle(150, 520, 240, 70, DARKGRAY);
            DrawText("QUIT", 220, 540, 35, WHITE);

            return;
        }

        drawRoad();

        for (const auto& car : traffic)
            car.draw();

        drawPickup();
        player.draw();
        drawHUD();

        if (state == GameState::PAUSED)
        {
            DrawRectangle(60, 350, 420, 220, BLACK);

            DrawText("PAUSED", 175, 390, 40, SKYBLUE);
            DrawText("ENTER / ESC: RESUME", 115, 460, 23, WHITE);
            DrawText("Q: QUIT", 205, 510, 22, GRAY);
        }

        if (state == GameState::GAME_OVER)
        {
            DrawRectangle(60, 300, 420, 350, BLACK);

            DrawText("GAME OVER", 130, 350, 38, RED);

            DrawText(
                TextFormat("SCORE: %i", (int)(distance * 1000)),
                145, 425, 25, WHITE
            );

            DrawText(
                TextFormat("DISTANCE: %.2f km", distance),
                125, 470, 23, WHITE
            );

            DrawText("R / ENTER: RETRY", 135, 545, 23, SKYBLUE);
            DrawText("Q: QUIT", 205, 590, 20, GRAY);
        }
    }
};
