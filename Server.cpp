#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <vector>

#include "json.hpp"
#include "Models.h"

#pragma comment(lib, "ws2_32.lib")

using namespace std;
using json = nlohmann::json;

vector<Room> rooms = {
    Room(1, "Deluxe", 2000000, 100),
    Room(2, "Premium", 1500000, 100),
    Room(3, "Standar", 800000, 100)
};

vector<Booking> bookings;


// MERGE SORT
void merge(vector<Booking>& arr,
           int left,
           int mid,
           int right) {

    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Booking> L, R;

    for (int i = 0; i < n1; i++)
        L.push_back(arr[left + i]);

    for (int j = 0; j < n2; j++)
        R.push_back(arr[mid + 1 + j]);

    int i = 0;
    int j = 0;
    int k = left;

    while (i < n1 && j < n2) {

        if (L[i].getCustomerName()
            <= R[j].getCustomerName()) {

            arr[k] = L[i];
            i++;
        }

        else {
            arr[k] = R[j];
            j++;
        }

        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(vector<Booking>& arr,
               int left,
               int right) {

    if (left < right) {

        int mid =
            left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}


// BINARY SEARCH
int binarySearch(vector<Booking>& arr,
                 string target) {

    int left = 0;
    int right = arr.size() - 1;

    while (left <= right) {

        int mid =
            left + (right - left) / 2;

        if (arr[mid].getCustomerName()
            == target) {

            return mid;
        }

        if (arr[mid].getCustomerName()
            < target) {

            left = mid + 1;
        }

        else {
            right = mid - 1;
        }
    }

    return -1;
}


void handleClient(SOCKET clientSocket) {

    char buffer[4096];

    int bytesReceived =
        recv(clientSocket,
             buffer,
             sizeof(buffer),
             0);

    if (bytesReceived > 0) {

        string received(buffer,
                        bytesReceived);

        json request =
            json::parse(received);

        string action =
            request["action"];

        json response;

        // VIEW ROOM
        if (action == "view_rooms") {

            response["status"] =
                "success";

            for (auto& room : rooms) {

                response["rooms"]
                    .push_back({

                    {"id", room.getId()},
                    {"type", room.getType()},
                    {"price", room.getPrice()},
                    {"available",
                     room.getAvailable()}
                });
            }
        }

        // BOOK ROOM
        else if (action == "book_room") {

            string name =
                request["name"];

            int roomId =
                request["room_id"];

            int quantity =
                request["quantity"];

            if (quantity
                <= rooms[roomId - 1]
                   .getAvailable()) {

                rooms[roomId - 1]
                    .reduceRoom(quantity);

                int total =
                    rooms[roomId - 1]
                    .getPrice()
                    * quantity;

                bookings.push_back(
                    Booking(
                        name,
                        rooms[roomId - 1]
                            .getType(),
                        quantity,
                        total
                    )
                );

                response["status"]
                    = "success";

                response["message"]
                    = "Booking success";
            }

            else {

                response["status"]
                    = "failed";

                response["message"]
                    = "Room unavailable";
            }
        }

        // MONITORING
        else if (action == "monitoring") {

            response["status"] =
                "success";

            int totalIncome = 0;

            for (auto& booking
                 : bookings) {

                response["bookings"]
                    .push_back({

                    {"name",
                     booking
                     .getCustomerName()},

                    {"room",
                     booking
                     .getRoomType()},

                    {"quantity",
                     booking
                     .getQuantity()},

                    {"total",
                     booking
                     .getTotalPrice()}
                });

                totalIncome +=
                    booking.getTotalPrice();
            }

            response["income"] =
                totalIncome;
        }

        string responseText =
            response.dump();

        send(clientSocket,
             responseText.c_str(),
             responseText.length(),
             0);
    }

    closesocket(clientSocket);
}

int main() {

    WSADATA wsaData;

    WSAStartup(MAKEWORD(2,2),
               &wsaData);

    SOCKET serverSocket =
        socket(AF_INET,
               SOCK_STREAM,
               0);

    sockaddr_in serverAddr;

    serverAddr.sin_family =
        AF_INET;

    serverAddr.sin_port =
        htons(8080);

    serverAddr.sin_addr.s_addr =
        INADDR_ANY;

    bind(serverSocket,
         (sockaddr*)&serverAddr,
         sizeof(serverAddr));

    listen(serverSocket,
           SOMAXCONN);

    cout << "SERVER RUNNING..."
         << endl;

    while (true) {

        SOCKET clientSocket =
            accept(serverSocket,
                   NULL,
                   NULL);

        thread clientThread(
            handleClient,
            clientSocket
        );

        clientThread.detach();
    }

    closesocket(serverSocket);

    WSACleanup();

    return 0;
}