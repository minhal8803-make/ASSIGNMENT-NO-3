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
    void displayList() {
        if (head == nullptr) {
            cout << "  [!] Waiting list is empty.\n";
            return;
        }

        cout << "  +--------+----------------------+\n";
        cout << "  | Roll # |  Name                |\n";
        cout << "  +--------+----------------------+\n";

        Node* temp = head;
        while (temp != nullptr) {
            cout << "  | " << temp->rollNo;
            cout << string(7 - to_string(temp->rollNo).length(), ' ');
            cout << "| " << temp->name;
            cout << string(21 - temp->name.length(), ' ') << "|\n";
            temp = temp->next;
        }

        cout << "  +--------+----------------------+\n";
    }

    void countStudents() {
        int count = 0;
        Node* temp = head;
        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }
        cout << "  [#] Total students in waiting list: " << count << "\n";
    }

    ~WaitingList() {
        Node* temp = head;
        while (temp != nullptr) {
            Node* next = temp->next;
            delete temp;
            temp = next;
        }
    }
};

void section(const string& title) {
    cout << "\n======================================\n";
    cout << "  " << title << "\n";
    cout << "======================================\n";
}

int main() {
    WaitingList wl;

    section("STEP 1: Inserting Students");
    wl.insertAtEnd(101, "Ali Hassan");
    wl.insertAtEnd(102, "Sara Khan");
    wl.insertAtEnd(103, "Bilal Ahmed");
    wl.insertAtEnd(104, "Fatima Malik");
    wl.insertAtEnd(105, "Usman Tariq");

    section("STEP 2: Complete Waiting List");
    wl.displayList();

    section("STEP 3: Search for Roll# 103");
    wl.searchStudent(103);

    section("STEP 4: Delete Roll# 102 (Sara Khan)");
    wl.deleteByRollNo(102);

    section("STEP 5: Updated Waiting List");
    wl.displayList();

    section("STEP 6: Count Remaining Students");
    wl.countStudents();

    cout << "\n";
    return 0;
}
