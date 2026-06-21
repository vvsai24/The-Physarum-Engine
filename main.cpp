#include <iostream>
#include <algorithm>
#include <cmath>
#include <random>
#include "Engine.hpp"

const int   WIDTH      = 1024;
const int   HEIGHT     = 1024;
const int   NUM_AGENTS = 10000;
constexpr float PI     = 3.14159265358979f;

// Static RNG shared by all agents (single-threaded, so no synchronization needed).
static std::mt19937& globalRng() {
    static std::mt19937 rng(std::random_device{}());
    return rng;
}

static bool inBounds(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

static void setTrail(float* grid, int x, int y, float value) {
    if (inBounds(x, y)) {
        grid[y * WIDTH + x] = value;
    }
}

struct Agent {
    float x, y;
    float angle;
    float speed;

    // Tunable parameters (shared defaults; experiment to change network behaviour).
    static constexpr float turnAngle          = PI / 10.0f;
    static constexpr float sensorAngleOffset  = PI / 3.0f;
    static constexpr float sensorDistance     = 20.0f;
    static constexpr float REPULSION          = -10.0f;

    // Sample pheromone strength at one sensor; off-screen sensors return a
    // strong negative value so the agent steers away from the wall.
    float sampleSensor(const float* readGrid, float sensorAngle) const {
        int sx = static_cast<int>(x + sensorDistance * std::cos(sensorAngle));
        int sy = static_cast<int>(y + sensorDistance * std::sin(sensorAngle));
        if (!inBounds(sx, sy)) return REPULSION;
        return readGrid[sy * WIDTH + sx];
    }

    // Jeff Jones steering: read pheromones at three forward sensors and turn
    // toward the strongest. Ties (or "forward weakest") are broken randomly.
    void senseAndSteer(const float* readGrid) {
        float weightL = sampleSensor(readGrid, angle + sensorAngleOffset);
        float weightF = sampleSensor(readGrid, angle);
        float weightR = sampleSensor(readGrid, angle - sensorAngleOffset);

        std::uniform_int_distribution<int> coin(0, 1);
        auto& rng = globalRng();

        if (weightF > weightL && weightF > weightR) {
            // Rule A: forward strongest -> keep going straight.
        } else if (weightF < weightL && weightF < weightR) {
            // Rule B: forward weakest -> random turn (e.g. head-on into a wall).
            angle += (coin(rng) == 0) ? turnAngle : -turnAngle;
        } else if (weightL > weightR) {
            angle += turnAngle;        // Rule C: left stronger -> turn left.
        } else if (weightR > weightL) {
            angle -= turnAngle;        // Rule D: right stronger -> turn right.
        } else {
            // Rule E: left == right (and forward not max) -> random turn to break symmetry.
            angle += (coin(rng) == 0) ? turnAngle : -turnAngle;
        }
    }
};

int main() {
    RenderEngine engine(WIDTH, HEIGHT);
    if (!engine.init()) {
        std::cerr << "Failed to initialize graphics engine!" << std::endl;
        return -1;
    }

    // Double buffer: readGrid is the snapshot we sense from, writeGrid is what
    // we build this frame. Pointers are swapped at the end of every frame.
    float* readGrid  = new float[WIDTH * HEIGHT]();
    float* writeGrid = new float[WIDTH * HEIGHT]();
    Agent* agents    = new Agent[NUM_AGENTS];

    auto& rng = globalRng();
    std::uniform_real_distribution<float> distX(0.0f, static_cast<float>(WIDTH));
    std::uniform_real_distribution<float> distY(0.0f, static_cast<float>(HEIGHT));
    std::uniform_real_distribution<float> distAngle(0.0f, 2.0f * PI);
    std::uniform_real_distribution<float> distSpeed(1.0f, 3.0f);

    for (int i = 0; i < NUM_AGENTS; ++i) {
        agents[i].x     = distX(rng);
        agents[i].y     = distY(rng);
        agents[i].angle = distAngle(rng);
        agents[i].speed = distSpeed(rng);
    }

    const float decayFactor = 0.99f;

    while (!engine.shouldClose()) {
        // --- Step A: diffuse (3x3 box blur) + decay readGrid into writeGrid. ---
        // Reading from readGrid only, writing to writeGrid only -> no race condition.
        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                float sum = 0.0f;
                for (int dy = -1; dy <= 1; ++dy) {
                    for (int dx = -1; dx <= 1; ++dx) {
                        int nx = x + dx;
                        int ny = y + dy;
                        if (inBounds(nx, ny)) {
                            sum += readGrid[ny * WIDTH + nx];
                        }
                    }
                }
                float averageBlur = sum / 9.0f;
                writeGrid[y * WIDTH + x] = averageBlur * decayFactor;
            }
        }

        // --- Step B: sense, steer, move, deposit on writeGrid. ---
        for (int i = 0; i < NUM_AGENTS; ++i) {
            agents[i].senseAndSteer(readGrid);

            agents[i].x += std::cos(agents[i].angle) * agents[i].speed;
            agents[i].y += std::sin(agents[i].angle) * agents[i].speed;

            // Safety bounce in case the sensors fail to redirect in time.
            if (agents[i].x < 0.0f) {
                agents[i].x = 0.0f;
                agents[i].angle = PI - agents[i].angle;
            } else if (agents[i].x >= WIDTH) {
                agents[i].x = WIDTH - 1.0f;
                agents[i].angle = PI - agents[i].angle;
            }
            if (agents[i].y < 0.0f) {
                agents[i].y = 0.0f;
                agents[i].angle = -agents[i].angle;
            } else if (agents[i].y >= HEIGHT) {
                agents[i].y = HEIGHT - 1.0f;
                agents[i].angle = -agents[i].angle;
            }

            setTrail(writeGrid,
                     static_cast<int>(agents[i].x),
                     static_cast<int>(agents[i].y),
                     1.0f);
        }

        // --- Step C: render the freshly built frame. ---
        engine.renderFrame(writeGrid);

        // --- Step D: swap pointers. Next frame senses from what we just drew. ---
        std::swap(readGrid, writeGrid);
    }

    delete[] readGrid;
    delete[] writeGrid;
    delete[] agents;
    engine.shutdown();
    return 0;
}
