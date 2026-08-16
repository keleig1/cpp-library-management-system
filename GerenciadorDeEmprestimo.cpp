#include "GerenciadorDeEmprestimo.h"
#include "Repositorio.h"
#include "ExcecoesBiblioteca.h"
#include "Livro.h"
#include "Emprestimo.h"
#include "Aluno.h"
#include <iostream>

void GerenciadorDeEmprestimo::criarEmprestimo(int codigoUsuario, int codigoLivro) {
    // Busca manual no repositorio de usuarios ja que buscarPorCodigo nao existe la
    Usuario* usuario = Repositorio<Usuario>::buscarPorCodigo(codigoUsuario);

    Livro* livro = Repositorio<Livro>::buscarPorCodigo(codigoLivro);

    if (usuario == nullptr || livro == nullptr) {
        throw BibliotecaException("Usuario ou Livro nao encontrado no sistema.");
    }

    if (usuario->getStatus() == StatusUsuario::EM_DEBITO) {
        throw UsuarioBloqueadoException();
    }

    int contagemEmprestimos = 0;
    std::vector<Emprestimo*> todosEmprestimos = Repositorio<Emprestimo>::listarTodos();
    
    for (Emprestimo* emp : todosEmprestimos) {
        if (emp != nullptr && *(emp->getUsuario()) == *usuario) {
            contagemEmprestimos++;
        }
    }

    int limiteMaximo = (dynamic_cast<Aluno*>(usuario) != nullptr) ? 3 : 5;
    if (contagemEmprestimos >= limiteMaximo) {
        throw LimiteLivrosExcedidoException();
    }

    ExemplarLivro* exemplar = nullptr;
    for (auto& ex : livro->getExemplares()) {
        if (ex.getStatus() == StatusEmprestimo::DISPONIVEL) {
            exemplar = &ex;
            break;
        }
    }

    if (exemplar == nullptr) {
        throw EstoqueEsgotadoException();
    }

    exemplar->setStatus(StatusEmprestimo::EMPRESTADO);
    
    // Corrigido para o construtor real do Kelechi de 2 parametros
    Emprestimo* novoEmprestimo = new Emprestimo(todosEmprestimos.size() + 1, usuario);
    novoEmprestimo->adicionarItem(livro, *exemplar);
    
    Repositorio<Emprestimo>::adicionar(novoEmprestimo);
}

void GerenciadorDeEmprestimo::devolverLivro(int idEmprestimo, bool comAtraso) {
    std::vector<Emprestimo*> todos = Repositorio<Emprestimo>::listarTodos();
    Emprestimo* alvo = nullptr;
    int indexParaRemover = -1;

    for (size_t i = 0; i < todos.size(); i++) {
        if (todos[i] != nullptr && todos[i]->getCodigo() == idEmprestimo) {
            alvo = todos[i];
            indexParaRemover = i;
            break;
        }
    }

    if (alvo == nullptr) {
        throw BibliotecaException("Registro de Emprestimo nao localizado.");
    }

    // Restaurar status dos exemplares
    for (const auto& item : alvo->getItens()) {
        Livro* l = item.getLivro();
        if (l != nullptr) {
            for (auto& ex : l->getExemplares()) {
                if (ex.getNroDoExemplar() == item.getCodigoDoExemplar()) {
                    ex.setStatus(StatusEmprestimo::DISPONIVEL);
                    break;
                }
            }
        }
    }

    if (comAtraso) {
        alvo->getUsuario()->setStatus(StatusUsuario::EM_DEBITO);
        std::cout << "\nATENCAO: Livro devolvido com atraso! Usuario bloqueado por debito." << std::endl;
    }

    delete alvo;
    Repositorio<Emprestimo>::removerPorIndex(indexParaRemover);
}