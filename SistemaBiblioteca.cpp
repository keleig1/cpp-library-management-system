#include "SistemaBiblioteca.h"
#include "GerenciadorDeEmprestimo.h"
#include "Repositorio.h"
#include "ExcecoesBiblioteca.h"
#include "Livro.h"
#include "Emprestimo.h"
#include "Reserva.h"
#include "StatusEmprestimo.h"
#include "Aluno.h"
#include "Professor.h"
#include "Autor.h"
#include "Editora.h"
#include "GerenciadorReservas.h"
#include "Data.h"
#include "Endereco.h"
#include <iostream>

using std::cout;
using std::cin;
using std::endl;
using std::string;

// BANCO DE DADOS MOCKADO (CARGA INICIAL)
void SistemaBiblioteca::inicializarBancoDeDadosMock() {
    Aluno* alunoNormal = new Aluno(1, "Aluno 1 (Normal)", StatusUsuario::HABILITADO, 202601);
    Repositorio<Usuario>::adicionar(alunoNormal);

    Aluno* alunoDevedor = new Aluno(2, "Aluno 2 (Devedor)", StatusUsuario::EM_DEBITO, 202602);
    Repositorio<Usuario>::adicionar(alunoDevedor);

    Aluno* alunoLimite = new Aluno(3, "Aluno 3 (No Limite)", StatusUsuario::HABILITADO, 202603);
    Repositorio<Usuario>::adicionar(alunoLimite);

    Professor* profNormal = new Professor(4, "Professor 1", StatusUsuario::HABILITADO);
    Repositorio<Usuario>::adicionar(profNormal);

    std::vector<Autor> autores;
    autores.push_back(Autor(1, "Eric Evans"));
    
    Endereco endEd("Rua das Flores", 100, "Centro", "Sao Carlos", "SP", "13560-000");
    Editora editora(1, "Editora Campus C++", &endEd);

    Livro* livroA = new Livro(10, "Livro A", 1, 150.0, 2020, 0, 14, autores, editora, 500);
    livroA->criarExemplares(2);
    Repositorio<Livro>::adicionar(livroA);

    Livro* livroB = new Livro(20, "Livro B (Emprestado)", 3, 200.0, 2024, 0, 7, autores, editora, 350);
    livroB->criarExemplares(1);
    livroB->getExemplares()[0].setStatus(StatusEmprestimo::EMPRESTADO);
    Repositorio<Livro>::adicionar(livroB);

    // Mockar 3 emprestimos para o Aluno 3
    for (int i = 0; i < 3; i++) {
        Emprestimo* emp = new Emprestimo(i + 100, alunoLimite);
        Repositorio<Emprestimo>::adicionar(emp);
    }
}

// INTERFACE DO MENU PRINCIPAL
void SistemaBiblioteca::exibirMenu() {
    int opcao = -1;
    while (opcao != 0) {
        cout << "\n=================================" << endl;
        cout << "    SISTEMA DE GESTAO BIBLIOTECA " << endl;
        cout << "=================================" << endl;
        cout << "1. Cadastrar Usuario" << endl;
        cout << "2. Cadastrar Livro" << endl;
        cout << "3. Registrar Emprestimo" << endl;
        cout << "4. Devolver Livro" << endl;
        cout << "5. Criar Reserva" << endl;
        cout << "6. Listar Emprestimos" << endl;
        cout << "7. Listar Reservas" << endl;
        cout << "8. Remover Livro" << endl;
        cout << "0. Sair do Sistema" << endl;
        cout << "---------------------------------" << endl;
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        try {
            switch (opcao) {
                case 1: cadastrarUsuario(); break;
                case 2: cadastrarLivro(); break;
                case 3: criarEmprestimo(); break;
                case 4: devolverLivro(); break;
                case 5: criarReserva(); break;
                case 6: listarEmprestimos(); break;
                case 7: listarReservas(); break;
                case 8: removerLivro(); break;
                case 0: cout << "\nFinalizando aplicacao..." << endl; break;
                default: cout << "\nOpcao invalida! Tente novamente." << endl; break;
            }
        } catch (const BibliotecaException& e) {
            cout << "\nERRO DE NEGOCIO: " << e.what() << endl;
        } catch (const std::exception& e) {
            cout << "\nERRO INESPERADO: " << e.what() << endl;
        }
    }
}

