#include <raylib.h>

int screenHeight = 800;
int screenWidth = 1280;

class Ball
{
public:
    float x, y;
    int radius;
    float speedX = 0;
    float speedY = 0;

    void Draw()
    {
        DrawCircle(x, y, radius, YELLOW);
    }

    void Update(float dt, Sound bounceSound)
    {   
        x += speedX * dt;
        y += speedY * dt;

        if (x + radius >= screenWidth && speedX > 0)
        {
            x = screenWidth - radius;
            speedX *= -1;
            PlaySound(bounceSound);
        }
        if (x - radius <= 0 && speedX < 0)
        {
            x = radius;
            speedX *= -1;
            PlaySound(bounceSound);
        }
        if (y + radius >= screenHeight && speedY > 0)
        {
            y = screenHeight - radius;
            speedY *= -1;
            PlaySound(bounceSound);
        }
        if (y - radius <= 0 && speedY < 0)
        {
            y = radius;
            speedY *= -1;
            PlaySound(bounceSound);
        }
        
    }

    void Reset(){
        if(IsKeyPressed(KEY_R)){
            x = screenWidth / 5;
            y = 3 * screenHeight / 4;
            speedX = 0;
            speedY = 0;
        }
    }

    void Start(){
        if(IsKeyPressed(KEY_SPACE)){
            speedX = 420;
            speedY = 420;
        }
    }
};

Ball ball;

int main()
{
    InitWindow(screenWidth, screenHeight, "Ball Movement");
    SetTargetFPS(60);

    InitAudioDevice();
    Sound bounceSound = LoadSound("assets/ElevenLabs_Rubber_ball_hitting_the_ground,_lively_pop_bounce.mp3");
    SetSoundVolume(bounceSound, 0.5f);

    ball.x = screenWidth / 5;
    ball.y = 3 * screenHeight / 4;
    ball.radius = 20;

    while (!WindowShouldClose())
    {

        // Updating logic
        ball.Start();
        float dt = GetFrameTime();
        ball.Update(dt, bounceSound);
        ball.Reset();


        // Drawing Logic
        BeginDrawing();
        ClearBackground(BLACK);
        ball.Draw();
        EndDrawing();
    }
    UnloadSound(bounceSound);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}