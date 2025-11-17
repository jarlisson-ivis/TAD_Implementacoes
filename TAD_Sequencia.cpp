#include <iostream>
#include <stdio.h>

using namespace std;

class Sequence{
private:
    int *array;
    int size;
    int capacity;

    //Verifica capacidade para inserção
    void verify_capacity(){

        //se couber não redimensiona
        if (size < capacity) return;
    
        //se não aumenta a capacidade
        int newCapacity = capacity + 1;

        //cria um novo array com a nova capacidade
        int *newArray = new int[newCapacity];

        //copia o array antigo para o novo
        for (int i = 0; i < size; ++i){
            newArray[i] = array[i];
        }

        //apaga o antigo
        delete[] array;

        //substitui o antigo pelo novo nas variáveis.
        array = newArray;
        capacity = newCapacity;

    }

public:

    // construtor
    Sequence(){
        array = nullptr;
        size = 0;
        capacity = 0;
    }

    // destrutor
    ~Sequence(){ 
        delete[] array; 
    }

    //inserir
    bool insert(int pos, int elem){

        //Verifica se a posição de inserção é valida
        if(pos > size){
            cout << "insert(): Posição inválida" << endl;
            return false;
        }

        //verifica capacidade
        verify_capacity();

        //desloca elementos para a direita e
        //abre espaço para o novo elemento
        for (int i = size; i > pos; --i){
            array[i] = array[i - 1];
        }

        //insere
        array[pos] = elem;

        //aumenta o tamanho
        size++;

        //deu certo
        return true;

    }

    int remove(int pos){

        //Verifica se a posição de remoção é valida
        if(pos > size){
            cout << "remove(): Posição inválida" << endl;
            return NULL;
        }

        //armazena o elem. de saída
        int out = array[pos];

        //desloca elementos
        for(int i = pos; i + 1 < size; ++i){
            array[i] = array[i + 1];
        }

        //diminui o tamanho
        size--;

        return out;

    }

    int get(int pos){

        //Verifica se é valido
        if(pos > size){
            cout << "get(): Posição inválida" << endl;
            return NULL;
        }

        //saída
        return array[pos];
    }

    void print() const{
        std::cout << "[";
        for (int i = 0; i < size; ++i){
            std::cout << array[i];
            if (i + 1 < size) std::cout << ", ";
        }
        std::cout << "]\n";
    }

};

int main(){

    Sequence s;

    s.insert(0, 10);
    s.insert(1, 9);
    s.insert(2, 8);
    s.insert(3, 7);
    s.insert(4, 6);
    s.insert(5, 5);
    s.insert(6, 4);
    s.insert(7, 3);
    s.insert(8, 2);
    s.insert(9, 1);

    s.print();

    s.remove(1);
    s.remove(8);

    s.print();

    return 0;
}