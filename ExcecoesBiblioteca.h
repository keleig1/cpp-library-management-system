#ifndef EXCECOES_BIBLIOTECA_H
#define EXCECOES_BIBLIOTECA_H

#include <exception>
#include <string>

class BibliotecaException : public std::exception
{
protected:
    std::string mensagem;

public:
    BibliotecaException(const std::string& msg) : mensagem(msg) {}

    virtual const char* what() const noexcept override
    {
        return mensagem.c_str();
    }
};

class LimiteLivrosExcedidoException : public BibliotecaException
{
public:
    LimiteLivrosExcedidoException()
        : BibliotecaException("Limite maximo de emprestimos simultaneos atingido para este usuario.") {}
};

class UsuarioBloqueadoException : public BibliotecaException
{
public:
    UsuarioBloqueadoException()
        : BibliotecaException("Usuario possui debitos pendentes e nao pode realizar esta operacao.") {}
};

class EstoqueEsgotadoException : public BibliotecaException
{
public:
    EstoqueEsgotadoException()
        : BibliotecaException("Nao ha exemplares disponiveis deste livro.") {}
};

class EntidadeDuplicadaException : public BibliotecaException
{
public:
    EntidadeDuplicadaException()
        : BibliotecaException("Esta entidade ja esta cadastrada no sistema.") {}
};

class EntidadeNaoEncontradaException : public BibliotecaException
{
public:
    EntidadeNaoEncontradaException()
        : BibliotecaException("Entidade nao encontrada no sistema.") {}
};

class ReservaIndisponivelException : public BibliotecaException
{
public:
    ReservaIndisponivelException()
        : BibliotecaException("Livro indisponivel para reserva no periodo informado.") {}
};

class DataInvalidaException : public BibliotecaException
{
public:
    DataInvalidaException()
        : BibliotecaException("Data invalida informada.") {}
};

class RemocaoNaoPermitidaException : public BibliotecaException
{
public:
    RemocaoNaoPermitidaException()
        : BibliotecaException("Remocao nao permitida: entidade participa de emprestimo ou reserva.") {}
};

#endif