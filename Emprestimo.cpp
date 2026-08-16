#include "Emprestimo.h"
#include <iostream>

using std::cout;
using std::endl;

Emprestimo::Emprestimo(int cod, Usuario *us) : codigo(cod), usuario(us)
{
}

// Metodos de acesso
int Emprestimo::getCodigo() const
{
    return codigo;
}

Usuario *Emprestimo::getUsuario() const
{
    return usuario;
}

std::vector<ItemEmprestimo> Emprestimo::getItens() const
{
    return itens;
}

// Metodos de alteracao
void Emprestimo::setCodigo(int codigo)
{
    this->codigo = codigo;
}

void Emprestimo::setUsuario(Usuario *us)
{
    this->usuario = us;
}

// Metodos
// Adiciona um exemplar ao emprestimo e marca ele como EMPRESTADO
void Emprestimo::adicionarItem(Livro* livro, ExemplarLivro& exemplar)
{
    for (int i = 0; i < itens.size(); i++)
    {
        if (itens[i].getCodigoDoExemplar() == exemplar.getNroDoExemplar() && itens[i].getLivro() == livro)
        {
            std::cout << "ERRO: Este exemplar ja esta no emprestimo." << std::endl;
            return;
        }
    }

    ItemEmprestimo novoItem(livro, exemplar.getNroDoExemplar());
    itens.push_back(novoItem);

    exemplar.setStatus(StatusEmprestimo::EMPRESTADO);
}

void Emprestimo::mostrarDetalhes() const
{
    cout << "Emprestimo: " << codigo << endl;

    if (usuario != nullptr)
    {
        usuario->apresentar(); // polimorfismo
    }
    else
    {
        cout << "Usuario nao informado." << endl;
    }

    cout << "Itens: " << endl;

    for (int i = 0; i < itens.size(); i++)
    {
        itens[i].imprimirDadosItem();
    }
}