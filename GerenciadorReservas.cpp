#include "GerenciadorReservas.h"
#include "Repositorio.h"
#include "ExcecoesBiblioteca.h"
#include "StatusEmprestimo.h"
#include "Reserva.h"
#include <iostream>
#include <vector>

void GerenciadorReservas::criarReserva(Usuario* usuario, Livro* livro, const Data& dataInicio, const Data& dataFim)
{
    if (usuario == nullptr)
    {
        throw EntidadeNaoEncontradaException();
    }

    if (livro == nullptr)
    {
        throw EntidadeNaoEncontradaException();
    }

    if (usuario->getStatus() == StatusUsuario::EM_DEBITO)
    {
        throw UsuarioBloqueadoException();
    }

    if (dataFim < dataInicio)
    {
        throw DataInvalidaException();
    }

    if (!livroDisponivelNoPeriodo(livro, dataInicio, dataFim))
    {
        throw ReservaIndisponivelException();
    }

    int codigo = (int)Repositorio<Reserva>::listarTodos().size() + 1;

    Reserva* novaReserva = new Reserva(codigo, dataInicio, dataFim, usuario, livro);

    Repositorio<Reserva>::adicionar(novaReserva);
}

bool GerenciadorReservas::livroDisponivelNoPeriodo(Livro* livro, const Data& dataInicio, const Data& dataFim)
{
    if (livro == nullptr)
    {
        return false;
    }

    int exemplaresDisponiveis = 0;

    // Conta os exemplares disponiveis deste livro.
    for (int i = 0; i < (int)livro->getExemplares().size(); i++)
    {
        if (livro->getExemplares()[i].getStatus() == StatusEmprestimo::DISPONIVEL)
        {
            exemplaresDisponiveis++;
        }
    }

    int reservasNoPeriodo = 0;
    std::vector<Reserva*> reservas = Repositorio<Reserva>::listarTodos();

    //  Conta reservas do mesmo livro que conflitam com o periodo.
    for (int i = 0; i < (int)reservas.size(); i++)
    {
        if (reservas[i] != nullptr &&
            reservas[i]->getLivro() != nullptr &&
            *(reservas[i]->getLivro()) == *livro &&
            reservas[i]->conflitaComPeriodo(dataInicio, dataFim))
        {
            reservasNoPeriodo++;
        }
    }

    return reservasNoPeriodo < exemplaresDisponiveis;
}

void GerenciadorReservas::listarTodasReservas()
{
    std::vector<Reserva*> reservas = Repositorio<Reserva>::listarTodos();

    if (reservas.size() == 0)
    {
        std::cout << "Nenhuma reserva registrada." << std::endl;
        return;
    }

    for (int i = 0; i < (int)reservas.size(); i++)
    {
        if (reservas[i] != nullptr)
        {
            reservas[i]->exibirReserva();
        }
    }
}