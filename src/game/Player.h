
#pragma once

#include "raylib.h"

struct Player
{
    int lane = 1;
    float y = 780.0f;

    Rectangle bounds() const
    {
        const float roadLeft = 60.0f;
        const float laneWidth = 140.0f;
        const float carWidth = 58.0f;
        const float carHeight = 100.0f;

        float x = roadLeft + lane * laneWidth
                  + (laneWidth - carWidth) / 2.0f;

        return {
            x,
            y,
            carWidth,
            carHeight
        };
    }

    void update()
    {
        if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT))
            lane--;

        if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT))
            lane++;

        if (lane < 0)
            lane = 0;

        if (lane > 2)
            lane = 2;
    }

    void draw() const
    {
        Rectangle car = bounds();

        // Main car body
        DrawRectangleRounded(
            car,
            0.18f,
            8,
            RED
        );

        // Front windshield
        DrawRectangle(
            (int)car.x + 10,
            (int)car.y + 16,
            38,
            25,
            MAROON
        );

        // Rear window
        DrawRectangle(
            (int)car.x + 8,
            (int)car.y + 78,
            42,
            10,
            DARKGRAY
        );

        // Headlights
        DrawRectangle(
            (int)car.x + 7,
            (int)car.y + 5,
            10,
            5,
            YELLOW
        );

        DrawRectangle(
            (int)car.x + 41,
            (int)car.y + 5,
            10,
            5,
            YELLOW
        );
    }
};
