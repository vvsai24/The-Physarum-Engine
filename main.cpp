#include <iostream>
#include <algorithm>
#include <cmath>
#include <random>
#include "Engine.hpp"

const int WIDTH      = 1024;
const int HEIGHT     = 1024;
const int NUM_AGENTS = 10000;

// Agent state: position, velocity, acceleration.
// Angular velocity (omega) is global; each agent's direction of rotation
// is encoded in the sign of its initial velocity components.
struct Agent {
    float x,  y;
    float vx, vy;
    float ax, ay;
};

void setTrail(float *grid, int x, int y, float value) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        grid[y * WIDTH + x] = value;
    }
}

int main() {
    RenderEngine engine(WIDTH, HEIGHT);
    if (!engine.init()) {
        std::cerr << "Failed to initialize graphics engine!" << std::endl;
        return -1;
    }

    float* trailGrid = new float[WIDTH * HEIGHT];
    Agent* agents    = new Agent[NUM_AGENTS];

    // Random initial positions; random rotation direction (CW or CCW) per agent.
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> distX(0.0f, static_cast<float>(WIDTH));
    std::uniform_real_distribution<float> distY(0.0f, static_cast<float>(HEIGHT));
    std::uniform_int_distribution<int>    distDir(0, 1);

    const float cx       = WIDTH  * 0.5f;
    const float cy       = HEIGHT * 0.5f;
    const float omega    = 0.015f;          // angular speed (radians per frame)
    const float omegaSq  = omega * omega;   // for centripetal acceleration

    for (int i = 0; i < NUM_AGENTS; ++i) {
        agents[i].x = distX(rng);
        agents[i].y = distY(rng);

        // Vector from center to agent.
        float rx = agents[i].x - cx;
        float ry = agents[i].y - cy;

        // sign = +1 for anticlockwise, -1 for clockwise (chosen uniformly).
        float sign = (distDir(rng) == 0) ? 1.0f : -1.0f;

        // Initial velocity is perpendicular to the radius, magnitude |r| * omega.
        // Rotating (rx, ry) by +90 deg gives (-ry, rx); the sign flips for CW.
        agents[i].vx = -sign * omega * ry;
        agents[i].vy =  sign * omega * rx;

        // Centripetal acceleration points toward center, magnitude omega^2 * |r|.
        agents[i].ax = -omegaSq * rx;
        agents[i].ay = -omegaSq * ry;
    }

    while (!engine.shouldClose()) {
        // Clear the trail grid for the new frame.
        std::fill(trailGrid, trailGrid + (WIDTH * HEIGHT), 0.0f);

        for (int i = 0; i < NUM_AGENTS; ++i) {
            // Acceleration always points from the agent toward the center.
            agents[i].ax = -omegaSq * (agents[i].x - cx);
            agents[i].ay = -omegaSq * (agents[i].y - cy);

            // Semi-implicit (symplectic) Euler: update velocity first, then position.
            // This is energy-conserving on harmonic motion, so orbits don't spiral out.
            agents[i].vx += agents[i].ax;
            agents[i].vy += agents[i].ay;
            agents[i].x  += agents[i].vx;
            agents[i].y  += agents[i].vy;

            // Boundary handling: agents outside the grid are simply not drawn
            // (setTrail's bounds check makes this a no-op for them).
            int gridX = static_cast<int>(agents[i].x);
            int gridY = static_cast<int>(agents[i].y);
            setTrail(trailGrid, gridX, gridY, 1.0f);
        }

        engine.renderFrame(trailGrid);
    }

    delete[] trailGrid;
    delete[] agents;
    engine.shutdown();
    return 0;
}
