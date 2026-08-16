#ifndef DATA_H
#define DATA_H

#include <iostream>
#include "ExcecoesBiblioteca.h"

class Data
{
private:
    int dia;
    int mes;
    int ano;

public:
    Data();
    Data(int dia, int mes, int ano);

    int getDia() const;
    int getMes() const;
    int getAno() const;

    bool ehValida() const;
    void imprimir() const;

    bool operator==(const Data& outra) const;
    bool operator!=(const Data& outra) const;
    bool operator<(const Data& outra) const;
    bool operator<=(const Data& outra) const;
    bool operator>(const Data& outra) const;
    bool operator>=(const Data& outra) const;
};

#endif