#include <cstdio>
#include <arpa/inet.h>
#include <netinet/in.h> //structure for storing address information
#include <stdlib.h>
#include <sys/socket.h> //for socket APIs
#include <sys/types.h>
#include <unistd.h>
#include "tictactoe.hpp"
#include <thread>
#include <chrono>
#include <mutex>
#include <string.h>

bool running(true);
std::mutex updatemtx;
int numserved(0);
float totalDuration(0);

std::string reply =     "HTTP/1.1 200 OK\r\n"
                        "Content-Type: text/html\r\n"
                        "Content-Length: " + std::to_string(website.length()) + "\r\n"
                        "\r\n" +
                        website;

int init_simple_tcp( uint16_t port );
void handleUser(int clientfd);
void updateStats(float duration);

int main( int argc, char** argv )
{
    int sock = init_simple_tcp(9000);


    while(running)
    {
        int clientfd = accept(sock, nullptr, nullptr);
        std::thread t(handleUser, clientfd);
        t.detach();
    }
    close(sock);

}

int init_simple_tcp( uint16_t port )
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    
    if( sock < 0 )
    {
        perror("Error making socket");
        return(-1);
    }
    
    int opt{1};
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int)) < 0)
        perror("setsockopt(SO_REUSEADDR) failed");
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(int)) < 0)
        perror("setsockopt(SO_REUSEADDR) failed");
    struct sockaddr_in servAddr;

    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(port);
    servAddr.sin_addr.s_addr = INADDR_ANY;

    if( bind(sock, (struct sockaddr*)&servAddr, sizeof(servAddr)) < 0 )
    {
        perror("bind failed");
        return(-1);
    }


    if( listen(sock,10000) < 0 )
    {
        perror("Error listening.");
        return(-1);
    }

    return(sock);
}

void handleUser(int clientfd )
{
    char buff[2056] = {'\0'};
    int numRecv = recv(clientfd, buff, sizeof(buff)-1, 0);
    buff[numRecv] = '\0';

    if( strstr(buff, "STATS")  )
    {
        updatemtx.lock();
        float averageDuration =totalDuration/static_cast<double>(numserved);
        char stats[256] = {'\0'};
        snprintf(stats,  sizeof(stats)-1, "Num Served:        %d\nAverage Duration: %fus\nTotal Duration:    %fs\n", numserved, averageDuration,totalDuration/1000000.0);
        updatemtx.unlock();

        send(clientfd, stats, sizeof(stats), 0);
    }
    else if( strstr(buff, "shutdown"))
    {
        updatemtx.lock();
        running = false;
        updatemtx.unlock();
    }
    else
    {
        std::chrono::time_point start = std::chrono::steady_clock::now();
        size_t numsent = send(clientfd, reply.c_str(), reply.size(), 0);

        if( numsent == reply.size())
        {
            size_t duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - start).count();
            std::thread t(updateStats, duration);
            t.detach();
        }
    }

    close(clientfd);
}

void updateStats(float duration)
{
            updatemtx.lock();
            numserved++;
            totalDuration  += duration;
            updatemtx.unlock();
}
