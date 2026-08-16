#ifndef SISTEMABIBLIOTECA_H
#define SISTEMABIBLIOTECA_H

class SistemaBiblioteca
{
public:
    static void executar();

private:
    static void exibirMenu();
    static void inicializarBancoDeDadosMock();
    static void cadastrarUsuario();
    static void cadastrarLivro();
    static void criarEmprestimo();
    static void devolverLivro();
    static void criarReserva();
    static void listarEmprestimos();
    static void listarReservas();
    static void removerLivro();
};

#endif