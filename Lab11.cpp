#include <iostream>

#include <algorithm>

#include <vector>

#include <clocale>

using namespace std;

struct Node {

    int data;
    Node* next;
    Node* prev;
    explicit Node(int value) : data(value), next(nullptr), prev(nullptr) {}
};

struct List {

    Node* head;
    Node* tail;
    int size;
    List() : head(nullptr), tail(nullptr), size(0) {}
    ~List() {
        del();
    }
    void pushfront(int value) {
        Node* node = new Node(value);
        if (head == nullptr) {
            head = tail = node;
        }
        else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        ++size;
    }
    void pushback(int value) {
        Node* node = new Node(value);
        if (tail == nullptr) {
            head = tail = node;
        }
        else {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
        ++size;
    }
    void popfront() {
        if (head == nullptr) return;
        Node* node = head;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        else {
            head->prev = nullptr;
        }
        delete node;
        --size;
    }
    void popback() {
        if (tail == nullptr) return;
        Node* node = tail;
        tail = tail->prev;
        if (tail == nullptr) {
            head = nullptr;
        }
        else {
            tail->next = nullptr;
        }
        delete node;
        --size;
    }
    Node* getAt(int index) const {
        if (index < 0 || index >= size) return nullptr;
        Node* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current;
    }
    // Вставка на позицию index: допустимы индексы от 0 до size включительно.
    void incert(int index, int value) {
        if (index < 0 || index > size) {
            cout << "Incorrect index" << endl;
            return;
        }
        if (index == 0) {
            pushfront(value);
            return;
        }
        if (index == size) {
            pushback(value);
            return;
        }
        Node* nextNode = getAt(index);
        Node* prevNode = nextNode->prev;
        Node* newNode = new Node(value);
        newNode->prev = prevNode;
        newNode->next = nextNode;
        prevNode->next = newNode;
        nextNode->prev = newNode;
        ++size;
    }
    // Вставка перед элементом с индексом index.
    void previncert(int index, int value) {
        if (index < 0 || index >= size) {
            cout << "Incorrect index" << endl;
            return;
        }
        incert(index, value);
    }
    // Вставка после элемента с индексом index.
    void postincert(int index, int value) {
        if (index < 0 || index >= size) {
            cout << "Incorrect index" << endl;
            return;
        }
        incert(index + 1, value);
    }
    void couter() const {
        for (Node* current = head; current != nullptr; current = current->next) {
            cout << current->data << " ";
        }
        cout << endl;
    }
    void couterRevers() const {
        for (Node* current = tail; current != nullptr; current = current->prev) {
            cout << current->data << " ";
        }
        cout << endl;
    }
    // Вставка count элементов, начиная с позиции index.
    void newelements(int count, int index) {
        if (count <= 0) return;
        if (index < 0 || index > size) {
            cout << "Incorrect index" << endl;
            return;
        }
        for (int i = 0; i < count; ++i) {
            int value;
            cin >> value;
            incert(index + i, value);
        }
    }
    void sorter() {
        vector<int> values;
        values.reserve(size);
        for (Node* current = head; current != nullptr; current = current->next) {
            values.push_back(current->data);
        }
        sort(values.begin(), values.end());
        Node* current = head;
        for (int value : values) {
            current->data = value;
            current = current->next;
        }
    }
    // Удаление count элементов, начиная с позиции index.
    void deleter(int count, int index) {
        if (count <= 0) return;
        if (index < 0 || index >= size) {
            cout << "Incorrect index" << endl;
            return;
        }
        Node* current = getAt(index);
        Node* previous = current->prev;
        for (int i = 0; i < count && current != nullptr; ++i) {
            Node* nodeToDelete = current;
            current = current->next;
            delete nodeToDelete;
            --size;
        }
        if (previous == nullptr) {
            head = current;
        }
        else {
            previous->next = current;
        }
        if (current == nullptr) {
            tail = previous;
        }
        else {
            current->prev = previous;
        }
    }
    void del() {
        while (head != nullptr) {
            popfront();
        }
    }
};

int main() {

    setlocale(LC_ALL, "");
    int count, index, value;
    cin >> count;
    List list;
    cout << "Ввод: ";
    for (int i = 0; i < count; ++i) {
        cin >> value;
        list.pushback(value);
    }
    list.couter();
    cout << endl << "Добавление элемента в начало: ";
    cin >> value;
    list.pushfront(value);
    list.couter();
    cout << endl << "Добавление элемента в конец: ";
    cin >> value;
    list.pushback(value);
    list.couter();
    cout << endl << "Добавление элемента по индексу: ";
    cin >> index >> value;
    list.incert(index, value);
    list.couter();
    cout << endl << "Добавление элемента перед элементом с индексом: ";
    cin >> index >> value;
    list.previncert(index, value);
    list.couter();
    cout << endl << "Добавление элемента после элемента с индексом: ";
    cin >> index >> value;
    list.postincert(index, value);
    list.couter();
    cout << endl << "Удаление k элементов: ";
    cin >> count >> index;
    list.deleter(count, index);
    list.couter();
    cout << endl << "Добавление k элементов: ";
    cin >> count >> index;
    list.newelements(count, index);
    list.couter();
    cout << endl << "Список, отсортированный по возрастанию: ";
    list.sorter();
    list.couter();
    list.del();
    return 0;
}

