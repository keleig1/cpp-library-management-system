#include "Reserva.h"

Reserva::Reserva(int id, const Data& dataInicio, const Data& dataFim, Usuario* usuario, Livro* livro)
    : dataInicio(dataInicio), dataFim(dataFim)
{
    this->id = id;
    this->usuario = usuario;
    this->livro = livro;
}

int Reserva::getCodigo() const
{
    return id;
}

int Reserva::getId() const
{
    return id;
}

Data Reserva::getDataInicio() const
{
    return dataInicio;
}

Data Reserva::getDataFim() const
{
    return dataFim;
}

Usuario* Reserva::getUsuario() const
{
    return usuario;
}

Livro* Reserva::getLivro() const
{
    return livro;
}

bool Reserva::conflitaComPeriodo(const Data& inicio, const Data& fim) const
{
    // Dois periodos conflitam quando eles se sobrepoem.
    return !(fim < dataInicio || dataFim < inicio);
}

void Reserva::exibirReserva() const
{
    std::cout << "ID da reserva: " << id << std::endl;

    std::cout << "Periodo: ";
    dataInicio.imprimir();
    std::cout << " ate ";
    dataFim.imprimir();
    std::cout << std::endl;

    if (usuario != nullptr)
    {
        usuario->apresentar();
    }

    if (livro != nullptr)
    {
        livro->imprimirDadosLivro();
    }

    std::cout << "-----------------------------" << std::endl;
}