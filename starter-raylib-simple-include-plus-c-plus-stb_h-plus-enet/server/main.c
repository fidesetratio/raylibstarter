#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER

#include <stdio.h>
#include <stdint.h>
#include <enet/enet.h>

#define MAX_PLAYERS 32
#define SPEED 3.0f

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
    float x;
    float y;
} Player;

static Player players[MAX_PLAYERS];
static int nextPlayerId = 0;

int main(void)
{
    if (enet_initialize() != 0)
    {
        printf("ENet init failed\n");
        return 1;
    }

    ENetAddress address;
    address.host = ENET_HOST_ANY;
    address.port = 7777;

    ENetHost *server = enet_host_create(
        &address,
        32,
        2,
        0,
        0
    );

    if (!server)
    {
        printf("Cannot create server\n");
        enet_deinitialize();
        return 1;
    }

    printf("Server started on port %d\n", address.port);

    ENetEvent event;

    while (1)
    {
        while (enet_host_service(server, &event, 16) > 0)
        {
            switch (event.type)
            {
                case ENET_EVENT_TYPE_CONNECT:
                {
                    int id = nextPlayerId++;

                    event.peer->data = (void *)(intptr_t)id;

                    players[id].x = 400;
                    players[id].y = 225;

                    printf("Player %d connected\n", id);
                    break;
                }

                case ENET_EVENT_TYPE_RECEIVE:
                {
                    PlayerMovePacket *move =
                        (PlayerMovePacket *)event.packet->data;

                    int id = (int)(intptr_t)event.peer->data;

                    if (id >= 0 && id < MAX_PLAYERS)
                    {
                        players[id].x += move->x * SPEED;
                        players[id].y += move->y * SPEED;

                        PlayerStatePacket state;
                        state.id = id;
                        state.x = players[id].x;
                        state.y = players[id].y;

                        ENetPacket *packet =
                            enet_packet_create(
                                &state,
                                sizeof(state),
                                ENET_PACKET_FLAG_UNSEQUENCED
                            );

                        enet_host_broadcast(server, 0, packet);
                    }

                    enet_packet_destroy(event.packet);
                    break;
                }

                case ENET_EVENT_TYPE_DISCONNECT:
                {
                    int id = (int)(intptr_t)event.peer->data;
                    printf("Player %d disconnected\n", id);
                    break;
                }

                default:
                    break;
            }
        }
    }

    enet_host_destroy(server);
    enet_deinitialize();
    return 0;
}