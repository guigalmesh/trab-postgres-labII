#include <stdio.h>

#include "alunos.h"
#include "disciplina.h"
#include "professor.h"
#include "turma.h"
#include "alunoturma.h"

void converter_int_to_str(int inteiro, char *destino) {
   snprintf(destino, 16, "%d", inteiro);
}

void excluirTudo(){
   excluirAlunoTurma();
   excluirTurmas();
   excluirAlunos();
   excluirProfessores();
   excluirDisciplinas();
}