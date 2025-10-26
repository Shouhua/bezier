#include <raylib.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "imgui.h"
#include "rlImGui.h"

#define CICLE_COLOR ((Color){0, 0, 0, 255})
#define LINE_COLOR ((Color){123, 123, 0, 255})
#define CIRCLE_RADIUS 5
#define LINE_STROKE 2

#define MAX_POINTS 100
typedef struct {
    Vector2 data[MAX_POINTS];
    unsigned int count;
} Points;

#define DLERP(type)                                                                                                    \
    type lerp_##type(type y1, type y2, type t) { return (y2 - y1) * t + y1; }

DLERP(float)

#define DVEC2(name, operator)                                                                                          \
    Vector2 vec2_##name(Vector2 a, Vector2 b) { return (Vector2){a.x operator b.x, a.y operator b.y }; }

DVEC2(add, +);
DVEC2(sub, -);
DVEC2(mul, *);
DVEC2(div, /);

Vector2 vec2_scale(Vector2 v, float p) { return (Vector2){v.x * p, v.y * p}; }

Vector2 lerp_vec2(Vector2 y1, Vector2 y2, float t) { return vec2_add(vec2_scale(vec2_sub(y2, y1), t), y1); }

Vector2 bezier_sample(Points *points, float p) {
    int n = points->count;
    Vector2 lerpArray[MAX_POINTS];
    memcpy(lerpArray, points->data, n * sizeof(Vector2));
    while (n > 1) {
        for (unsigned int i = 0; i < n - 1; i++) {
            lerpArray[i] = lerp_vec2(lerpArray[i], lerpArray[i + 1], p);
        }
        n--;
    }
    return lerpArray[0];
}

void draw_bezier_curve(Points *points, float s) {
    for (float p = 0.0f; p <= 1.0f; p += s) {
        Vector2 begin = bezier_sample(points, p);
        Vector2 end = bezier_sample(points, p + s);
        DrawLineEx(begin, end, LINE_STROKE, LINE_COLOR);
    }
}

void draw_points_and_control_line(Points *points) {
    int n = points->count;
    if (n == 1) {
        DrawCircleV(points->data[0], CIRCLE_RADIUS, CICLE_COLOR);
    }
    if (n > 1) {
        for (unsigned int i = 0; i < n - 1; i++) {
            DrawCircleV(points->data[i], CIRCLE_RADIUS, CICLE_COLOR);
            DrawCircleV(points->data[i + 1], CIRCLE_RADIUS, CICLE_COLOR);
            DrawLineEx(points->data[i + 1], points->data[i], LINE_STROKE, RED);

            // Vector2 lerpCircle = lerp_vec2(points->data[i], points->data[i + 1], (sin(GetTime()) + 1) / 2);
            // DrawCircleV(lerpCircle, CIRCLE_RADIUS, CICLE_COLOR);
        }
    }
}

void draw_bezier(Points *points, float step) {
    draw_points_and_control_line(points);
    draw_bezier_curve(points, step);
}

int CheckDrag(Points *points, Vector2 mousePosition) {
    int dragIndex = -1;
    for (int i = 0; i <= points->count; i++) {
        if (CheckCollisionPointCircle(mousePosition, points->data[i], CIRCLE_RADIUS)) {
            return i;
        }
    }
    return dragIndex;
}

void clear_points(Points *points) { points->count = 0; }

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Bezier Curve");
    SetTargetFPS(60);
    Points points = {0};
    bool isDrag = false;
    int dragCircleIndex = -1;
    float xOffset = 0.0f;
    float yOffset = 0.0f;
    float step = 0.001;

    rlImGuiSetup(true);

    while (!WindowShouldClose()) {
        Vector2 mousePosition = GetMousePosition();
        if (!ImGui::GetIO().WantCaptureMouse) {
            if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
                if (isDrag && dragCircleIndex >= 0) {
                    points.data[dragCircleIndex].x = mousePosition.x + xOffset;
                    points.data[dragCircleIndex].y = mousePosition.y + yOffset;
                }
            }
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                dragCircleIndex = CheckDrag(&points, mousePosition);
                if (dragCircleIndex > -1) {
                    isDrag = true;
                    xOffset = points.data[dragCircleIndex].x - mousePosition.x;
                    yOffset = points.data[dragCircleIndex].y - mousePosition.y;
                }
            }
            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                if (!isDrag) {
                    if (points.count == MAX_POINTS) {
                        // max point count
                    } else {
                        points.data[points.count++] = mousePosition;
                    }
                }
                isDrag = false;
                dragCircleIndex = -1;
            }
        }
        BeginDrawing();
        ClearBackground(GRAY);

        // start ImGui Conent
        rlImGuiBegin();

        // show ImGui Content
        bool open = true;
        if (ImGui::Begin("Control Window", &open)) {
            ImGui::Text("FPS: %d", GetFPS());
            ImGui::SliderFloat("Curve Step", &step, 0.001f, 0.999f);
            if (ImGui::Button("Clear")) {
                clear_points(&points);
            }
        }
        ImGui::End();
        rlImGuiEnd();

        {
            draw_bezier(&points, step);
        }
        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
