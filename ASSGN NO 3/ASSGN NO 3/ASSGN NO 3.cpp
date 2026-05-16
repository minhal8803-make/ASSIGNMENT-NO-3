#include <iostream>
#include <string>
using namespace std;

struct Node {
    int rollNo;
    string name;
    Node* next;

    Node(int r, string n) : rollNo(r), name(n), next(nullptr) {}
};

class WaitingList {
private:
    Node* head;

public:
    WaitingList() : head(nullptr) {}

    void insertAtEnd(int rollNo, string name) {
        Node* newNode = new Node(rollNo, name);

        if (head == nullptr) {
            head = newNode;
        }
        else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }

        cout << "  [+] Student added: " << name << " (Roll# " << rollNo << ")\n";
    }

    void deleteByRollNo(int rollNo) {
        if (head == nullptr) {
            cout << "  [!] List is empty. Nothing to delete.\n";
            return;
        }

        if (head->rollNo == rollNo) {
            Node* temp = head;
            head = head->next;
            cout << "  [-] Deleted student: " << temp->name << " (Roll# " << temp->rollNo << ")\n";
            delete temp;
            return;
        }

        Node* prev = head;
        Node* curr = head->next;

        while (curr != nullptr) {
            if (curr->rollNo == rollNo) {
                prev->next = curr->next;
                cout << "  [-] Deleted student: " << curr->name << " (Roll# " << curr->rollNo << ")\n";
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }

        cout << "  [!] Student with Roll# " << rollNo << " not found.\n";
    }

    void searchStudent(int rollNo) {
        Node* temp = head;

        while (temp != nullptr) {
            if (temp->rollNo == rollNo) {
                cout << "  [+] Student Found!\n";
                cout << "      Roll No : " << temp->rollNo << "\n";
                cout << "      Name    : " << temp->name << "\n";
                return;
            }
            temp = temp->next;
        }

        cout << "  [!] Student with Roll# " << rollNo << " not found.\n";
    }
