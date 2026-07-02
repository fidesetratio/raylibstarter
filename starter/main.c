
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER


#include <stdio.h>
#include <string.h>
#include <enet/enet.h>
#include "raylib.h"


int main(void)
{
    if (enet_initialize() != 0)
    {
        printf("ENet init failed\n");
        return 1;
    }

    ENetHost *client;
    ENetPeer *peer;

    client = enet_host_create(NULL, 1, 2, 0, 0);

    ENetAddress address;
    enet_address_set_host(&address, "127.0.0.1");
    address.port = 7777;

    peer = enet_host_connect(client, &address, 2, 0);

    if (!peer)
    {
        printf("Connect failed\n");
        return 1;
    }

    printf("Connecting...\n");

    ENetEvent event;

    // tunggu connect
    while (enet_host_service(client, &event, 5000) > 0)
    {
        if (event.type == ENET_EVENT_TYPE_CONNECT)
        {
            printf("Connected!\n");

            enet_peer_send(
                peer,
                0,
                enet_packet_create("HELLO FROM CLIENT", 18, ENET_PACKET_FLAG_RELIABLE)
            );
        }

        if (event.type == ENET_EVENT_TYPE_RECEIVE)
        {
            printf("Server says: %s\n", (char*)event.packet->data);
            enet_packet_destroy(event.packet);
        }
    }

    enet_host_destroy(client);
    enet_deinitialize();
}