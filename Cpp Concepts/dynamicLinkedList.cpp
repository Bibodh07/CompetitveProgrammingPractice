#include <iostream>

class Node{

    public:

        int data;
        Node *next = NULL;

};

class LinkedList {
private:
    Node* head_ptr;

public:
    LinkedList() : head_ptr(nullptr) {}

    void add(int data) {

        Node* curr = new Node;
        curr->data = data;
        curr->next = nullptr;

        if (head_ptr == nullptr) {
            head_ptr = curr;
            return;
        }

        Node* traverse = head_ptr;

        while (traverse->next != nullptr) {
            traverse = traverse->next;
        }

        traverse->next = curr;
    }

    ~LinkedList() {
    Node* curr = head_ptr;

    while (curr != nullptr) {
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
}
};