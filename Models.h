#pragma once

#include <iostream>
#include <string>

using namespace std;


//
// ABSTRACT CLASS
//
class User {
public:
    virtual void showMenu() = 0;
};


//
// CUSTOMER CLASS
//
class Customer : public User {
public:
    void showMenu() override {
        cout << "=== CUSTOMER MENU ==="
             << endl;
    }
};


//
// ADMIN CLASS
//
class Admin : public User {
public:
    void showMenu() override {
        cout << "=== ADMIN MENU ==="
             << endl;
    }
};


//
// ROOM CLASS
//
class Room {

private:
    int id;
    string type;
    int price;
    int available;

public:

    Room() {}

    Room(int id,
         string type,
         int price,
         int available) {

        this->id = id;
        this->type = type;
        this->price = price;
        this->available = available;
    }

    int getId() {
        return id;
    }

    string getType() {
        return type;
    }

    int getPrice() {
        return price;
    }

    int getAvailable() {
        return available;
    }

    void reduceRoom(int quantity) {
        available -= quantity;
    }

    void display() {

        cout << id
             << ". "
             << type
             << " | Rp"
             << price
             << " | Available: "
             << available
             << endl;
    }
};


//
// BOOKING CLASS
//
class Booking {

private:
    string customerName;
    string roomType;
    int quantity;
    int totalPrice;

public:

    Booking() {}

    Booking(string customerName,
            string roomType,
            int quantity,
            int totalPrice) {

        this->customerName = customerName;
        this->roomType = roomType;
        this->quantity = quantity;
        this->totalPrice = totalPrice;
    }

    string getCustomerName() {
        return customerName;
    }

    string getRoomType() {
        return roomType;
    }

    int getQuantity() {
        return quantity;
    }

    int getTotalPrice() {
        return totalPrice;
    }

    void display() {

        cout << "Nama        : "
             << customerName << endl;

        cout << "Tipe Kamar  : "
             << roomType << endl;

        cout << "Jumlah      : "
             << quantity << endl;

        cout << "Total Harga : Rp"
             << totalPrice << endl;

        cout << "========================"
             << endl;
    }
};


//
// LINKED LIST (BONUS)
//
template <typename T>
class Node {

public:
    T data;
    Node* next;

    Node(T data) {

        this->data = data;
        next = NULL;
    }
};

template <typename T>
class LinkedList {

private:
    Node<T>* head;

public:

    LinkedList() {
        head = NULL;
    }

    void insert(T data) {

        Node<T>* newNode =
            new Node<T>(data);

        if (head == NULL) {
            head = newNode;
            return;
        }

        Node<T>* temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    Node<T>* getHead() {
        return head;
    }
};