#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL3/SDL.h>

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;

SDL_FRect ball;
SDL_FRect dustbin;

int score = 0;
int gameOver = 0;
float fallingSpeed = 3.0f;

void init()
{
    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow(
        "Collect Balls",
        800,
        600,
        0
    );

    renderer = SDL_CreateRenderer(window, NULL);

    ball.x = 400;
    ball.y = 50;
    ball.w = 20;
    ball.h = 20;

    dustbin.x = 350;
    dustbin.y = 520;
    dustbin.w = 100;
    dustbin.h = 40;

    srand(time(NULL));
}

void input()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            gameOver = 1;
        }

        if (event.type == SDL_EVENT_MOUSE_MOTION)
        {
            dustbin.x = event.motion.x - dustbin.w / 2;
        }
    }
}

void update()
{
    if (gameOver)
        return;

    ball.y += fallingSpeed;

    // collision
    if (
        ball.y + ball.h >= dustbin.y &&
        ball.x + ball.w >= dustbin.x &&
        ball.x <= dustbin.x + dustbin.w
    )
    {
        score++;

        printf("Score: %d\n", score);

        ball.y = 0;
        ball.x = rand() % 760;

        fallingSpeed += 0.5f;
    }

    // missed
    if (ball.y > 600)
    {
        gameOver = 1;
    }
}

void render()
{
    // background
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_RenderClear(renderer);

    // ball
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &ball);

    // dustbin
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderFillRect(renderer, &dustbin);

    SDL_RenderPresent(renderer);
}

void cleanup()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main()
{
    init();

    while (!gameOver)
    {
        input();
        update();
        render();

        SDL_Delay(16);
    }

    printf("\nGame Over!\n");
    printf("Final Score: %d\n", score);

    cleanup();

    return 0;
}