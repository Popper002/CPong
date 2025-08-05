#include "common.h"

// Screen size

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100
#define BALL_SIZE 10

int leftscore =  0;
int rightscore = 0;
int scoreLimit = 2; // Default score limit
char scoreLimitText[10] = "2"; // Text input for score limit
bool editingScoreLimit = false; 



void resetGame(Rectangle *leftpaddle, Rectangle *rightpaddle, Vector2 *ballpos, Vector2 *ballvel)
{
    leftscore = 0;
    rightscore = 0;
    
    // Reset paddle positions
    leftpaddle->y = SCREEN_HEIGHT / 2 - PADDLE_HEIGHT / 2;
    rightpaddle->y = SCREEN_HEIGHT / 2 - PADDLE_HEIGHT / 2;
    
    // Reset ball position and velocity
    ballpos->x = SCREEN_WIDTH / 2;
    ballpos->y = SCREEN_HEIGHT / 2;
    ballvel->x = 5;
    ballvel->y = 3;
}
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
    Gamestate = HOME; 
    while (!WindowShouldClose())
    {
        switch (Gamestate)
        {
        case GAMESTART:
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
            
            // Controlla se qualcuno ha vinto DOPO aver disegnato il frame
            if (leftscore == scoreLimit || rightscore == scoreLimit)
            {
                Gamestate = GAMEOVER;
            }
            if(IsKeyPressed(KEY_T))
            {
                Gamestate = STOP; 
            }
            break;

        case GAMEOVER:
            // Controlla se il giocatore vuole riavviare
            if (IsKeyPressed(KEY_R))
            {
                resetGame(&leftpadle, &rightpadle, &ballposition, &ballspeed);
                Gamestate = GAMESTART;
            }
            
            // Controlla se il giocatore vuole tornare alla home
            Vector2 mousePos = GetMousePosition();
            Rectangle homeButton = {SCREEN_WIDTH / 2 - 60, SCREEN_HEIGHT / 2 + 120, 120, 50};
            
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePos, homeButton))
            {
                resetGame(&leftpadle, &rightpadle, &ballposition, &ballspeed);
                Gamestate = HOME;
            }
            
            // Anche con il tasto H per tornare alla home
            if (IsKeyPressed(KEY_H))
            {
                resetGame(&leftpadle, &rightpadle, &ballposition, &ballspeed);
                Gamestate = HOME;
            }

            BeginDrawing();
            ClearBackground(BLACK);
            
            // Disegna i punteggi finali centrati
            DrawText(TextFormat("%d", leftscore), SCREEN_WIDTH / 4, 20, 40, WHITE);
            DrawText(TextFormat("%d", rightscore), 3 * SCREEN_WIDTH / 4, 20, 40, WHITE);
            
            // Disegna il messaggio di game over
            const char* gameOverText = "GAME OVER";
            const char* winnerText;
            if (leftscore > rightscore)
                winnerText = "PLAYER 1 WINS!";
            else
                winnerText = "PLAYER 2 WINS!";
            
            const char* restartText = "Press R to restart";
            const char* homeText = "Press H for Home";
            
            // Centra i testi
            int gameOverWidth = MeasureText(gameOverText, 60);
            int winnerWidth = MeasureText(winnerText, 40);
            int restartWidth = MeasureText(restartText, 20);
            int homeInstrWidth = MeasureText(homeText, 20);
            
            DrawText(gameOverText, SCREEN_WIDTH / 2 - gameOverWidth / 2, SCREEN_HEIGHT / 2 - 60, 60, RED);
            DrawText(winnerText, SCREEN_WIDTH / 2 - winnerWidth / 2, SCREEN_HEIGHT / 2, 40, YELLOW);
            DrawText(restartText, SCREEN_WIDTH / 2 - restartWidth / 2, SCREEN_HEIGHT / 2 + 60, 20, WHITE);
            DrawText(homeText, SCREEN_WIDTH / 2 - homeInstrWidth / 2, SCREEN_HEIGHT / 2 + 85, 20, WHITE);
            
            // Disegna il pulsante Home
            Color buttonColor = CheckCollisionPointRec(mousePos, homeButton) ? DARKGRAY : GRAY;
            DrawRectangleRec(homeButton, buttonColor);
            DrawRectangleLinesEx(homeButton, 2, WHITE);
            
            const char* homeButtonText = "HOME";
            int homeButtonWidth = MeasureText(homeButtonText, 30);
            DrawText(homeButtonText, 
                    homeButton.x + homeButton.width / 2 - homeButtonWidth / 2, 
                    homeButton.y + homeButton.height / 2 - 15, 
                    30, WHITE);
            
            EndDrawing();

            break;
        case STOP:
            BeginDrawing();
            ClearBackground(BLACK);
            int stopWidth = MeasureText("Stop", 60);
            DrawText("STOP",SCREEN_WIDTH / 2  - stopWidth / 2 , SCREEN_HEIGHT / 2 - 60, 60, RED); 
            if(IsKeyPressed(KEY_B))
            {
                Gamestate = GAMESTART; 
            }
            EndDrawing();
            break;
        case HOME:
            // Gestione input per la casella di testo
            if (editingScoreLimit)
            {
                // Gestione input numerico
                int key = GetCharPressed();
                while (key > 0)
                {
                    // Solo numeri da 1 a 9
                    if (key >= '1' && key <= '9' && strlen(scoreLimitText) < 2)
                    {
                        int len = strlen(scoreLimitText);
                        scoreLimitText[len] = (char)key;
                        scoreLimitText[len + 1] = '\0';
                    }
                    key = GetCharPressed();
                }
                
                // Backspace per cancellare
                if (IsKeyPressed(KEY_BACKSPACE) && strlen(scoreLimitText) > 0)
                {
                    scoreLimitText[strlen(scoreLimitText) - 1] = '\0';
                }
                
                // Enter per confermare
                if (IsKeyPressed(KEY_ENTER) && strlen(scoreLimitText) > 0)
                {
                    scoreLimit = atoi(scoreLimitText);
                    editingScoreLimit = false;
                }
                
                // Escape per annullare
                if (IsKeyPressed(KEY_ESCAPE))
                {
                    editingScoreLimit = false;
                    snprintf(scoreLimitText, sizeof(scoreLimitText), "%d", scoreLimit);
                }
            }
            else
            {
                // Click sulla casella di testo per iniziare a modificare
                Vector2 mousePos = GetMousePosition();
                Rectangle textBox = {SCREEN_WIDTH / 2 - 50, SCREEN_HEIGHT / 2 + 60, 100, 40};
                
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePos, textBox))
                {
                    editingScoreLimit = true;
                    strcpy(scoreLimitText, ""); // Clear text when starting to edit
                }
                
                // Press S to start game
                if (IsKeyPressed(KEY_S))
                {
                    Gamestate = GAMESTART;
                }
            }

            BeginDrawing();
            ClearBackground(DARKBLUE); 
            
            // Title
            const char* welcomeText = "WELCOME TO PONG";
            int welcomeWidth = MeasureText(welcomeText, 60); 
            DrawText(welcomeText, SCREEN_WIDTH / 2 - welcomeWidth / 2, SCREEN_HEIGHT / 2 - 120, 60, YELLOW); 
            
            // Score limit label
            const char* scoreLimitLabel = "Score Limit:";
            int labelWidth = MeasureText(scoreLimitLabel, 30);
            DrawText(scoreLimitLabel, SCREEN_WIDTH / 2 - labelWidth / 2, SCREEN_HEIGHT / 2 - 20, 30, WHITE);
            
            // Text box for score limit
            Rectangle textBox = {SCREEN_WIDTH / 2 - 50, SCREEN_HEIGHT / 2 + 60, 100, 40};
            Color boxColor = editingScoreLimit ? LIGHTGRAY : GRAY;
            Color textColor = editingScoreLimit ? BLACK : WHITE;
            
            DrawRectangleRec(textBox, boxColor);
            DrawRectangleLinesEx(textBox, 2, editingScoreLimit ? BLUE : WHITE);
            
            // Display current score limit or input text
            const char* displayText = editingScoreLimit ? scoreLimitText : TextFormat("%d", scoreLimit);
            int textWidth = MeasureText(displayText, 30);
            DrawText(displayText, textBox.x + textBox.width / 2 - textWidth / 2, textBox.y + 5, 30, textColor);
            
            // Cursor when editing
            if (editingScoreLimit && (GetTime() * 2) - (int)(GetTime() * 2) > 0.5)
            {
                int cursorX = textBox.x + textBox.width / 2 + textWidth / 2 + 2;
                DrawLine(cursorX, textBox.y + 5, cursorX, textBox.y + 35, BLACK);
            }
            
            // Instructions
            if (editingScoreLimit)
            {
                const char* instruction = "Enter score limit (1-99), press ENTER to confirm";
                int instrWidth = MeasureText(instruction, 20);
                DrawText(instruction, SCREEN_WIDTH / 2 - instrWidth / 2, SCREEN_HEIGHT / 2 + 120, 20, WHITE);
            }
            else
            {
                const char* instruction = "Click on the box to change score limit, press S to start";
                int instrWidth = MeasureText(instruction, 20);
                DrawText(instruction, SCREEN_WIDTH / 2 - instrWidth / 2, SCREEN_HEIGHT / 2 + 120, 20, WHITE);
            }
            
            EndDrawing();
            break;
        }
        
        
    }
    
    CloseWindow();
    return 0;
}
