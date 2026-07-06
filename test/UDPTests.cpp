#include "gtest/gtest.h"
#include "EthernetInterface.hpp"

TEST(TestSuiteName, TestName) {
    UDPClient client;
    client.SetupClient(2000, "127.0.0.1");

    UDPServer server;
    server.SetupServer(2000);

    char buffer[1024];
    int rec = 0;

    std::thread thread([&](){
        char buffer[1024];
        printf("[Client] Thread Started\n");
        std::this_thread::sleep_for(std::chrono::seconds(2));
        printf("[Client] Sending message\n");
        client.Send("Message", 8);
        while(!rec) {}
        rec = 0;
        while(!rec) {
            rec = client.Receive(buffer, sizeof(buffer));
            if (rec > 0) {
                printf("[Client] Received message: \"%s\"\n", buffer);
            }
        }
        printf("[Client] Thread Ended\n");
    });

    printf("[Server] Waiting for message\n");
    while (!rec) {
        rec = server.Receive(buffer, sizeof(buffer));
        if (rec > 0) {
            printf("[Server] Received message: \"%s\"\n", buffer);
            break;
        }
    }
    printf("[Server] Sending reply\n");
    server.Send("Reply", 6);

    thread.join();
    printf("[Server] Thread Ended\n");
    return 0;
}