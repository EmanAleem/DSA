#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class CircularLinkedList {
private:
    Node* head;
public:
    CircularLinkedList() {
        head = 0;
    }

    void insertBefore(int value) {  
        Node* newNode = new Node();
        newNode->data = value;

        if (head == 0) {
            head = newNode;
            newNode->next = head;
        } else {
            Node* temp = head;
            while (temp->next != head)
                temp = temp->next;

            newNode->next = head;
            temp->next = newNode;
            head = newNode;
        }
        cout << "Node inserted at beginning: " << value << endl;
    }

    void insertAfter(int value) {  
        Node* newNode = new Node();
        newNode->data = value;

        if (head == 0) {
            head = newNode;
            newNode->next = head;
        } else {
            Node* temp = head;
            while (temp->next != head)
                temp = temp->next;

            temp->next = newNode;
            newNode->next = head;
        }
        cout << "Node inserted at end: " << value << endl;
    }

    void deleteNode(int value) {
        if (head == 0) {
            cout << "List is empty!\n";
            return;
        }

        Node *current = head, *prev = 0;
        while (current->data != value) {
            if (current->next == head) {
                cout << "Node not found!\n";
                return;
            }
            prev = current;
            current = current->next;
        }

        if (current == head && current->next == head) {
            head = 0; 
        } else if (current == head) {
            Node* temp = head;
            while (temp->next != head)
                temp = temp->next;
            temp->next = head->next;
            head = head->next;
        } else {
            prev->next = current->next;
        }
        delete current;
        cout << "Node deleted successfully.\n";
    }

    void display() {
        if (head == 0) {
            cout << "List is empty!\n";
            return;
        }
        Node* temp = head;
        cout << "Circular Linked List: ";
        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);
        cout << endl;
    }
};

int main() {
    CircularLinkedList list;
    list.insertBefore(10);
    list.insertAfter(20);
    list.insertAfter(30);
    list.insertBefore(5);
    list.display();

    list.deleteNode(10);
    list.display();
    return 0;
}

