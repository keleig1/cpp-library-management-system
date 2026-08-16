#ifndef ITEMEMPRESTIMO_H
#define ITEMEMPRESTIMO_H

#include <iostream>
#include <string>
#include "ExemplarLivro.h"

using namespace std;

class Livro; // Declaracao antecipada

class ItemEmprestimo
{
private:
    Livro* livro;
    int codigoDoExemplar;
    int dataParaDevolucao;
    int dataQueFoiDevolvido;

public:
    ItemEmprestimo(Livro* l, int codExemplar);

    // Metodos de acesso
    Livro* getLivro() const;
    int getCodigoDoExemplar() const;

    // Metodos de alteracao
    void setLivro(Livro* l);
    void setCodigoDoExemplar(int codExemplar);

    // Metodos
    void imprimirDadosItem() const;
};
#endif