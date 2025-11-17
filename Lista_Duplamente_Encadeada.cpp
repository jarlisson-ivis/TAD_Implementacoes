#include <iostream>
#include <stdio.h>

using namespace std;

class DoubleLinkedList {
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
    DoubleLinkedList(){

        //Sentinelas (guardam valor inútil)
        head = new Node(0);
        tail = new Node(0);

        // ligando sentinelas entre si
        head->next = tail;
        tail->prev = head;

    }

    //destrutor
    ~DoubleLinkedList(){ 

        //início da lista
        Node *current = head;

        //Percorre a lista apagando.
        while (current != nullptr) {
            Node *next = current->next;
            delete current;
            current = next;
        }
        
    }

    void insertBegin(int value){

        //novo nó com novo valor
        Node *node = new Node(value);

        //Pega o primeiro nó da lista
        //(sucessor a sentinela head)
        Node *first = head->next;

        //Conecta o ponteiro next do nó à tail
        node->next = first;

        //Conecta o ponteiro prev do nó ao nó anterior
        node->prev = head;

        //Conecta next do head ao novo nó
        head->next = node;

        //conecta o prev próximo nó ao novo nó
        first->prev = node;

    }
    
    void insertEnd(int value){
        
        //novo nó com novo valor
        Node *node = new Node(value);

        //Pega o último nó da lista
        //(antecessor a sentinela tail)
        Node *last = tail->prev;

        //Conecta o ponteiro next do nó à tail
        node->next = tail;

        //Conecta o ponteiro prev do nó ao nó anterior
        node->prev = last;

        //Conecta next do nó anterior ao novo nó
        last->next = node;

        //conecta o prev da cauda ao novo nó
        tail->prev = node;
    }


    int removeBegin(){

        //Pega o primeiro elemento da lista
        //(sucessor à head)
        Node *first = head->next;

        //Caso o elemento seja tail, ou seja
        //a lista está vazia, retorna NULL
        if (first == tail) {
            cout << "Lista vazia!" << endl;
            return NULL;
        }

        //armazena o valor
        int value = first->value;

        //Pega o próximo elemento
        Node *second = first->next;

        //Remove o primeiro elemento
        head->next = second;
        second->prev = head;

        delete first;

        return value;
    }

    int removeEnd(){

        //Último elemento
        //(antecessor de tail)
        Node *last = tail->prev;

        //Se último == head, retorna NULL
        //(lista vazia)
        if (last == head) {
            cout << "Lista vazia!" << endl;
            return NULL;
        }

        //armazena o valor do ultimo nó
        int value = last->value;

        //nó anterior ao último
        Node *before = last->prev;

        //Remove o último nó
        tail->prev = before;
        before->next = tail;

        delete last;

        return value;
    }

    void printForward(){
        Node *current = head->next;
        cout << "[";
        while (current != tail){
            cout << current->value;
            if (current->next != tail) cout << ", ";
            current = current->next;
        }
        cout << "]\n";
    }
    
    void printBackward(){
        Node *current = tail->prev;
        cout << "[";
        while (current != head){
            cout << current->value;
            if (current->prev != head) cout << ", ";
            current = current->prev;
        }
        cout << "]\n";
    }
    

};

int main(){

    DoubleLinkedList A;

    A.insertEnd(30);
    A.insertEnd(40);
    A.insertBegin(20);
    A.insertBegin(10);

    A.removeEnd();

    A.printForward();
    A.printBackward();

    return 0;
}
