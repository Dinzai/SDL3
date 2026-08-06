#include "Entity.h"

struct TheGame
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_Event event;

    Player *player;
    uint8_t isRunning;
    double dt;
} typedef TheGame;



int Init(TheGame* game)
{

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        printf("SDL FAILED");
        return 1;
    }

    game->window = SDL_CreateWindow("FrameBuffer", WIDTH * 2, HEIGHT * 2, 0);
    if (game->window == NULL)
    {
        printf("WINDOW FAILED");
        SDL_Quit();
        return 1;
    }

    game->renderer = SDL_CreateRenderer(game->window, NULL);
    if (game->renderer == NULL)
    {
        printf("RENDERER FAILED");
        SDL_DestroyWindow(game->window);
        SDL_Quit();
        return 1;
    }

    game->texture = SDL_CreateTexture(game->renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
    if (game->texture == NULL)
    {
        printf("RENDERER FAILED");
        SDL_DestroyRenderer(game->renderer);
        SDL_DestroyWindow(game->window);
        SDL_Quit();
        return 1;
    }
    game->player = InitPlayer();
    game->dt = 1.0 / 60;

    SDL_SetTextureScaleMode(game->texture, SDL_SCALEMODE_NEAREST);
    game->isRunning = 1;
}

void FixedUpdate(TheGame* game)
{
    //  poll events
    while (SDL_PollEvent(&game->event))
    {
        if (game->event.type == SDL_EVENT_QUIT)
        {
            game->isRunning = 0;
        }
        if (game->event.type == SDL_EVENT_KEY_DOWN)
        {
            if (game->event.key.key == SDLK_ESCAPE)
            {
                game->isRunning = 0;
            }
            MovePlayer(game->event, game->player);
        }
        if (game->event.type == SDL_EVENT_KEY_UP)
        {
            if (game->event.key.key == SDLK_D)
            {
                game->player->direction.x = 0;
            }
            if (game->event.key.key == SDLK_A)
            {
                game->player->direction.x = 0;
            }
            if (game->event.key.key == SDLK_W)
            {
                game->player->direction.y = 0;
            }
            if (game->event.key.key == SDLK_S)
            {
                game->player->direction.y = 0;
            }
        }
    }
}

void Update(TheGame* game)
{
    SetBounds(game->player);
    UpdatePlayer(game->player, game->dt);
}

void Draw(TheGame* game)
{
    Clear(0xFFFFFF);
    DrawPlayer(game->player);

    SDL_UpdateTexture(game->texture, NULL, framebuffer, WIDTH * sizeof(uint32_t));

    // display
    SDL_RenderClear(game->renderer);
    SDL_RenderTexture(game->renderer, game->texture, NULL, NULL);
    SDL_RenderPresent(game->renderer);
}

void End(TheGame* game)
{
    SDL_DestroyTexture(game->texture);
    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);
    SDL_Quit();
}

void Loop(TheGame* game)
{
    Init(game);
    while (game->isRunning)
    {
        FixedUpdate(game);
        Update(game);
        Draw(game);
    }
    End(game);
}

