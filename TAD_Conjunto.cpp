#include <iostream>
#include <stdio.h>

using namespace std;

class Set{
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
    Set(){
        array = nullptr;
        size = 0;
        capacity = 0;
    }

    // destrutor
    ~Set(){ 
        delete[] array; 
    }

    //adicionar
    bool add(int elem){

        //Verirfica se elemento já existe
        if (contains(elem)) return false;

        //verifica capacidade
        verify_capacity();

        //insere no final do array e aumenta o tamanho
        array[size++] = elem;

        //deu certo
        return true;

    }

    //remover
    bool remove(int elem){

        //Percorre o array até encontrar o elemento
        for (int i = 0; i < size; i++){

            if (array[i] == elem){

                //remove o elemento e desloca os demais
                for (int j = i; j < size - 1; j++){
                    array[j] = array[j + 1];                    
                    size--;
                    return true;
                }

            }

        }

        //false se não encontrar o elemento
        return false;
    }

    bool contains(int elem) const{

        //Percorre todos os elementos e verifica
        //se está presente no conjunto
        for (int i = 0; i < size; i++){
            if (array[i] == elem){
                return true;
            }
        }

        return false;

    }

    static Set union_set(const Set &A, const Set &B){

        //conjunto de saída
        Set result;

        //adiciona elementos do conj. A
        for (int i = 0; i < A.size; i++){
            result.add(A.array[i]);
        }

        //adiciona elementos do conj. B
        for (int i = 0; i < B.size; i++){
            result.add(B.array[i]);
        }

        return result;
    }

    static Set intersection_set(const Set &A, const Set &B){

        //conjunto de saída
        Set result;

        //Adiciona somente os elementos de A
        //que estão contidos em B
        for (int i = 0; i < A.size; i++){
            if (B.contains(A.array[i])){
                result.add(A.array[i]);
            }
        }

        return result;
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

    Set A, B;
    
    A.add(1);
    A.add(2);
    A.add(3);
    A.add(5);

    A.print();

    B.add(3);
    B.add(4);
    B.add(5);
    B.add(6);

    B.print();

    Set C = Set::union_set(A, B);
    C.print();

    Set D = Set::intersection_set(A, B);
    D.print();

    return 0;
}