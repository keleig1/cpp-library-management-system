#ifndef REPOSITORIO_H
#define REPOSITORIO_H
#include "ExcecoesBiblioteca.h"
#include <vector>

template <typename T>
class Repositorio {
private:
    static std::vector<T*> entidades;

public:
    static void adicionar(T* entidade)
{
    if (entidade == nullptr)
    {
        throw EntidadeNaoEncontradaException();
    }
    if (buscarPorCodigo(entidade->getCodigo()) != nullptr)
    {
        throw EntidadeDuplicadaException();
    }
    entidades.push_back(entidade);
}

    static std::vector<T*> listarTodos() {
        return entidades;
    }

    static T* buscarPorCodigo(int codigo) {
        for (T* entidade : entidades) {
            if (entidade != nullptr && entidade->getCodigo() == codigo) {
                return entidade;
            }
        }
        return nullptr;
    }

    static void removerPorIndex(int index) {
        if (index >= 0 && index < entidades.size()) {
            entidades.erase(entidades.begin() + index);
        }
    }

    static bool removerPorCodigo(int codigo) {
        for (int i = 0; i < entidades.size(); i++) {
            if (entidades[i] != nullptr && entidades[i]->getCodigo() == codigo) {
                entidades.erase(entidades.begin() + i);
                return true;
            }
        }
        return false;
    }
};

// Inicialização do membro estático
template <typename T>
std::vector<T*> Repositorio<T>::entidades;

#endif