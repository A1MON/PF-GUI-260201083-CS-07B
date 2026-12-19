#include "raylib.h"
#include <string>
using namespace std;

const int GRID = 24;      // artwork is 24 x 24
const int NUM_COLORS = 13;

// FUNCTION: Convert colour codes into RGB colours
Color GetPixelColor(int code)
{
    switch (code)
    {
        case 0:  return {255, 255, 255, 255}; // Background
        case 1:  return {229, 229, 229, 255}; // Silver Hair
        case 2:  return {213, 213, 213, 255}; // Hair Shadow
        case 3:  return {254, 239, 224, 255}; // Skin
        case 4:  return {53, 88, 80, 255};    // Dark Green Eyes
        case 5:  return {152, 208, 173, 255}; // Light Green Eyes
        case 6:  return {255, 255, 255, 255}; // White Clothing
        case 7:  return {237, 209, 125, 255};  // Gold
        case 8:  return {252, 203, 193, 255}; // Cheeks
        case 9:  return {0, 0, 0, 255};       // Black Outline
        case 10: return {165, 58, 46, 255};   // Red Earrings
        case 12: return {254, 219, 205, 255}; // Light Blush
        case 11: return {57, 58, 58, 255};    // Dark Grey
        default: return BLACK;
    }
}

int main()
{
    // WINDOW SETUP
    int screenWidth = 1100;
    int screenHeight = 760;

    InitWindow(screenWidth, screenHeight,
               "Elven Mage | Pixel Art Gallery");

    SetTargetFPS(60);

    // 24 x 24 PIXEL ART
    // 0 = Background      6  = Clothing
    // 1 = Silver hair     7  = Gold
    // 2 = Hair shadow     8  = Cheeks
    // 3 = Skin            9  = Outline
    // 4 = Dark eyes       10 = Red earrings
    // 5 = Light eyes      11 = Dark grey
    // 12 = Light blush

    int artwork[GRID][GRID] =
    {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,9,9,9,9,9,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,9,9,1,1,1,1,1,9,9,9,0,0,0,0,0,0,0},
        {0,0,9,9,0,9,9,1,1,2,2,1,2,2,1,1,1,9,0,9,9,0,0,0},
        {0,9,1,2,9,1,1,1,1,1,1,2,1,1,1,1,1,1,9,2,1,9,0,0},
        {9,1,2,9,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,9,2,1,9,0},
        {9,1,2,9,1,2,1,1,1,1,1,1,1,1,1,1,1,2,1,9,2,1,9,0},
        {9,1,9,1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,9,1,9,0},
        {9,1,9,1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,9,1,9,0},
        {9,1,9,1,1,1,1,2,1,1,1,2,1,1,1,2,1,1,1,1,9,1,9,0},
        {9,1,9,1,1,1,2,1,1,1,2,3,2,1,1,1,2,1,1,1,9,1,9,0},
        {9,1,9,1,1,1,2,1,1,1,3,3,3,1,1,1,2,1,1,1,9,1,9,0},
        {9,1,9,2,1,1,1,1,1,3,3,3,3,3,1,1,1,1,1,2,9,1,9,0},
        {9,1,9,2,2,1,1,9,9,9,3,3,3,9,9,9,1,1,2,2,9,1,9,0},
        {9,1,3,3,8,1,1,3,4,4,3,3,3,4,4,3,1,1,8,3,3,1,9,0},
        {9,1,2,9,3,7,1,12,5,5,3,3,3,5,5,12,1,7,3,9,2,1,9,0},
        {9,1,2,2,9,10,1,8,12,3,3,3,3,3,12,8,1,10,9,2,2,1,9,0},
        {9,1,2,2,0,10,1,9,9,9,10,7,6,9,9,9,1,10,0,2,2,1,9,0},
        {9,1,2,2,0,0,0,0,9,6,6,7,6,6,9,0,0,0,0,2,2,1,9,0},
        {9,1,1,2,0,0,0,9,3,7,7,11,7,7,3,9,0,0,0,2,1,1,9,0},
        {9,1,1,2,0,0,0,0,9,9,6,6,6,9,9,0,0,0,0,2,1,1,9,0},
        {0,9,1,1,0,0,0,0,0,9,11,9,11,9,0,0,0,0,0,1,1,9,0,0},
        {0,0,0,1,0,0,0,0,0,9,9,0,9,9,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    };

    // COLOUR NAMES: 1D STRING ARRAY

    string colorNames[NUM_COLORS] =
    {
        "0 - Background",
        "1 - Silver Hair",
        "2 - Hair Shadow",
        "3 - Skin",
        "4 - Dark Green Eyes",
        "5 - Light Green Eyes",
        "6 - White Clothing",
        "7 - Gold",
        "8 - Cheeks",
        "9 - Black Outline",
        "10 - Red Earrings",
        "11 - Dark Grey",
        "12 - Light Blush"
    };

    // PIXEL COUNT ARRAY

    int colorCounts[NUM_COLORS] = {0};

    int totalCells = GRID * GRID;
    int artworkPixels = 0;
    int colorsUsed = 0;

    // DYNAMICALLY COUNT PIXELS

    for (int row = 0; row < GRID; row++)
    {
        for (int col = 0; col < GRID; col++)
        {
            int code = artwork[row][col];

            colorCounts[code]++;

            if (code != 0)
            {
                artworkPixels++;
            }
        }
    }

    // COUNT DISTINCT ARTWORK COLOURS

    for (int i = 1; i < NUM_COLORS; i++)
    {
        if (colorCounts[i] > 0)
        {
            colorsUsed++;
        }
    }

    // INTERFACE COLOURS

    Color background = {17, 20, 29, 255};
    Color panel = {28, 33, 46, 255};
    Color border = {92, 108, 130, 255};
    Color text = {240, 237, 225, 255};
    Color muted = {165, 175, 187, 255};
    Color accent = {180, 207, 190, 255};

    // GRID POSITIONING (24 * 18 = 432 px, centred in the canvas panel)

    int gridSize = GRID;
    int cellSize = 18;

    int gridX = 145;
    int gridY = 205;

    // MAIN GAME LOOP

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(background);

        // 1. OUTER FRAME

        DrawRectangleLines(20, 20, 1060, 720, border);

        // 2. HEADER

        DrawRectangle(40, 40, 1020, 85, panel);
        DrawRectangleLines(40, 40, 1020, 85, border);

        DrawText("ELVEN MAGE - FRIEREN", 65, 55, 30, text);

        DrawText("PIXEL ARTWORK | PF GUI ASSIGNMENT",
                 67, 92, 14, accent);

        // 3. PIXEL ART CANVAS

        DrawRectangle(40, 140, 650, 520, panel);
        DrawRectangleLines(40, 140, 650, 520, border);

        DrawText("PIXEL ART CANVAS", 65, 155, 18, text);

        // RENDER THE 2D ARRAY USING NESTED LOOPS

        for (int row = 0; row < gridSize; row++)
        {
            for (int col = 0; col < gridSize; col++)
            {
                int x = gridX + col * cellSize;
                int y = gridY + row * cellSize;

                int code = artwork[row][col];

                Color pixelColor = GetPixelColor(code);

                DrawRectangle(
                    x, y,
                    cellSize, cellSize,
                    pixelColor
                );

                DrawRectangleLines(
                    x, y,
                    cellSize, cellSize,
                    {190, 190, 190, 255}
                );
            }
        }

        // 4. COLOUR LEGEND AND STATISTICS

        DrawRectangle(710, 140, 350, 520, panel);
        DrawRectangleLines(710, 140, 350, 520, border);

        DrawText("COLOUR PALETTE", 735, 165, 20, text);

        // DISPLAY COLOUR SWATCHES AND DYNAMIC COUNTS

        for (int i = 0; i < NUM_COLORS; i++)
        {
            int y = 200 + i * 22;

            DrawRectangle(
                737, y,
                20, 20,
                GetPixelColor(i)
            );

            DrawRectangleLines(
                737, y,
                20, 20,
                border
            );

            DrawText(
                colorNames[i].c_str(),
                768, y + 2,
                13, text
            );

            DrawText(
                TextFormat("%d px", colorCounts[i]),
                970, y + 2,
                13, accent
            );
        }

        DrawLine(735, 495, 1035, 495, border);

        // DYNAMIC STATISTICS

        DrawText("PIXEL STATISTICS", 735, 515, 19, text);

        DrawText(
            TextFormat("Total Grid Cells: %d", totalCells),
            735, 550, 15, muted
        );

        DrawText(
            TextFormat("Artwork Pixels: %d", artworkPixels),
            735, 578, 15, muted
        );

        DrawText(
            TextFormat("Colours Used: %d", colorsUsed),
            735, 606, 15, muted
        );

        // 5. FOOTER

        DrawRectangle(40, 675, 1020, 45, panel);
        DrawRectangleLines(40, 675, 1020, 45, border);

        DrawText("STUDENT: AYMEN QAISAR",
                 60, 690, 14, text);

        DrawText("REG NO: # 260201083",
                 350, 690, 14, muted);

        DrawText("SECTION: CS-07B",
                 760, 690, 14, muted);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}