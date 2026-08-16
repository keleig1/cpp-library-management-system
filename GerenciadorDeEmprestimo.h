#ifndef GERENCIADORDEEMPRESTIMO_H
#define GERENCIADORDEEMPRESTIMO_H

class GerenciadorDeEmprestimo
{
public:
    static void criarEmprestimo(int codigoUsuario, int codigoLivro);
    static void devolverLivro(int idEmprestimo, bool comAtraso);
};

#endif