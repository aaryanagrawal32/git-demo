#include<iostream>
using namespace std;
class Node {
public:
    int data;
    Node* next;

    // Constructor to initialize a node
    Node(int val){
        data = val;
        next = nullptr;
    }
};
class LinkedList {
public:
    Node* head;
    Node* tail;
    int size;

    // Constructor to initialize an empty linked list
    LinkedList() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    // Function to insert a new node at the end of the list
    void insertAtTail(int val) {
        Node* newNode = new Node(val);
        if(size == 0) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

    // Function to insert a new node at the beginning of the list
    void insertAtHead(int val) {
        Node* newNode = new Node(val);
        if(size == 0) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head = newNode;
        }
        size++;
    }

    // Function to insert a new node at a specific index
    void insertAtIdx(int idx, int val) { //indexing starts from 0
        if(idx < 0 || idx > size) {
            cout << "Index out of bounds" << endl;
            return;
        }
        if(idx == 0) {
            insertAtHead(val);
            return;
        }
        if(idx == size) {
            insertAtTail(val);
            return;
        }
        Node* newNode = new Node(val);
        Node* temp = head;
        for(int i = 0; i < idx - 1; i++) {
            temp = temp->next;
        }
        newNode->next = temp->next;
        temp->next = newNode;
        size++;
    }

    // Function to get the value at a specific index
    int getatIdx(int idx) { //indexing starts from 0
        if(idx < 0 || idx >= size) {
            cout << "Index out of bounds" << endl;
            return -1;
        }
        if(size == 0) {
            cout << "List is empty" << endl;
            return -1;
        }
        if(idx == 0) {
            return head->data;
        }
        if(idx == size - 1) {
            return tail->data;
        }
        Node* temp = head;
        for(int i = 0; i < idx; i++) {
            temp = temp->next;
        }
        return temp->data;
    }

    // Function to delete a node at the head
    void deleteAtHead() {
        if(size == 0) {
            cout << "List is empty" << endl;
            return;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        size--;
        if(size == 0) {
            tail = nullptr;
        }
    }

    // Function to delete a node at the tail
    void deleteAtTail() {
        if(size == 0) {
            cout << "List is empty" << endl;
            return;
        }
        if(size == 1) {
            delete head;
            head = tail = nullptr;
            size = 0;
            return;
        }
        Node* temp = head;
        while(temp->next != tail) {
            temp = temp->next;
        }
        delete tail;
        tail = temp;
        tail->next = nullptr;
        size--;
    }

    // Function to delete a node at a specific index
    void deleteAtIdx(int idx) { //indexing starts from 0
        if(idx < 0 || idx >= size) {
            cout << "Index out of bounds" << endl;
            return;
        }
        if(idx == 0) {
            Node* temp = head;
            head = head->next;
            delete temp;
            size--;
            if(size == 0) {
                tail = nullptr;
            }
            return;
        }
        Node* temp = head;
        for(int i = 0; i < idx - 1; i++) {
            temp = temp->next;
        }
        Node* nodeToDelete = temp->next;
        temp->next = temp->next->next;
        if(nodeToDelete == tail) {
            tail = temp;
        }
        delete nodeToDelete;
        size--;
    }

    // Function to clear the entire linked list
    void clear() {
        while(size > 0) {
            deleteAtHead();
        }
    }

    // Function to display the linked list
    void display() {
        Node* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "nullptr" << endl;
    }
};
int main() {
    LinkedList list;
    list.insertAtTail(10);
    list.insertAtTail(20);
    list.insertAtTail(30);
    list.insertAtTail(40);

    list.display(); // Output: 10 -> 20 -> 30 -> 40 -> nullptr

    return 0;
}