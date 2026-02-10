#define _CRT_SECURE_NO_WARNINGS // must be BEFORE any includes on MSVC/UCRT

#include "include/raylib.h"
#include <math.h>
#include <time.h>

#define WIDTH 600
#define HEIGHT 600
#define RADIUS (HEIGHT * 0.4f)

// Defining the center point cords
const float xCenter = WIDTH / 2.0f;
const float yCenter = HEIGHT / 2.0f;
const Vector2 center = {xCenter, yCenter};

// Marker length
const float hoursHandMarker = RADIUS * 0.4f;
const float minuteHandMarker = RADIUS * 0.65f;
const float secondHandMarker = RADIUS * 0.8f;

// Seconds marker drawing function
void DrawSecondHand(struct tm *t) {
  float alpha_deg = ((float)(t->tm_sec)) * 360.0 / 60.0;

  float x_outer = center.x + secondHandMarker * sinf(alpha_deg * DEG2RAD);
  float y_outer = center.y - secondHandMarker * cosf(alpha_deg * DEG2RAD);
  Vector2 outer = {x_outer, y_outer};

  DrawLineEx(center, outer, 2.0f, BLUE);
}

// Minutes marker drawing function
void DrawMinuteHand(struct tm *t) {
  float second_alpha_progress = (t->tm_sec) / 60.0f;
  float alpha_deg = ((float)(t->tm_min)) * 6.0f + 6.0f * second_alpha_progress;

  float x_outer = center.x + minuteHandMarker * sinf(alpha_deg * DEG2RAD);
  float y_outer = center.y - minuteHandMarker * cosf(alpha_deg * DEG2RAD);
  Vector2 outer = {x_outer, y_outer};

  DrawLineEx(center, outer, 6.0f, ORANGE);
}

// Hours marker drawing function
void DrawHourHand(struct tm *t) {
  float min_alpha_progress = (t->tm_min) / 60.0f;
  float alpha_deg =
      ((float)(t->tm_hour % 12)) * 30.0f + 30.0f * min_alpha_progress;

  float x_outer = center.x + hoursHandMarker * sinf(alpha_deg * DEG2RAD);
  float y_outer = center.y - hoursHandMarker * cosf(alpha_deg * DEG2RAD);

  Vector2 outer = {x_outer, y_outer};

  DrawLineEx(center, outer, 10.0f, RED);
}

// Clock markers drawing function
void drawClockMarkers() {
  float alpha_deg = 0.0f;

  for (int i = 0; i < 60; i++) {
    float outerPos = 0.98f;
    float innerPos = 0.98 - (i % 5 == 0 ? 0.12 : 0.08);
    float x_inner = center.x + RADIUS * innerPos * sinf(alpha_deg * DEG2RAD);
    float y_inner = center.y + RADIUS * innerPos * cosf(alpha_deg * DEG2RAD);
    Vector2 inner = {x_inner, y_inner};

    float x_outer = center.x + RADIUS * outerPos * sinf(alpha_deg * DEG2RAD);
    float y_outer = center.y + RADIUS * outerPos * cosf(alpha_deg * DEG2RAD);
    Vector2 outer = {x_outer, y_outer};

    DrawLineEx(inner, outer, (i % 5 == 0 ? 3.0 : 2.5), GRAY);

    alpha_deg += 360.0f / 60.0f;
  }
}

int main() {
  // Time var and struct
  time_t now;
  struct tm t;

  // Inital raylib config
  SetConfigFlags(FLAG_MSAA_4X_HINT);
  InitWindow(WIDTH, HEIGHT, "Analog Clock");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    now = time(NULL);
    localtime_s(&t, &now); // safe Windows version

    BeginDrawing();
    ClearBackground(BLACK);

    DrawCircleV(center, RADIUS, RAYWHITE);     // Main clock frame
    drawClockMarkers();                        // Clock marks
    DrawHourHand(&t);                          // House marker
    DrawMinuteHand(&t);                        // Minutes marker
    DrawSecondHand(&t);                        // Seconds marker
    DrawCircleV(center, RADIUS * 0.05f, BLUE); // Inner clock circle

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
