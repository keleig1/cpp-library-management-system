#include "Data.h"

Data::Data()
{
    dia = 1;
    mes = 1;
    ano = 2026;
}

Data::Data(int dia, int mes, int ano)
{
    this->dia = dia;
    this->mes = mes;
    this->ano = ano;

    // Valida a data quando o objeto e criado.
    if (!ehValida())
    {
        throw DataInvalidaException();
    }
}

int Data::getDia() const
{
    return dia;
}

int Data::getMes() const
{
    return mes;
}

int Data::getAno() const
{
    return ano;
}

bool Data::ehValida() const
{
    if (ano < 1900 || mes < 1 || mes > 12 || dia < 1)
    {
        return false;
    }

    int diasNoMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    bool bissexto = (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);

    if (bissexto)
    {
        diasNoMes[1] = 29;
    }

    return dia <= diasNoMes[mes - 1];
}

void Data::imprimir() const
{
    std::cout << dia << "/" << mes << "/" << ano;
}

bool Data::operator==(const Data& outra) const
{
    return dia == outra.dia && mes == outra.mes && ano == outra.ano;
}

bool Data::operator!=(const Data& outra) const
{
    return !(*this == outra);
}

bool Data::operator<(const Data& outra) const
{
    if (ano != outra.ano)
    {
        return ano < outra.ano;
    }

    if (mes != outra.mes)
    {
        return mes < outra.mes;
    }

    return dia < outra.dia;
}

bool Data::operator<=(const Data& outra) const
{
    return (*this < outra) || (*this == outra);
}

bool Data::operator>(const Data& outra) const
{
    return outra < *this;
}

bool Data::operator>=(const Data& outra) const
{
    return (*this > outra) || (*this == outra);
}