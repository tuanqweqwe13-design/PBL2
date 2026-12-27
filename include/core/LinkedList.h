#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdexcept>

template <typename T>
struct Node {
    T data;
    Node<T>* next;

    explicit Node(const T& val) : data(val), next(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~LinkedList() {
        clear();
    }

    LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), count(0) {
        Node<T>* curr = other.head;
        while (curr != nullptr) {
            add(curr->data);
            curr = curr->next;
        }
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();
            Node<T>* curr = other.head;
            while (curr != nullptr) {
                add(curr->data);
                curr = curr->next;
            }
        }
        return *this;
    }

    /// Thêm phần tử vào cuối danh sách trong O(1) nhờ con trỏ tail
    void add(const T& val) {
        Node<T>* newNode = new Node<T>(val);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    /// Xóa phần tử tại vị trí index và cập nhật an toàn head/tail
    bool removeAt(int index) {
        if (index < 0 || index >= count || head == nullptr) {
            return false;
        }

        Node<T>* toDelete = nullptr;
        if (index == 0) {
            toDelete = head;
            head = head->next;
            if (head == nullptr) {
                tail = nullptr;
            }
        } else {
            Node<T>* prev = head;
            for (int i = 0; i < index - 1; i++) {
                prev = prev->next;
            }
            toDelete = prev->next;
            prev->next = toDelete->next;
            if (toDelete == tail) {
                tail = prev;
            }
        }

        delete toDelete;
        count--;
        return true;
    }

    T& get(int index) const {
        if (index < 0 || index >= count) {
            throw std::out_of_range("Chi so danh sach vuot qua gioi han!");
        }
        Node<T>* curr = head;
        for (int i = 0; i < index; i++) {
            curr = curr->next;
        }
        return curr->data;
    }

    int size() const {
        return count;
    }

    bool isEmpty() const {
        return count == 0;
    }

    void clear() {
        Node<T>* curr = head;
        while (curr != nullptr) {
            Node<T>* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    T& operator[](int index) const {
        return get(index);
    }
};

#endif
