#ifndef GERENCIADORRESERVAS_H
#define GERENCIADORRESERVAS_H

#include "Usuario.h"
#include "Livro.h"
#include "Data.h"

class GerenciadorReservas
{
public:
    static void criarReserva(Usuario* usuario, Livro* livro, const Data& dataInicio, const Data& dataFim);
    static bool livroDisponivelNoPeriodo(Livro* livro, const Data& dataInicio, const Data& dataFim);
    static void listarTodasReservas();
};

#endif