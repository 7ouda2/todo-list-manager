#include <iostream>
#include <string>
#include <limits>
using namespace std;

class Node {
public:
    string data;
    Node* next;
    Node(string x) {
        data = x;
        next = nullptr;
    }
};

class Stack {
private:
    Node* top;
    int count;
public:
    Stack() {
        top = nullptr;
        count = 0;
    }
    bool isEmpty() {
        return top == nullptr;
    }
    void push(string x) {
        Node* newNode = new Node(x);
        newNode->next = top;
        top = newNode;
        count++;
    }
    string pop() {
        if (isEmpty()) return "";
        Node* temp = top;
        string task = temp->data;
        top = top->next;
        delete temp;
        count--;
        return task;
    }
    string peek() {
        if (isEmpty()) return "";
        return top->data;
    }
    void display() {
        if (isEmpty()) {
            cout << "No tasks available.\n";
            return;
        }
        Node* current = top;
        int i = 1;
        while (current != nullptr) {
            cout << i++ << ". " << current->data << endl;
            current = current->next;
        }
    }
    int sizeStack() {
        return count;
    }
    void clear() {
        while (!isEmpty()) pop();
    }
    ~Stack() {
        clear();
    }
};

int main() {
    Stack tasks;
    int choice;
    string task;
    do {
        cout << "\n================================\n"
            << "       TO-DO LIST MANAGER\n"
            << "================================\n"
            << "1. Add New Task\n"
            << "2. Complete Latest Task\n"
            << "3. View Latest Task\n"
            << "4. Display All Tasks\n"
            << "5. Display Number of Tasks\n"
            << "6. Check if List is Empty\n"
            << "7. Clear All Tasks\n"
            << "0. Exit\n"
            << "Enter your choice: ";
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice.\n";
            choice = -1;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (choice) {
        case 1:
            cout << "Enter task: ";
            if (!getline(cin, task)) return 0;
            if (task.find_first_not_of(" \t\r") == string::npos)
                cout << "Task cannot be empty.\n";
            else {
                tasks.push(task);
                cout << "Task added successfully.\n";
            }
            break;
        case 2:
            if (tasks.isEmpty()) cout << "No tasks available.\n";
            else cout << "Completed: " << tasks.pop() << endl;
            break;
        case 3:
            if (tasks.isEmpty()) cout << "No tasks available.\n";
            else cout << "Latest task: " << tasks.peek() << endl;
            break;
        case 4:
            tasks.display();
            break;
        case 5:
            cout << "Number of tasks: " << tasks.sizeStack() << endl;
            break;
        case 6:
            if (tasks.isEmpty()) cout << "List is empty.\n";
            else cout << "List is not empty.\n";
            break;
        case 7:
            tasks.clear();
            cout << "All tasks cleared.\n";
            break;
        case 0:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}
