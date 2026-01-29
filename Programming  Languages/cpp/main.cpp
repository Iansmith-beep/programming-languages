#include <iostream>
using namespace std;

template <typename T>
class LinkedList {
private:
   
    class Node {
    public:
        T data;
        Node* next;
        
        Node(const T& value) : data(value), next(nullptr) {}
    };
    
    Node* head;
    int count;
    
    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }

public:

    LinkedList() : head(nullptr), count(0) {}
    ~LinkedList() {
        clear();
    }
    LinkedList(const LinkedList& other) : head(nullptr), count(0) {
        Node* current = other.head;
        while (current != nullptr) {
            insertBack(current->data);
            current = current->next;
        }
    }
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();
            Node* current = other.head;
            while (current != nullptr) {
                insertBack(current->data);
                current = current->next;
            }
        }
        return *this;
    }
    void insertFront(const T& data) {
        Node* newNode = new Node(data);
        newNode->next = head;
        head = newNode;
        count++;
    }
    void insertBack(const T& data) {
        Node* newNode = new Node(data);
        
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        count++;
    }
    bool removeFront(T& data) {
        if (isEmpty()) {
            return false;
        }
        
        Node* temp = head;
        data = temp->data;
        head = head->next;
        delete temp;
        count--;
        return true;
    }
    bool getFront(T& data) const {
        if (isEmpty()) {
            return false;
        }
        data = head->data;
        return true;
    }
    bool isEmpty() const {
        return head == nullptr;
    }
    int size() const {
        return count;
    }
    void display() const {
        if (isEmpty()) {
            cout << "List is empty" << endl;
            return;
        }
        
        cout << "List contents: ";
        Node* current = head;
        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) {
                cout << " -> ";
            }
            current = current->next;
        }
        cout << endl;
    }
    void removeAll() {
        clear();
    }
};
int main() {
    LinkedList<int> list;
    cout << "Inserting elements at front: 3, 2, 1" << endl;
    list.insertFront(3);
    list.insertFront(2);
    list.insertFront(1);
    list.display();
    cout << "Size: " << list.size() << endl << endl;
    cout << "Inserting elements at back: 4, 5" << endl;
    list.insertBack(4);
    list.insertBack(5);
    list.display();
    cout << "Size: " << list.size() << endl << endl;
    int front;
    if (list.getFront(front)) {
        cout << "Front element: " << front << endl << endl;
    }
    int data;
    if (list.removeFront(data)) {
        cout << "Removed from front: " << data << endl;
        list.display();
        cout << "Size: " << list.size() << endl << endl;
    }
    cout << "Is list empty? " << (list.isEmpty() ? "Yes" : "No") << endl << endl;
    return 0;
}
