#include <iostream>
using namespace std;

const int MAXSIZE = 16;

struct Node {
    int data;
    Node *prev;
    Node *next;
};

int *createArray(int &size);
Node *appendNode(Node *head, int value);
Node *createList(Node *head, int *array, int size);
void print(Node *head);
Node *insertAtPosition(Node *head, int pos, int value);

int main() {

    int size;
    int *array = createArray(size);

    cout << size << "\n";
    for(int i = 0; i < size; i++) {
        cout << array[i] << " ";
    }
    cout << "\n";

    Node *head = nullptr;
    head = createList(head, array, size);

    print(head);

    head = insertAtPosition(head, 0, 45);

    print(head);

    return 0;
}

int *createArray(int &size) {
    srand(time(NULL));
    size = rand() % MAXSIZE;

    int *array = new int[size];
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 10000;
    }

    return array;
}

Node *appendNode(Node *head, int value) {
    Node *newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    if(head == nullptr) {
        head = newNode;
    } else {
        Node *current = head;
        while(current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
        newNode->prev = current;
    }

    return head;
}

Node *createList(Node *head, int *array, int size) {
    for(int i = 0; i < size; i++) {
        head = appendNode(head, array[i]);
    }
    return head;
}

void print(Node *head) {
    if(head != nullptr) {
        Node *current = head;
        while(current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << "\n";
    }
}

Node *insertAtPosition(Node *head, int pos, int value) {
    Node *newNode = new Node;
    newNode->data = value;
    newNode->prev = nullptr;
    newNode->next = nullptr;

    if(pos == 0) {
        if(head == nullptr) {
            head = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    } else {
        int visited = 0;
        Node *current = head;
        while(current->next != nullptr) {
            if(pos == visited) {
                newNode->next = current;
                newNode->prev = current->prev;
                (current->prev)->next = newNode;
                current->prev = newNode;
            }
            current = current->next;
            visited++;
        }

        if(pos == visited+1) {
            current->next = newNode;
            newNode->prev = current;
        } else if(pos > visited+1) {
            cout << "Warning! Out of range\n";
        }
    }

    return head;
}