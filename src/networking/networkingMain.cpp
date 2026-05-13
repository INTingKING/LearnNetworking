#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER
#define NOMINMAX

#include <raylib.h>
#include <imgui.h>

#include "networkingMain.h"

#include <vector>
#include <string>
#include <cstring>
#include <cstdio>

#define WIN32_LEAN_AND_MEAN
#include <WinSock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

static SOCKET serverSocket = INVALID_SOCKET;
static bool serverRunning = false;
static int serverPort = 42069;
static sockaddr_in serverAddr{};

static int packetCount = 0;
static std::string lastReceived;
static float flashTimer = 0.0f;

static bool startServer()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        return false;

    serverSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (serverSocket == INVALID_SOCKET)
    {
        WSACleanup();
        return false;
    }

    u_long mode = 1;
    ioctlsocket(serverSocket, FIONBIO, &mode);

    // Nur binden
    sockaddr_in bindAddr{};
    bindAddr.sin_family = AF_INET;
    bindAddr.sin_addr.s_addr = INADDR_ANY;
    bindAddr.sin_port = htons(serverPort);

    if (bind(serverSocket, (struct sockaddr*)&bindAddr, sizeof(bindAddr)) == SOCKET_ERROR)
    {
        closesocket(serverSocket);
        serverSocket = INVALID_SOCKET;
        WSACleanup();
        return false;
    }

    // Zieladresse zum Senden (127.0.0.1)
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serverAddr.sin_port = htons(serverPort);

    serverRunning = true;
    return true;
}

bool initProgram()
{
    startServer();
    return true;
}

bool updateProgram()
{
    float deltaTime = GetFrameTime();
    if (deltaTime > 0.2f) deltaTime = 0.2f;

    // === UDP Empfangen + Echo ===
    if (serverRunning && serverSocket != INVALID_SOCKET)
    {
        char buffer[1024];
        sockaddr_in from{};
        int fromLen = sizeof(from);

        int len = recvfrom(serverSocket, buffer, sizeof(buffer) - 1, 0,
                           (struct sockaddr*)&from, &fromLen);

        if (len > 0)
        {
            buffer[len] = '\0';
            lastReceived = buffer;
            packetCount++;
            flashTimer = 1.0f;

            // Nur echoen, wenn das Paket nicht von uns selbst kommt (vermeidet Loop)
if (from.sin_addr.s_addr != serverAddr.sin_addr.s_addr)
{
    sendto(serverSocket, buffer, len, 0, (struct sockaddr*)&from, fromLen);
}
        }
    }

    if (flashTimer > 0.0f)
        flashTimer -= deltaTime * 3.0f;

    // === RAYLIB VISUALS (nur Flash) ===
    if (flashTimer > 0.1f)
    {
        float r = 55.0f * flashTimer;
        DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2 + 30, r,
                   Color{0, 255, 100, (unsigned char)(flashTimer * 170)});
    }

    // === IMGUI ===
    ImGui::SetNextWindowPos(ImVec2(30, 30), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(380, 160), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("UDP Echo Server"))
    {
        ImGui::Text("Status: %s", serverRunning ? "RUNNING" : "STOPPED");
        ImGui::Text("Port: %d", serverPort);
        ImGui::Text("Packets received: %d", packetCount);

        if (!lastReceived.empty())
            ImGui::Text("Last message: %s", lastReceived.c_str());

        ImGui::Separator();

        if (ImGui::Button("Send 'Hello World'"))
        {
            const char* msg = "Hello World";
            sendto(serverSocket, msg, (int)strlen(msg), 0,
                   (struct sockaddr*)&serverAddr, sizeof(serverAddr));
        }

        ImGui::End();
    }

    return true;
}

void closeProgram()
{
    if (serverSocket != INVALID_SOCKET)
    {
        closesocket(serverSocket);
        serverSocket = INVALID_SOCKET;
    }
    WSACleanup();
    serverRunning = false;
}