// FUNCOES DO MENU COM TRATAMENTO DE EXCECOES
void SistemaBiblioteca::criarEmprestimo() {
    int codUser, codLivro;
    cout << "\n=== REGISTRAR EMPRESTIMO ===" << endl;
    cout << "Codigo do Usuario: "; cin >> codUser;
    cout << "Codigo do Livro: "; cin >> codLivro;

    GerenciadorDeEmprestimo::criarEmprestimo(codUser, codLivro);
    cout << "\nSUCESSO: Emprestimo gerado e salvo com sucesso!" << endl;
}

void SistemaBiblioteca::devolverLivro() {
    int idEmp, opcaoAtraso;
    cout << "\n=== DEVOLUCAO DE LIVRO ===" << endl;
    cout << "Codigo do Emprestimo: "; cin >> idEmp;
    cout << "Houve atraso? (1 - Sim / 0 - Nao): "; cin >> opcaoAtraso;

    GerenciadorDeEmprestimo::devolverLivro(idEmp, (opcaoAtraso == 1));
    cout << "\nSUCESSO: Devolucao processada com sucesso!" << endl;
}

void SistemaBiblioteca::cadastrarLivro() {
    int codigo, ano, qtdExemplares;
    string titulo, nomeAutor, nomeEditora, rua, cidade;
    float preco;

    cout << "\n=== CADASTRAR NOVO LIVRO ===" << endl;
    cout << "Codigo do livro: "; cin >> codigo;
    cin.ignore();
    cout << "Titulo do livro: "; getline(cin, titulo);
    cout << "Preco: "; cin >> preco;
    cout << "Ano: "; cin >> ano;
    cout << "Quantidade de Exemplares: "; cin >> qtdExemplares;
    cin.ignore();

    cout << "Nome do Autor: "; getline(cin, nomeAutor);
    Autor autorObjeto(1, nomeAutor);
    std::vector<Autor> listaAutores;
    listaAutores.push_back(autorObjeto);

    cout << "Rua da Editora: "; getline(cin, rua);
    cout << "Cidade da Editora: "; getline(cin, cidade);
    Endereco enderecoEditora(rua, 100, "Centro", cidade, "SP", "13560-000");

    cout << "Nome da Editora: "; getline(cin, nomeEditora);
    Editora editoraObjeto(1, nomeEditora, &enderecoEditora);

    Livro* novoLivro = new Livro(codigo, titulo, 1, preco, ano, 0, 14, listaAutores, editoraObjeto, 300);
    novoLivro->criarExemplares(qtdExemplares);

    Repositorio<Livro>::adicionar(novoLivro);
    cout << "\nSUCESSO: Livro cadastrado com Autor, Editora e Endereco vinculados!" << endl;
}

// Mantem as funcoes usadas pelo menu para evitar erro de referencia indefinida
void SistemaBiblioteca::cadastrarUsuario() {
    int tipo, codigo, ra;
    string nome;
    cout << "\n=== CADASTRAR USUARIO ===" << endl;
    cout << "Tipo (1 - Aluno / 2 - Professor): "; cin >> tipo;
    cout << "Codigo: "; cin >> codigo;
    cin.ignore();
    cout << "Nome: "; getline(cin, nome);

    if (tipo == 1) {
        cout << "RA do Aluno: "; cin >> ra;
        Aluno* novoAluno = new Aluno(codigo, nome, StatusUsuario::HABILITADO, ra);
        Repositorio<Usuario>::adicionar(novoAluno);
    } else {
        Professor* novoProf = new Professor(codigo, nome, StatusUsuario::HABILITADO);
        Repositorio<Usuario>::adicionar(novoProf);
    }
    cout << "\nSUCESSO: Usuario cadastrado com sucesso!" << endl;
}

