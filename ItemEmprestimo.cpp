#include "ItemEmprestimo.h"
#include "Livro.h"

ItemEmprestimo::ItemEmprestimo(Livro* l, int codExemplar)
{
    livro = l;
    codigoDoExemplar = codExemplar;
    dataParaDevolucao = 0;
    dataQueFoiDevolvido = 0;
}

// Metodos de acesso
Livro* ItemEmprestimo::getLivro() const
{
    return livro;
}

int ItemEmprestimo::getCodigoDoExemplar() const
{
    return codigoDoExemplar;
}

// Metodos de alteracao
void ItemEmprestimo::setLivro(Livro* l)
{
    livro = l;
}

void ItemEmprestimo::setCodigoDoExemplar(int codExemplar)
{
    this->codigoDoExemplar = codExemplar;
}

// Metodos
// Imprime qual exemplar faz parte deste item de emprestimo
void ItemEmprestimo::imprimirDadosItem() const
{
    cout << "Exemplar: " << codigoDoExemplar << endl;
}
