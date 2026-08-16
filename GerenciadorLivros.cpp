#include "GerenciadorLivros.h"
#include "Repositorio.h"
#include "ExcecoesBiblioteca.h"
#include "StatusEmprestimo.h"
#include "Livro.h"
#include <iostream>
using std::cout;
void GerenciadorLivros::removerLivro(int codigo){
    Livro* livro = Repositorio<Livro>::buscarPorCodigo(codigo);
    if(livro == nullptr){
        throw BibliotecaException("Livro nao encontrado.");
    }
    for(int i = 0; i < livro->getExemplares().size() ;i++){
        if(livro->getExemplares()[i].getStatus() == StatusEmprestimo::EMPRESTADO){
            throw BibliotecaException("Nao foi possivel remover o livro. Exemplar emprestado.");
        }
    }
    if(Repositorio<Livro>::removerPorCodigo(codigo)){
        std::cout << "Livro removido com sucesso." << std::endl;
    }
    else{
        throw BibliotecaException("ERRO: Nao foi possivel remover o livro.");
    }
}