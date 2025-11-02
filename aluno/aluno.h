#ifndef ALUNO_H
#define ALUNO_H

typedef struct {
    int matricula;
    char nome[100];
    char curso[50];
    int idade;
} Aluno;

// Define um tamanho máximo para nosso vetor
#define MAX_ALUNOS 100

// Typedef para a estrutura que gerencia o vetor de ponteiros para Aluno
// Esta é a nossa TAD "Turma" ou "ListaDeAlunos"
typedef struct {
    Aluno* alunos[MAX_ALUNOS]; // Vetor de ponteiros para Aluno
    int total_alunos;         // Contador de quantos alunos estão cadastrados
} Turma;

/**
 * @brief Cria e inicializa uma nova estrutura Turma.
 * @return Ponteiro para a Turma alocada, ou NULL se falhar.
 */
Turma* criar_turma();

void liberar_turma(Turma* turma);

void cadastrar_aluno(Turma* turma);

Aluno* buscar_aluno(Turma* turma, int matricula);

void alterar_dados_aluno(Aluno* aluno);

void exibir_aluno(const Aluno* aluno);

void exibir_lista_alunos(const Turma* turma);

#endif //ALUNO_H
