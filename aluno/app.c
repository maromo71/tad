#include <stdio.h>
#include <stdlib.h>
#include "aluno.h"

int exibir_menu() {
    int opcao;
    printf("\n========= SISTEMA DE GESTAO DE ALUNOS =========\n");
    printf("1. Cadastrar Aluno\n");
    printf("2. Alterar Dados de Aluno\n");
    printf("3. Procurar Aluno (por Matrícula)\n");
    printf("4. Exibir Dados de um Aluno\n");
    printf("5. Exibir Lista de Alunos\n");
    printf("6. Sair\n");
    printf("=================================================\n");
    printf("Escolha uma opcaoo: ");
    scanf("%d", &opcao);
    fflush(stdin);
    return opcao;
}

void pausar_sistema() {
    printf("\nPressione Enter para continuar...");
    getchar(); // Espera por qualquer caractere (neste caso, o Enter)
}

void executar_alterar_aluno(Turma* turma) {
    printf("\n--- Alterar Dados ---\n");
    printf("Digite a matricula do aluno a alterar: ");
    int matricula;
    scanf("%d", &matricula);
    fflush(stdin);

    Aluno* aluno_encontrado = buscar_aluno(turma, matricula);

    if (aluno_encontrado != NULL) {
        alterar_dados_aluno(aluno_encontrado);
    } else {
        printf("Erro: Aluno com matricula %d nao encontrado.\n", matricula);
    }
}

void executar_procurar_aluno(Turma* turma) {
    printf("\n--- Procurar Aluno ---\n");
    printf("Digite a matricula do aluno a procurar: ");
    int matricula;
    scanf("%d", &matricula);
    fflush(stdin);

    Aluno* aluno_encontrado = buscar_aluno(turma, matricula);

    if (aluno_encontrado != NULL) {
        printf("Sucesso: Aluno '%s' (Mat: %d) encontrado!\n",
               aluno_encontrado->nome, aluno_encontrado->matricula);
    } else {
        printf("Erro: Aluno com matricula %d nao encontrado.\n", matricula);
    }
}

void executar_exibir_aluno(Turma* turma) {
    printf("\n--- Exibir Aluno ---\n");
    printf("Digite a matricula do aluno a exibir: ");
    int matricula;
    scanf("%d", &matricula);
    fflush(stdin);

    Aluno* aluno_encontrado = buscar_aluno(turma, matricula);

    if (aluno_encontrado != NULL) {
        exibir_aluno(aluno_encontrado);
    } else {
        printf("Erro: Aluno com matricula %d nao encontrado.\n", matricula);
    }
}

int main() {
    // Inicializa a TAD
    Turma* minha_turma = criar_turma();
    if (minha_turma == NULL) {
        printf("Falha critica ao inicializar o sistema. Encerrando.\n");
        return 1;
    }

    int rodando = 1;

    // Loop principal do menu
    while (rodando) {
        int opcao = exibir_menu();

        switch (opcao) {
            case 1: // Cadastrar
                cadastrar_aluno(minha_turma);
                pausar_sistema();
                break;

            case 2: // Alterar
                executar_alterar_aluno(minha_turma);
                pausar_sistema();
                break;

            case 3: // Procurar
                executar_procurar_aluno(minha_turma);
                pausar_sistema();
                break;

            case 4: // Exibir Aluno
                executar_exibir_aluno(minha_turma);
                pausar_sistema();
                break;

            case 5: // Exibir Lista
                exibir_lista_alunos(minha_turma);
                pausar_sistema();
                break;

            case 6: // Sair
                rodando = 0; // Termina o loop
                printf("Encerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida! Por favor, escolha um numero de 1 a 6.\n");
                pausar_sistema();
                break;
        }
    }

    // Libera toda a memória alocada antes de sair
    liberar_turma(minha_turma);

    printf("Sistema encerrado. Ate logo!\n");
    return 0;
}

