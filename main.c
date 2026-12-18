#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include "src/const.h"
#include "src/point_graph.h"
#include "src/draw.h"
#include "src/particle.h"
#include "src/vecmath.h"
#include "src/particle_system.h"


int main() {

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Ideal Gas Simulator");
    SetTargetFPS(60);

    // Font defFont = LoadFont("cmuntb.ttf");

    PointGraph* testTriangle = makeRegularPolygon(4,
        (Vector2){ SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 },
        (Vector2){ 0, -400 } // 4 meters
    );
    const float totalWallLength = getTotalLength(testTriangle);

    ParticleSystem* particleSystem = initParticleSystem(500);
    float currentPressure = 0.0f;

    for (int i = 0; i < 500; i++) {
        Particle* p = &particleSystem->particles[i];
        p->position = (Vector2){ SCREEN_WIDTH/2 + randfRange(-200, 200), SCREEN_HEIGHT/2 + randfRange(-200, 200) };
        p->mass = 39.95f; // argon!
        
        const float angle = randfRange(-PI, PI);
        p->velocity = Vector2Scale((Vector2){ cosf(angle), sinf(angle) }, 1);
    }
    setUpParticles(particleSystem, 39.95f, 273.15f); // standard temperature

    //for (int i = 0; i < testTriangle->pointCount; i++) printVec(testTriangle->points[i]);
    float tempChange = 0.0f;

    int frame = 0;
    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();

        updateSystem(particleSystem, testTriangle);

        raiseTemperature(particleSystem, tempChange * dt);

        if (frame % PRESSURE_WAIT_TIME == 0) {
            currentPressure = getPressure(totalWallLength, dt);
            pressureThisFrame = 0.0f;
        }
        
        BeginDrawing();
        ClearBackground(BLACK);

            drawPoints(testTriangle, 5, WHITE);
            //drawNormals(testTriangle, 20, 5, BLUE);
            
            drawSystem(particleSystem, GREEN);

                                                                            // Pa to atm
            DrawText(TextFormat("Current Pressure: %.03e atm", currentPressure * 9.86923e-6), 30, 30, 30, WHITE);
            DrawText(TextFormat("Total KE: %.03e J", getTotalKE(particleSystem)), 30, 70, 30, WHITE);
            DrawText(TextFormat("Temperature: %.03f K", getTemperature(particleSystem)), 30, 110, 30, WHITE);

            //drawPartitionSet(particleSystem->partition);

            drawLegend((Vector2){ 30, SCREEN_HEIGHT - 35 }, 500, 5);

            const float tempChangeRange = 30.0f;
            if (!GuiSliderBar((Rectangle){ SCREEN_WIDTH - 200, SCREEN_HEIGHT - 50, 180, 30 },
                "-", "+", &tempChange, -tempChangeRange, tempChangeRange
            )) {
                tempChange = 0.0f;
            }

        EndDrawing();
        frame++;
    }
    CloseWindow();

    freePointGraph(testTriangle);
    freeParticleSystem(particleSystem);

    return 0;
}