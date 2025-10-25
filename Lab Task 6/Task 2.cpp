#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node* next;
};

class EmployeeList {
private:
    Node* head;

public:
    EmployeeList() { head = 0; }

    void addEmployee(string name) {
        Node* newNode = new Node();
        newNode->name = name;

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
        cout << "Employee " << name << " added successfully.\n";
    }

    void deleteEmployee(string name) {
        if (head == 0) {
            cout << "List is empty!\n";
            return;
        }

        Node *current = head, *prev = 0;
        while (current->name != name) {
            if (current->next == head) {
                cout << "Employee not found!\n";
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
        cout << "Employee deleted successfully.\n";
    }

    void searchEmployee(string name) {
        if (head == 0) {
            cout << "List is empty!\n";
            return;
        }

        Node* temp = head;
        do {
            if (temp->name == name) {
                cout << "Employee " << name << " found successfully.\n";
                return;
            }
            temp = temp->next;
        } while (temp != head);

        cout << "Employee not found.\n";
    }

    void updateEmployee(string oldName, string newName) {
        if (head == 0) {
            cout << "List is empty!\n";
            return;
        }

        Node* temp = head;
        do {
            if (temp->name == oldName) {
                temp->name = newName;
                cout << "Employee updated successfully.\n";
                return;
            }
            temp = temp->next;
        } while (temp != head);

        cout << "Employee not found.\n";
    }

    void display() {
        if (head == 0) {
            cout << "No employees to display.\n";
            return;
        }

        Node* temp = head;
        cout << "Employee List: ";
        do {
            cout << temp->name << " ";
            temp = temp->next;
        } while (temp != head);
        cout << endl;
    }
};

int main() {
    EmployeeList list;
    list.addEmployee("Ali");
    list.addEmployee("Sara");
    list.addEmployee("Hamza");

    list.display();
    list.searchEmployee("Sara");
    list.updateEmployee("Hamza", "Ahsan");
    list.display();
    list.deleteEmployee("Ali");
    list.display();

    return 0;
}