void SistemaBiblioteca::criarReserva()
{
    int codUser;
    int codLivro;

    int diaInicio, mesInicio, anoInicio;
    int diaFim, mesFim, anoFim;

    cout << "\n=== CRIAR RESERVA ===" << endl;

    cout << "Codigo do Usuario: ";
    cin >> codUser;

    cout << "Codigo do Livro: ";
    cin >> codLivro;

    cout << "Data de inicio da reserva" << endl;
    cout << "Dia: ";
    cin >> diaInicio;
    cout << "Mes: ";
    cin >> mesInicio;
    cout << "Ano: ";
    cin >> anoInicio;

    cout << "Data final da reserva" << endl;
    cout << "Dia: ";
    cin >> diaFim;
    cout << "Mes: ";
    cin >> mesFim;
    cout << "Ano: ";
    cin >> anoFim;

    Data dataInicio(diaInicio, mesInicio, anoInicio);
    Data dataFim(diaFim, mesFim, anoFim);

    Usuario* usuario = Repositorio<Usuario>::buscarPorCodigo(codUser);
    Livro* livro = Repositorio<Livro>::buscarPorCodigo(codLivro);

    GerenciadorReservas::criarReserva(usuario, livro, dataInicio, dataFim);

    cout << "\nSUCESSO: Reserva criada com sucesso!" << endl;
}

void SistemaBiblioteca::listarEmprestimos() {
    cout << "\n=== LISTA DE EMPRESTIMOS ATIVOS ===" << endl;
    auto lista = Repositorio<Emprestimo>::listarTodos();
    if (lista.empty()) {
        cout << "Nenhum emprestimo registrado." << endl;
        return;
    }
    for (auto* emp : lista) {
        if (emp != nullptr) {
            cout << "Cod Emprestimo: " << emp->getCodigo() 
                 << " | Usuario: " << emp->getUsuario()->getNome() << endl;
        }
    }
}

void SistemaBiblioteca::listarReservas()
{
    cout << "\n=== LISTA DE RESERVAS ===" << endl;
    GerenciadorReservas::listarTodasReservas();
}

void SistemaBiblioteca::removerLivro()
{
    int codigo;

    cout << "\n=== REMOVER LIVRO ===" << endl;
    cout << "Codigo do Livro a ser removido: ";
    cin >> codigo;

    Livro* livro = Repositorio<Livro>::buscarPorCodigo(codigo);

    if (livro == nullptr)
    {
        throw EntidadeNaoEncontradaException();
    }

    // Nao remove livro com exemplares emprestados.
    for (int i = 0; i < (int)livro->getExemplares().size(); i++)
    {
        if (livro->getExemplares()[i].getStatus() == StatusEmprestimo::EMPRESTADO)
        {
            throw RemocaoNaoPermitidaException();
        }
    }

    // Nao remove livro que possui reservas.
    std::vector<Reserva*> reservas = Repositorio<Reserva>::listarTodos();

    for (int i = 0; i < (int)reservas.size(); i++)
    {
        if (reservas[i] != nullptr &&
            reservas[i]->getLivro() != nullptr &&
            *(reservas[i]->getLivro()) == *livro)
        {
            throw RemocaoNaoPermitidaException();
        }
    }

    Repositorio<Livro>::removerPorCodigo(codigo);
    delete livro;

    cout << "\nLivro removido com sucesso!" << endl;
}
// METODO DE ENTRADA PRINCIPAL
void SistemaBiblioteca::executar() {
    inicializarBancoDeDadosMock();
    exibirMenu();
}