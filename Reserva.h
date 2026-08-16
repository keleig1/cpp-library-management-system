#ifndef RESERVA_H
#define RESERVA_H

#include <iostream>
#include "Usuario.h"
#include "Livro.h"
#include "Data.h"

class Reserva
{
private:
    int id;
    Data dataInicio;
    Data dataFim;
    Usuario* usuario;
    Livro* livro;

public:
    Reserva(int id, const Data& dataInicio, const Data& dataFim, Usuario* usuario, Livro* livro);

    int getCodigo() const;
    int getId() const;

    Data getDataInicio() const;
    Data getDataFim() const;

    Usuario* getUsuario() const;
    Livro* getLivro() const;

    bool conflitaComPeriodo(const Data& inicio, const Data& fim) const;

    void exibirReserva() const;
};

#endif