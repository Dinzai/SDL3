#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define WIDTH 320
#define HEIGHT 200

uint32_t framebuffer[WIDTH * HEIGHT];

void Clear(uint32_t colour)
{
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        framebuffer[i] = colour;
    }
}

void PutPixel(int x, int y, uint32_t colour)
{
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    {
        return;
    }
    framebuffer[y * WIDTH + x] = colour;
}

struct Vec2
{
    double x;
    double y;
} typedef Vec2;

struct Player
{
    Vec2 direction;
    Vec2 pos;
    Vec2 lastPos;
    Vec2 size;
    uint8_t isCollision;
    uint32_t colour;
    double speed;
} typedef Player;

Player *InitPlayer()
{
    Player *player = (Player*)malloc(sizeof(Player));
    player->direction.x = 0;
    player->direction.y = 0;
    player->pos.x = 200;
    player->pos.y = 20;
    player->size.x = 10;
    player->size.y = 10;
    player->isCollision = 0;
    player->colour = 0x00FFAA;
    player->speed = 5;
    return player;
}

void MovePlayer(SDL_Event event, Player *player)
{
    if (event.key.key == SDLK_D)
    {
        player->direction.x = 1;
    }
    if (event.key.key == SDLK_A)
    {
        player->direction.x = -1;
    }
    if (event.key.key == SDLK_W)
    {
        player->direction.y = -1;
    }
    if (event.key.key == SDLK_S)
    {
        player->direction.y = 1;
    }
}

void SetBounds(Player *player)
{
    if (player->pos.x + player->size.x >= WIDTH || player->pos.x <= 0 || player->pos.y + player->size.y >= HEIGHT || player->pos.y <= 0)
    {
        player->isCollision = 1;
    }
    else
    {
        player->isCollision = 0;
    }

    if (player->isCollision == 1)
    {
        player->pos.x = player->lastPos.x;
        player->pos.y = player->lastPos.y;
    }
    else
    {
        player->lastPos.x = player->pos.x;
        player->lastPos.y = player->pos.y;
    }
}

void UpdatePlayer(Player *player, double dt)
{
    player->pos.x += player->direction.x * player->speed * dt;
    player->pos.y += player->direction.y * player->speed * dt;
}

void DrawPlayer(Player *player)
{
    for (int i = 0; i < player->size.y; i++)
    {
        for (int j = 0; j < player->size.x; j++)
        {
            PutPixel((int)player->pos.x + j, (int)player->pos.y + i, 0x00FF00);
        }
    }
}
