#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <enet/enet.h>
#include "raylib.h"
#include "constants.h"

#define MAX_PLAYERS 32

typedef struct
{
    float x;
    float y;
} PlayerMovePacket;

typedef struct
{
    int id;
    float x;
    float y;
} PlayerStatePacket;

typedef struct
{
    int r, g, b;
} PlayerColor;

typedef struct
{
    int id;
    float x;
    float y;
    int active;
} Player;

int main(void)
{
    if (enet_initialize() != 0)
    {
        printf("ENet init failed\n");
        return 1;
    }

    ENetHost *client = enet_host_create(NULL, 1, 2, 0, 0);
    if (!client)
    {
        printf("Cannot create client\n");
        return 1;
    }

    ENetAddress address;
    ENetPeer *peer;
    ENetEvent event;

    enet_address_set_host(&address, "127.0.0.1");
    address.port = 7777;

    peer = enet_host_connect(client, &address, 2, 0);

    if (!peer)
    {
        printf("No peer available\n");
        return 1;
    }

    if (!(enet_host_service(client, &event, 5000) > 0 &&
          event.type == ENET_EVENT_TYPE_CONNECT))
    {
        printf("Connection failed\n");
        return 1;
    }

    printf("Connected!\n");

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "ENet Client");
    SetTargetFPS(60);

    srand((unsigned int)time(NULL));

    Player players[MAX_PLAYERS] = {0};
    PlayerColor colors[MAX_PLAYERS] = {0};

    PlayerMovePacket lastPacket = {0};

    while (!WindowShouldClose())
    {
        // =========================
        // RECEIVE SERVER DATA
        // =========================
        while (enet_host_service(client, &event, 0) > 0)
        {
            switch (event.type)
            {
            case ENET_EVENT_TYPE_RECEIVE:
            {
                PlayerStatePacket *p =
                    (PlayerStatePacket *)event.packet->data;

                int id = p->id;

                if (id >= 0 && id < MAX_PLAYERS)
                {
                    // assign random color once
                    if (!players[id].active)
                    {
                        colors[id].r = rand() % 256;
                        colors[id].g = rand() % 256;
                        colors[id].b = rand() % 256;
                    }

                    players[id].id = id;
                    players[id].x = p->x;
                    players[id].y = p->y;
                    players[id].active = 1;
                }

                enet_packet_destroy(event.packet);
                break;
            }

            case ENET_EVENT_TYPE_DISCONNECT:
                printf("Disconnected\n");
                break;

            default:
                break;
            }
        }

        // =========================
        // INPUT (WASD)
        // =========================
        PlayerMovePacket packet = {0};

        if (IsKeyDown(KEY_W)) packet.y -= 1;
        if (IsKeyDown(KEY_S)) packet.y += 1;
        if (IsKeyDown(KEY_A)) packet.x -= 1;
        if (IsKeyDown(KEY_D)) packet.x += 1;

        if (packet.x != lastPacket.x || packet.y != lastPacket.y)
        {
            if (peer && peer->state == ENET_PEER_STATE_CONNECTED)
            {
                ENetPacket *enetPacket =
                    enet_packet_create(
                        &packet,
                        sizeof(packet),
                        ENET_PACKET_FLAG_UNSEQUENCED);

                enet_peer_send(peer, 0, enetPacket);

                lastPacket = packet;
            }
        }

        enet_host_flush(client);

        // =========================
        // RENDER
        // =========================
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (int i = 0; i < MAX_PLAYERS; i++)
        {
            if (!players[i].active) continue;

            Color col = {
                colors[i].r,
                colors[i].g,
                colors[i].b,
                255
            };

            DrawRectangle(
                (int)players[i].x - 20,
                (int)players[i].y - 20,
                40,
                40,
                col
            );

            DrawText(
                TextFormat("P%d", players[i].id),
                (int)players[i].x - 20,
                (int)players[i].y - 40,
                20,
                col
            );
        }

        DrawText("CLIENT RUNNING", 20, 20, 20, BLACK);

        EndDrawing();
    }

    enet_peer_disconnect(peer, 0);

    while (enet_host_service(client, &event, 3000) > 0)
    {
        if (event.type == ENET_EVENT_TYPE_DISCONNECT)
            break;
    }

    enet_host_destroy(client);
    enet_deinitialize();
    CloseWindow();

    return 0;
}