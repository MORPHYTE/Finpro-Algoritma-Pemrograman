#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

#include "json.hpp"

#pragma comment(lib, "ws2_32.lib")

using namespace std;
using json = nlohmann::json;

void sendRequest(json request) {

    WSADATA wsaData;

    WSAStartup(MAKEWORD(2,2),
               &wsaData);

    SOCKET sock =
        socket(AF_INET,
               SOCK_STREAM,
               0);

    sockaddr_in serverAddr;

    serverAddr.sin_family =
        AF_INET;

    serverAddr.sin_port =
        htons(8080);

    inet_pton(AF_INET,
              "127.0.0.1",
              &serverAddr.sin_addr);

    connect(sock,
            (sockaddr*)&serverAddr,
            sizeof(serverAddr));

    string data =
        request.dump();

    send(sock,
         data.c_str(),
         data.length(),
         0);

    char buffer[4096];

    int bytesReceived =
        recv(sock,
             buffer,
             sizeof(buffer),
             0);

    string responseText(
        buffer,
        bytesReceived
    );

    json response =
        json::parse(responseText);

    cout << response.dump(4)
         << endl;

    closesocket(sock);

    WSACleanup();
}

int main() {

    int choice;

    do {

        cout << endl;
        cout << "===== HOTEL ====="
             << endl;

        cout << "1. View Rooms"
             << endl;

        cout << "2. Booking"
             << endl;

        cout << "3. Monitoring"
             << endl;

        cout << "4. Exit"
             << endl;

        cout << "Choose: ";

        cin >> choice;

        json request;

        if (choice == 1) {

            request["action"] =
                "view_rooms";

            sendRequest(request);
        }

        else if (choice == 2) {

            string name;
            int roomId;
            int quantity;

            cin.ignore();

            cout << "Nama: ";
            getline(cin, name);

            cout << "Room ID: ";
            cin >> roomId;

            cout << "Quantity: ";
            cin >> quantity;

            request["action"]
                = "book_room";

            request["name"]
                = name;

            request["room_id"]
                = roomId;

            request["quantity"]
                = quantity;

            sendRequest(request);
        }

        else if (choice == 3) {

            request["action"]
                = "monitoring";

            sendRequest(request);
        }

    } while (choice != 4);

    return 0;
}