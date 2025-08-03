#include "common.h"

// Screen size

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100
#define BALL_SIZE 10

int leftscore = 0;
int rightscore = 0;

int main(void)
{
    // IMPORTANT FUNCTION
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "CPong");
    SetTargetFPS(60);

    // Dimensione finistra
    Vector2 scale = GetWindowScaleDPI();
    printf("Scale X : %.2f, Scale Y: %.2f\n", scale.x, scale.y);
    // posizione dei padle
    Rectangle leftpadle = {50, SCREEN_HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Rectangle rightpadle = {SCREEN_WIDTH - 50 - PADDLE_WIDTH, SCREEN_HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT};

    // posizione e velocita vettori palla e la sua velocità
    Vector2 ballposition = {SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
    Vector2 ballspeed = {5, 3};

    while (!WindowShouldClose())
    {
        // moviemtno paddle sinistro
        if (IsKeyDown(KEY_W))
            leftpadle.y -= 5;
        if (IsKeyDown(KEY_S))
            leftpadle.y += 5;

        // movimento paddle destro
        if (IsKeyDown(KEY_UP))
            rightpadle.y -= 5;
        if (IsKeyDown(KEY_DOWN))
            rightpadle.y += 5;

        if (leftpadle.y < 0)
            leftpadle.y = 0;
        if (leftpadle.y + PADDLE_HEIGHT > SCREEN_HEIGHT)
            leftpadle.y = SCREEN_HEIGHT - PADDLE_HEIGHT;
        if (rightpadle.y < 0)
            rightpadle.y = 0;
        if (rightpadle.y + PADDLE_HEIGHT > SCREEN_HEIGHT)
            rightpadle.y = SCREEN_HEIGHT - PADDLE_HEIGHT;

        // movimento palla
        ballposition.x += ballspeed.x;
        ballposition.y += ballspeed.y;

        if (ballposition.y <= 0 || ballposition.y + BALL_SIZE >= SCREEN_HEIGHT)
            ballspeed.y *= -1;

        // Definisci un rettangolo per la pallina
        Rectangle ballRect = {ballposition.x, ballposition.y, BALL_SIZE, BALL_SIZE};

        // Controlla la collisione con i due paddle
        if (CheckCollisionRecs(ballRect, leftpadle))
        {
            ballspeed.x = fabs(ballspeed.x); // assicura che vada verso destra
            ballposition.x = leftpadle.x + leftpadle.width + 1;

        }

        if (CheckCollisionRecs(ballRect, rightpadle))
        {
            ballspeed.x = -fabs(ballspeed.x); // assicura che vada verso sinistra
            ballposition.x = rightpadle.x - BALL_SIZE - 1;

        }

        if (ballposition.x < 0)
        {
            rightscore++;
            ballposition = (Vector2){SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
            ballspeed.x *= -1;
        }
        if (ballposition.x > SCREEN_WIDTH)
        {
            leftscore++;
            ballposition = (Vector2){SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
            ballspeed.x *= -1;
        }

        // disegno
        BeginDrawing();
        ClearBackground(BLACK);

        DrawRectangleRec(leftpadle, WHITE);
        DrawRectangleRec(rightpadle, WHITE);
        DrawRectangle(ballposition.x, ballposition.y, BALL_SIZE, BALL_SIZE, WHITE);

        DrawText(TextFormat("%d", leftscore), SCREEN_WIDTH / 4, 20, 40, WHITE);
        DrawText(TextFormat("%d", rightscore), 3 * SCREEN_WIDTH / 4, 20, 40, WHITE);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
