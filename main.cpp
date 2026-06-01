#include <iostream>
#include <cstdint>

// Define constant height and width for the simulation space
const int WIDTH = 16;
const int HEIGHT = 16;

// This function checks whether the given coordinates (x, y),
// lie within the simulation bounds
bool validCoordinates(int x, int y)
{
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

// 2D to 1D : updates the value for the flattened grid
void setTrail(float *grid, int x, int y, float value)
{
    if (validCoordinates(x, y))
    {
        grid[y * WIDTH + x] = value;
    }
}

// 2D to 1D : returns the value of trail at coordinate (x, y) if they are within
// the bounds, otherwise returns 0.0f.
float getTrail(const float *grid, int x, int y)
{
    if (validCoordinates(x, y))
    {
        return grid[y * WIDTH + x];
    }
    else
    {
        return 0.0f;
    }
}

int main()
{
    std::cout << "Initializing Memory for Physarum Engine..." << std::endl;

    // The State Grid : Grid(i, j) = 0 for Air, 1 for Wall, 2 for Food
    // The Trail Grid : Each grid point stores the floating point value
    // of the pheromone trail.
    uint8_t* stateGrid = new uint8_t[WIDTH * HEIGHT]();
    float*   trailGrid = new float[WIDTH * HEIGHT]();

    std::cout << "Memory Allocated Successfully" << std::endl;

    // Sandbox Experiment
    // Draw a solid 8x8 square of 1.0f's centered inside the 16x16 grid.
    // A centered 8x8 block in a 16x16 grid spans x,y in [4, 12).
    const int SQUARE_SIZE = 8;
    const int startX = (WIDTH  - SQUARE_SIZE) / 2;   // 4
    const int startY = (HEIGHT - SQUARE_SIZE) / 2;   // 4
    const int endX   = startX + SQUARE_SIZE;         // 12
    const int endY   = startY + SQUARE_SIZE;         // 12

    for (int y = startY; y < endY; ++y)
    {
        for (int x = startX; x < endX; ++x)
        {
            setTrail(trailGrid, x, y, 1.0f);
        }
    }

    // Verify by printing the entire 16x16 grid to the console.
    std::cout << "Trail Grid (" << WIDTH << "x" << HEIGHT << "):" << std::endl;
    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            std::cout << getTrail(trailGrid, x, y) << " ";
        }
        std::cout << std::endl;
    }

    // Free the Heap memory to prevent leaks
    delete[] stateGrid;
    delete[] trailGrid;

    std::cout << "Memory freed. Engine shutdown." << std::endl;
    return 0;
}
