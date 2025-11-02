#include "aluno.h"
#include <stdio.h>
#include <stdlib.h>

Turma* criar_turma() {
    // Aloca memória para a estrutura principal da Turma
    Turma* turma = (Turma*) malloc(sizeof(Turma));
    if (turma == NULL) {
        perror("Erro ao alocar memoria para a turma");
        return NULL;
    }
    turma->total_alunos = 0; //Contador
    for (int i = 0; i < MAX_ALUNOS; i++) { //Nula as posicoes
        turma->alunos[i] = NULL;
    }
    return turma;
}

void liberar_turma(Turma* turma) {
    if (turma == NULL) {
        return;
    }
    for (int i = 0; i < turma->total_alunos; i++) {
        if (turma->alunos[i] != NULL) {
            free(turma->alunos[i]);
        }
    }
    free(turma);
}

Aluno* buscar_aluno(Turma* turma, int matricula) {
    if (turma == NULL) {
        return NULL;
    }
    for (int i = 0; i < turma->total_alunos; i++) {
        if (turma->alunos[i] > 0 && turma->alunos[i]->matricula == matricula) {
            return turma->alunos[i]; // Encontrou
        }
    }
    return NULL; // Não encontrou
}


void cadastrar_aluno(Turma* turma) {
    if (turma == NULL) {
        printf("Erro: A turma nao foi inicializada.\n");
        return;
    }
    // Verifica se a turma está cheia
    if (turma->total_alunos >= MAX_ALUNOS) {
        printf("Erro: Turma cheia! Nao eh possivel cadastrar mais alunos.\n");
        return;
    }
    // Aloca memória para o novo aluno
    Aluno* novo_aluno = (Aluno*) malloc(sizeof(Aluno));

    printf("\n--- Cadastro de Novo Aluno ---\n");
    // Lê a Matrícula e verifica se já existe
    int matricula_temp;
    while (1) {
        printf("Digite a matricula: ");
        scanf("%d", &matricula_temp);
        fflush(stdin);

        if (buscar_aluno(turma, matricula_temp) == NULL) {
            novo_aluno->matricula = matricula_temp;
            break; // Matrícula válida e única
        } else {
            printf("Erro: Matricula %d ja cadastrada. Tente outra.\n", matricula_temp);
        }
    }
    printf("Digite o nome: ");
    fflush(stdin);
    gets(novo_aluno->nome);

    printf("Digite o curso: ");
    fflush(stdin);
    gets(novo_aluno->curso);

    printf("Digite a idade: ");
    scanf("%d", &novo_aluno->idade);
    fflush(stdin);

    // Adiciona o novo aluno ao vetor de ponteiros
    turma->alunos[turma->total_alunos] = novo_aluno;
    turma->total_alunos++;
    printf("\nAluno '%s' cadastrado com sucesso!\n", novo_aluno->nome);
}

void alterar_dados_aluno(Aluno* aluno) {
    if (aluno == NULL) {
        printf("Erro: Aluno nulo.\n");
        return;
    }

    printf("\n--- Alterando Dados de: %s (Mat: %d) ---\n", aluno->nome, aluno->matricula);
    printf("(A matricula nao pode ser alterada)\n");

    printf("Digite o NOVO nome (Atual: %s): ", aluno->nome);
    fflush(stdin);
    gets(aluno->nome);

    printf("Digite o NOVO curso (Atual: %s): ", aluno->curso);
    fflush(stdin);
    gets(aluno->curso);

    printf("Digite a NOVA idade (Atual: %d): ", aluno->idade);
    scanf("%d", &aluno->idade);
    fflush(stdin);

    printf("\nDados alterados com sucesso!\n");
}

void exibir_aluno(const Aluno* aluno) {
    if (aluno == NULL) {
        printf("Aluno nao encontrado ou nulo.\n");
        return;
    }

    printf("----------------------------------\n");
    printf("Matricula: %d\n", aluno->matricula);
    printf("Nome     : %s\n", aluno->nome);
    printf("Curso    : %s\n", aluno->curso);
    printf("Idade    : %d\n", aluno->idade);
    printf("----------------------------------\n");
}

void exibir_lista_alunos(const Turma* turma) {
    if (turma == NULL || turma->total_alunos == 0) {
        printf("\nNenhum aluno cadastrado na turma.\n");
        return;
    }
    printf("\n\n--- Lista de Alunos Cadastrados (%d) ---\n", turma->total_alunos);

    for (int i = 0; i < turma->total_alunos; i++) {
        // Chamamos a função exibir_aluno para cada um
        exibir_aluno(turma->alunos[i]);
    }
}

