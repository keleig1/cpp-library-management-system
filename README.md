# Library Management System in C++

A console-based **Library Management System** developed in C++ as an academic Object-Oriented Programming project.

The system manages library users, books, copies, loans, returns, and reservations while applying business rules such as borrowing limits, user debt restrictions, book availability, and reservation conflicts.

## Features

* Register library users

  * Students
  * Professors
* Register books with:

  * Authors
  * Publisher
  * Publisher address
  * Number of available copies
* Create book loans
* Process book returns
* Create reservations for specific date ranges
* Check book availability
* List active loans
* List reservations
* Remove books when allowed
* Prevent users with outstanding debts from borrowing or reserving books
* Validate borrowing limits for different user types
* Handle invalid operations using custom exceptions

## Borrowing Rules

The system applies different borrowing limits depending on the type of user:

* **Students:** up to 3 simultaneous loans
* **Professors:** up to 5 simultaneous loans
* Users with outstanding debts cannot create new loans or reservations
* A loan can only be created if at least one copy of the selected book is available
* Books involved in active loans or reservations cannot be removed
* Reservations cannot overlap when all available copies are already reserved

## Object-Oriented Programming Concepts

This project was designed to demonstrate important C++ and OOP concepts, including:

* Classes and objects
* Encapsulation
* Inheritance
* Polymorphism
* Abstract classes
* Virtual methods
* Method overriding
* Operator overloading
* Templates
* Exception handling
* Composition and object relationships
* Dynamic casting
* STL containers such as `std::vector`

### Inheritance Structure

```text
Usuario
├── Aluno
└── Professor
```

`Usuario` is an abstract base class containing common information for library users.

`Aluno` and `Professor` inherit from `Usuario` and provide their own implementations of polymorphic behavior.

## Main Classes

Some of the main classes used in the project are:

```text
SistemaBiblioteca
Usuario
Aluno
Professor
Livro
ExemplarLivro
Autor
Editora
Endereco
Emprestimo
ItemEmprestimo
Reserva
Data
GerenciadorDeEmprestimo
GerenciadorLivros
GerenciadorReservas
Repositorio<T>
```

### Generic Repository

The project uses a generic repository implemented with C++ templates:

```cpp
Repositorio<T>
```

It is responsible for storing and managing different entities in the system.

The repository supports operations such as:

* Adding entities
* Searching by ID/code
* Listing registered entities
* Removing entities

## Exception Handling

Custom exceptions are used to handle invalid business operations.

Examples include:

```text
BibliotecaException
UsuarioBloqueadoException
LimiteLivrosExcedidoException
EstoqueEsgotadoException
EntidadeDuplicadaException
EntidadeNaoEncontradaException
ReservaIndisponivelException
DataInvalidaException
RemocaoNaoPermitidaException
```

This allows the program to separate business rules from the user interface and provide clearer error messages.

## Project Structure

```text
library-management-system-cpp/
│
├── main.cpp
│
├── SistemaBiblioteca.cpp
├── SistemaBiblioteca.h
│
├── Usuario.cpp
├── Usuario.h
├── Aluno.cpp
├── Aluno.h
├── Professor.cpp
├── Professor.h
│
├── Livro.cpp
├── Livro.h
├── ExemplarLivro.cpp
├── ExemplarLivro.h
├── Autor.cpp
├── Autor.h
├── Editora.cpp
├── Editora.h
├── Endereco.cpp
├── Endereco.h
│
├── Emprestimo.cpp
├── Emprestimo.h
├── ItemEmprestimo.cpp
├── ItemEmprestimo.h
│
├── Reserva.cpp
├── Reserva.h
├── Data.cpp
├── Data.h
│
├── GerenciadorDeEmprestimo.cpp
├── GerenciadorDeEmprestimo.h
├── GerenciadorLivros.cpp
├── GerenciadorLivros.h
├── GerenciadorReservas.cpp
├── GerenciadorReservas.h
│
├── Repositorio.h
├── ExcecoesBiblioteca.h
├── StatusEmprestimo.cpp
├── StatusEmprestimo.h
├── StatusUsuario.cpp
├── StatusUsuario.h
│
└── README.md
```

## Technologies

* **C++**
* **C++ Standard Library**
* **STL (`std::vector`)**
* Object-Oriented Programming
* Templates
* Exception Handling

## Application Menu

When the program starts, the following menu is displayed:

```text
=================================
    SISTEMA DE GESTAO BIBLIOTECA
=================================
1. Cadastrar Usuario
2. Cadastrar Livro
3. Registrar Emprestimo
4. Devolver Livro
5. Criar Reserva
6. Listar Emprestimos
7. Listar Reservas
8. Remover Livro
0. Sair do Sistema
```

## Purpose

The main goal of this project was to practice the design and implementation of a larger C++ application using Object-Oriented Programming principles.

The project focuses on organizing responsibilities between classes, modeling relationships between objects, applying inheritance and polymorphism, implementing reusable generic structures, and enforcing library business rules through exception handling.

## Academic Project

This project was developed as part of an **Object-Oriented Programming course**.

It represents the final version of a multi-stage academic project focused on applying C++ OOP concepts to a practical library management scenario.

## Authors

Developed as a group academic project by:

* Kelechi Kehinde Igbojionu
* Rafael C.
* Carlos C.

## License

This project was created for educational purposes.

