#include <iostream>
#include <clocale>
#include <string>

using namespace std;

// Структура узла стека
struct Node {
    char data;
    Node* head; 
};

// Функция добавления элемента в стек (Push)
void Push(char data, Node*& MyNode) {
    Node* newNode = new Node;
    newNode->data = data;
    newNode->head = MyNode->head; 
    MyNode->head = newNode;      
}

// Функция удаления элемента из стека (Pop)
void Pop(Node*& MyNode) {
    if (MyNode->head != nullptr) {
        Node* temp = MyNode->head;
        MyNode->head = MyNode->head->head; // Вершина смещается на следующий элемент
        delete temp; //освобождение памяти                      
    }
}

// Функция полной очистки стека
void ClearStack(Node*& MyNode) {
    while (MyNode->head != nullptr) {
        Pop(MyNode);
    }
}

int main() {
    setlocale(LC_ALL, "RUS");

    // Создается объект стека. Указатель head устанавливается в NULL, то есть стек пока пустой.
    Node* MyNode = new Node;
    MyNode->head = nullptr;

    char data;
    int n;
    bool f = false;

    cout << "Сколько символов хотите вы ввести: ";
    cin >> n;

    cout << "Введите символы: ";
    for (int i = 1; i <= n; i++) {
        cin >> data;

        // символ — открывающая скобка, добавляется в стек
        if (data == '(' || data == '[' || data == '{') {
            Push(data, MyNode);
            f = true;
        }
        // Проверяется, есть ли элементы в стеке
        // Если есть, проверяет, соответствует ли текущая закрывающая скобка открывающей скобке на вершине стека.
        // Если соответствует, удаляет открывающую скобку из стека
        else if (MyNode->head != nullptr) {
            if ((data == ')' && MyNode->head->data == '(') ||
                (data == ']' && MyNode->head->data == '[') ||
                (data == '}' && MyNode->head->data == '{')) {
                Pop(MyNode);
            }
        }
    }

    // Проверяет, пуст ли стек и были ли обработаны какие-либо скобки
    if (MyNode->head == nullptr && f == true) {
        cout << "Все скобки расположены верно!" << endl;
    }
    else {
        cout << "Ошибка!" << endl;
    }

    // Очищается стек и освобождается память, чтобы избежать утечек
    ClearStack(MyNode);
    delete MyNode;

    return 0;
}
