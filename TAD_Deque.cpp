#include <iostream>
#include <stdio.h>

using namespace std;

class Deck {
private:

    struct Node {
        int value;
        Node *prev;
        Node *next;

        //construtor do nó
        Node(int v){
            value = v;
            prev = nullptr;
            next = nullptr;
        }
    };

    Node *head; // sentinela inicial
    Node *tail; // sentinela final

public:

    //construtor
    Deck(){

        //Sentinelas (guardam valor inútil)
        head = new Node(0);
        tail = new Node(0);

        // ligando sentinelas entre si
        head->next = tail;
        tail->prev = head;

    }

    //destrutor
    ~Deck(){ 

        //início da lista
        Node *current = head;

        //Percorre a lista apagando.
        while (current != nullptr) {
            Node *next = current->next;
            delete current;
            current = next;
        }
        
    }

    bool isEmpty(){
        //Se o ponteiro next do head aponta
        //para tail, a lista está vazia
        return head->next == tail;
    }

    // Inserir no início
    void pushFront(int value) {

        //Novo nó
        Node *node = new Node(value);

        //Primeiro nó
        Node *first = head->next;

        //Conecta next do novo nó ao primeiro nó
        node->next = first;

        //Conecta prev do novo nó ao início (head)
        node->prev = head;

        //Ajusta os ponteiros de head e first
        head->next = node;
        first->prev = node;
    }

    // Inserir no final
    void pushBack(int value) {

        //Novo nó
        Node *node = new Node(value);

        //Último nó
        Node *last = tail->prev;

        //Conecta next do novo nó ao fim (tail)
        node->next = tail;

        //Conecta prev do novo nó ao último nó
        node->prev = last;

        //Ajusta os ponteiros de next e prev
        last->next = node;
        tail->prev = node;
    }

    // Remover do início
    int popFront() {

        //Primeiro nó
        Node *first = head->next;

        //Se 'next' de 'head' aponta para 'tail',
        //a lista está vazia
        if (first == tail) {
            cout << "Deque vazio!\n";
            return NULL;
        }

        //Armazena valor do primeiro nó
        int value = first->value;

        //Nó seguinte
        Node *second = first->next;

        //Remove o primeiro elemento
        head->next = second;
        second->prev = head;

        delete first;
        return value;
    }

    // Remover do final
    int popBack() {

        //Último nó
        Node *last = tail->prev;

        //Se 'prev' de 'tail' aponta para 'head',
        //a lista está vazia
        if (last == head) {
            cout << "Deque vazio!\n";
            return NULL;
        }

        //armazena o valor do último nó
        int value = last->value;

        //Penúltimo nó
        Node *before = last->prev;

        //remove o último nó
        tail->prev = before;
        before->next = tail;

        delete last;
        return value;
    }

    void print(){
        Node *current = head->next;
        cout << "[";
        while (current != tail){
            cout << current->value;
            if (current->next != tail) cout << ", ";
            current = current->next;
        }
        cout << "]\n";
    }

};

int main(){

    Deck A;

    A.pushFront(1);
    A.pushFront(2);
    A.pushFront(3);

    A.pushBack(4);
    A.pushBack(5);

    A.popFront();
    A.popBack();

    A.print();
    
    return 0;
}
