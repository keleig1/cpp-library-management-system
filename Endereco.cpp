#include "Endereco.h"

Endereco::Endereco(string rua, int numero, string bairro, string cidade, string estado, string cep)
{
    this->rua = rua;
    this->numero = numero;
    this->bairro = bairro;
    this->cidade = cidade;
    this->estado = estado;
    this->cep = cep;
}

// Metodos de acesso
string Endereco::getRua() const
{

    return rua;
}

int Endereco::getNumero() const
{

    return numero;
}

std::string Endereco::getBairro() const
{

    return bairro;
}

std::string Endereco::getCidade() const
{

    return cidade;
}

std::string Endereco::getEstado() const
{

    return estado;
}

std::string Endereco::getCep() const
{

    return cep;
}

// Metodos de alteracao
void Endereco::setRua(const string r)
{
    this->rua = r;
}

void Endereco::setNumero(const int n)
{
    this->numero = n;
}

void Endereco::setBairro(const string b)
{
    this->bairro = b;
}

void Endereco::setCidade(const string c)
{
    this->cidade = c;
}

void Endereco::setEstado(const string estado)
{
    this->estado = estado;
}

void Endereco::setCep(const string cep)
{
    this->cep = cep;
}

// Metodos
void Endereco::imprimirEndereco() const
{
    cout << "Rua: " << rua << endl;
    cout << "Número: " << numero << endl;
    cout << "Bairro: " << bairro << endl;
    cout << "Cidade: " << cidade << endl;
    cout << "Estado: " << estado << endl;
    cout << "CEP: " << cep << endl;
}