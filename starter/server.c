#include <stdio.h>
#include <string.h>
#include <enet/enet.h>

int main(void)
{
    if (enet_initialize() != 0)
    {
        printf("ENet init failed\n");
        return 1;
    }

    ENetAddress address;
    ENetHost *server;

    address.host = ENET_HOST_ANY;
    address.port = 7777;

    server = enet_host_create(&address, 32, 2, 0, 0);

    if (!server)
    {
        printf("Server create failed\n");
        return 1;
    }

    printf("Server started on port 7777\n");

    ENetEvent event;

    while (1)
    {
        while (enet_host_service(server, &event, 1000) > 0)
        {
            switch (event.type)
            {
                case ENET_EVENT_TYPE_CONNECT:
                    printf("Client connected\n");
                    break;

                case ENET_EVENT_TYPE_RECEIVE:
                    printf("Received: %s\n", (char*)event.packet->data);

                    // balas ke client
                    enet_peer_send(
                        event.peer,
                        0,
                        enet_packet_create("HELLO FROM SERVER", 18, ENET_PACKET_FLAG_RELIABLE)
                    );

                    enet_packet_destroy(event.packet);
                    break;

                case ENET_EVENT_TYPE_DISCONNECT:
                    printf("Client disconnected\n");
                    break;

                default:
                    break;
            }
        }
    }

    enet_host_destroy(server);
    enet_deinitialize();
}