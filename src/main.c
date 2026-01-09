#include <stdio.h>
#include <stdlib.h>

#include "dados.h"
#include "helper.h"
#include "alunos.h"
#include "disciplina.h"
#include "professor.h"
#include "turma.h"
#include "alunoturma.h"
#include "lista.h"

int main(){

    excluirTudo();

    printf("Criando alunos...\n");
    Aluno* a1 = criarAluno(202510111, "joao", "11111111111");
    Aluno* a2 = criarAluno(202520222, "maria", "22222222222");
    Aluno* a3 = criarAluno(202530333, "felipe", "33333333333");

    printf("Inserindo alunos no banco de dados...\n");
    inserirAluno(a1);
    inserirAluno(a2);
    inserirAluno(a3);

    printf("Listando todos os alunos: \n");
    imprimeAlunos(buscarAlunos());

    printf("Criando disciplinas...\n");
    Disciplina* d1 = criarDisciplina("VAPO1010", "Fundamentos em Bar");
    Disciplina* d2 = criarDisciplina("LEPO1011", "Teoria Geral do Rock");

    printf("Inserindo disciplinas no banco de dados...\n");
    inserirDisciplina(d1);
    inserirDisciplina(d2);

    printf("Listando todas as disciplinas...\n");
    imprimeDisciplinas(buscarDisciplinas());


    printf("Criando professores...\n");
    Professor* p1 = criarProfessor(123, "Pitthan");
    Professor* p2 = criarProfessor(456, "Piveta");
    Professor* p3 = criarProfessor(789, "Jorge");

    printf("Inserindo professores no banco de dados...\n");
    inserirProfessor(p1);
    inserirProfessor(p2);
    inserirProfessor(p3);

    printf("Listando todos os professores...\n");
    imprimeProfessores(buscarProfessores());

    printf("Criando turmas...\n");
    Turma* t1 = criarTurma(1, d2, p2);
    Turma* t2 = criarTurma(2, d1, p3);

    printf("Inserindo turmas no banco de dados...\n");
    inserirTurma(t1);
    inserirTurma(t2);

    printf("Inserindo alunos nas turmas...\n");
    AlunoTurma* at1 = criarAlunoTurma(a1, t1);
    AlunoTurma* at2 = criarAlunoTurma(a2, t1);
    AlunoTurma* at3 = criarAlunoTurma(a3, t1);
    AlunoTurma* at4 = criarAlunoTurma(a1, t2);
    AlunoTurma* at5 = criarAlunoTurma(a2, t2);
    AlunoTurma* at6 = criarAlunoTurma(a3, t2);

    inserirAlunoTurma(at1);
    inserirAlunoTurma(at2);
    inserirAlunoTurma(at3);
    inserirAlunoTurma(at4);
    inserirAlunoTurma(at5);
    inserirAlunoTurma(at6);

    printf("Listando todas as turmas...\n");

    imprimeTurmas(buscarTurmas(), buscarAlunoTurma());

    return 0;
}