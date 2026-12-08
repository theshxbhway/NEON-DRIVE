
#pragma once

#include "raylib.h"

struct Traffic
{
    int lane;
    float y;
    float speed;
    Color color;

    Traffic(int selectedLane, float startY, float carSpeed, Color carColor)
        : lane(selectedLane),
          y(startY),
          speed(carSpeed),
          color(carColor)
    {
    }

    Rectangle bounds() const
    {
        const float roadLeft = 60.0f;
        const float laneWidth = 140.0f;
        const float carWidth = 58.0f;
        const float carHeight = 100.0f;

        float x = roadLeft + lane * laneWidth
                  + (laneWidth - carWidth) / 2.0f;

        return {x, y, carWidth, carHeight};
    }

    void update(float dt, float roadSpeed)
    {
        // Consistent traffic movement prevents cars
        // from catching up and overlapping each other.
        y += roadSpeed * 0.70f * dt;
    }

    void draw() const
    {
        Rectangle car = bounds();

        DrawRectangleRounded(
            car,
            0.18f,
            8,
            color
        );

        DrawRectangle(
            (int)car.x + 10,
            (int)car.y + 58,
            38,
            25,
            DARKGRAY
        );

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
