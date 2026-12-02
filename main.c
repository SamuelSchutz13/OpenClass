
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_ALUNOS 500
#define MAX_SALAS 50
#define TAM_NOME 100

#ifdef _WIN32
#define LIMPAR "cls"
#else
#define LIMPAR "clear"
#endif

typedef struct {
    int numero;
    char nome[TAM_NOME];
    int capacidade;
    int ocupacao;
} Sala;

typedef struct {
    int matricula;
    char nome[TAM_NOME];
    int sala;
} Aluno;

char escola[TAM_NOME] = "Escola nao cadastrada";

Sala salas[MAX_SALAS];
Aluno alunos[MAX_ALUNOS];

int totalSalas = 0;
int totalAlunos = 0;
int ensalamentoGerado = 0;

void limparTela() {
    system(LIMPAR);
}

void linha() {
    printf("+--------------------------------------------------+\n");
}

void pausar() {
    printf("\nPressione ENTER para continuar...");
    getchar();
}

void cabecalho(char titulo[]) {
    limparTela();

    linha();
    printf("|          SISTEMA DE GESTAO ESCOLAR               |\n");
    linha();

    printf("| Escola: %-40.40s |\n", escola);
    linha();

    printf("| %-48.48s |\n", titulo);
    linha();
}

void mensagem(char texto[]) {
    printf("\n[!] %s\n", texto);
}

void sucesso(char texto[]) {
    printf("\n[OK] %s\n", texto);
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int lerInteiro(char mensagemTexto[]) {
    int valor;

    printf("%s", mensagemTexto);

    if(scanf("%d", &valor) != 1) {
        limparBuffer();
        return -1;
    }

    limparBuffer();
    return valor;
}

void lerTexto(char texto[], int tamanho, char mensagemTexto[]) {
    printf("%s", mensagemTexto);

    if(fgets(texto, tamanho, stdin)) {
        texto[strcspn(texto, "\n")] = '\0';
    }
}

void cadastrarEscola() {
    cabecalho("DADOS DA INSTITUICAO");

    lerTexto(escola, TAM_NOME, "\nNome da escola: ");

    if(strlen(escola) == 0) {
        strcpy(escola, "Escola nao cadastrada");
        mensagem("Nome invalido!");
    } else {
        sucesso("Instituicao atualizada!");
    }

    pausar();
}

void cadastrarSala() {
    cabecalho("CADASTRAR NOVA SALA");

    if(totalSalas >= MAX_SALAS) {
        mensagem("Limite de salas atingido!");
        pausar();
        return;
    }

    Sala s;

    s.numero = totalSalas + 1;

    lerTexto(s.nome, TAM_NOME, "\nNome da sala: ");

    if(strlen(s.nome) == 0) {
        mensagem("Nome invalido!");
        pausar();
        return;
    }

    s.capacidade = lerInteiro("Capacidade maxima: ");

    if(s.capacidade <= 0) {
        mensagem("Capacidade invalida!");
        pausar();
        return;
    }

    s.ocupacao = 0;

    salas[totalSalas] = s;
    totalSalas++;

    ensalamentoGerado = 0;

    sucesso("Sala cadastrada com sucesso!");
    printf("\nNumero de identificacao: %d\n", s.numero);

    pausar();
}

void listarSalas() {
    cabecalho("SALAS CADASTRADAS");

    if(totalSalas == 0) {
        mensagem("Nenhuma sala cadastrada.");
    } else {
        printf("\n%-8s %-25s %-10s %-10s\n",
               "NUMERO", "NOME", "CAPACIDADE", "OCUPACAO");

        linha();

        for(int i = 0; i < totalSalas; i++) {
            printf("%-8d %-25.25s %-10d %-10d\n",
                   salas[i].numero,
                   salas[i].nome,
                   salas[i].capacidade,
                   salas[i].ocupacao);
        }
    }

    pausar();
}

void consultarSala() {
    cabecalho("CONSULTAR SALA");

    if(totalSalas == 0) {
        mensagem("Nenhuma sala cadastrada.");
        pausar();
        return;
    }

    int numero = lerInteiro("\nNumero da sala: ");

    if(numero < 1 || numero > totalSalas) {
        mensagem("Sala nao encontrada!");
        pausar();
        return;
    }

    Sala s = salas[numero - 1];

    printf("\nSALA: %s\n", s.nome);
    linha();

    printf("Capacidade: %d\n", s.capacidade);
    printf("Ocupacao: %d\n", s.ocupacao);
    printf("Vagas restantes: %d\n",
           s.capacidade - s.ocupacao);

    printf("\nALUNOS ALOCADOS:\n\n");

    if(!ensalamentoGerado) {
        mensagem("Ensalamento ainda nao gerado.");
    } else {
        for(int i = 0; i < totalAlunos; i++) {
            if(alunos[i].sala == numero - 1) {
                printf("%03d - %s\n",
                       alunos[i].matricula,
                       alunos[i].nome);
            }
        }
    }

    pausar();
}

void excluirSala() {
    cabecalho("EXCLUIR SALA");

    int numero = lerInteiro("\nNumero da sala: ");

    if(numero < 1 || numero > totalSalas) {
        mensagem("Sala nao encontrada!");
        pausar();
        return;
    }

    if(ensalamentoGerado &&
        salas[numero - 1].ocupacao > 0) {
        mensagem("A sala possui alunos alocados.");
        mensagem("Gere novamente o ensalamento antes de excluir.");
        pausar();
        return;
    }

    int confirma = lerInteiro("Confirmar exclusao? (1=Sim / 2=Nao): ");

    if(confirma != 1) {
        mensagem("Operacao cancelada.");
        pausar();
        return;
    }

    for(int i = numero - 1; i < totalSalas - 1; i++) {
        salas[i] = salas[i + 1];
        salas[i].numero = i + 1;
    }

    totalSalas--;
    ensalamentoGerado = 0;

    sucesso("Sala excluida!");

    pausar();
}

void cadastrarAluno() {
    cabecalho("CADASTRAR ALUNO");

    if(totalAlunos >= MAX_ALUNOS) {
        mensagem("Limite de alunos atingido!");
        pausar();
        return;
    }

    Aluno a;

    a.matricula = totalAlunos + 1;
    a.sala = -1;

    lerTexto(a.nome, TAM_NOME, "\nNome completo: ");

    if(strlen(a.nome) == 0) {
        mensagem("Nome invalido!");
        pausar();
        return;
    }

    alunos[totalAlunos] = a;
    totalAlunos++;

    ensalamentoGerado = 0;

    sucesso("Aluno cadastrado!");

    printf("\nMatricula: %03d\n", a.matricula);

    pausar();
}

void listarAlunos() {
    cabecalho("ALUNOS CADASTRADOS");

    if(totalAlunos == 0) {
        mensagem("Nenhum aluno cadastrado.");
    } else {
        printf("\n%-12s %-30s %-15s\n",
               "MATRICULA", "NOME", "SALA");

        linha();

        for(int i = 0; i < totalAlunos; i++) {
            printf("%-12d %-30.30s ",
                   alunos[i].matricula,
                   alunos[i].nome);

            if(ensalamentoGerado && alunos[i].sala >= 0) {
                printf("%-15s\n", salas[alunos[i].sala].nome);
            } else {
                printf("%-15s\n", "Nao definida");
            }
        }
    }

    pausar();
}

void buscarAluno() {
    cabecalho("CONSULTAR ALUNO");

    int matricula = lerInteiro("\nDigite a matricula: ");

    int encontrado = 0;

    for(int i = 0; i < totalAlunos; i++) {
        if(alunos[i].matricula == matricula) {
            printf("\nMatricula: %d\n", alunos[i].matricula);
            printf("Nome: %s\n", alunos[i].nome);

            if(ensalamentoGerado && alunos[i].sala >= 0) {
                printf("Sala: %s\n", salas[alunos[i].sala].nome);
            } else {
                printf("Sala: Nao definida\n");
            }

            encontrado = 1;
            break;
        }
    }

    if(!encontrado) {
        mensagem("Aluno nao encontrado!");
    }

    pausar();
}

void editarAluno() {
    cabecalho("EDITAR ALUNO");

    int matricula = lerInteiro("\nMatricula do aluno: ");

    for(int i = 0; i < totalAlunos; i++) {
        if(alunos[i].matricula == matricula) {
            printf("\nNome atual: %s\n", alunos[i].nome);

            lerTexto(alunos[i].nome, TAM_NOME,
                     "Novo nome: ");

            if(strlen(alunos[i].nome) == 0) {
                mensagem("Nome invalido!");
                pausar();
                return;
            }

            ensalamentoGerado = 0;

            sucesso("Cadastro atualizado!");

            pausar();
            return;
        }
    }

    mensagem("Aluno nao encontrado!");
    pausar();
}

void excluirAluno() {
    cabecalho("EXCLUIR ALUNO");

    int matricula = lerInteiro("\nMatricula: ");

    for(int i = 0; i < totalAlunos; i++) {
        if(alunos[i].matricula == matricula) {
            int confirma = lerInteiro(
                "Confirmar exclusao? (1=Sim / 2=Nao): "
            );

            if(confirma != 1) {
                mensagem("Operacao cancelada.");
                pausar();
                return;
            }

            for(int j = i; j < totalAlunos - 1; j++) {
                alunos[j] = alunos[j + 1];
            }

            totalAlunos--;

            for(int j = 0; j < totalAlunos; j++) {
                alunos[j].matricula = j + 1;
            }

            ensalamentoGerado = 0;

            sucesso("Aluno excluido!");

            pausar();
            return;
        }
    }

    mensagem("Aluno nao encontrado!");
    pausar();
}


void gerarEnsalamento() {
    cabecalho("GERACAO DE ENSALAMENTO");

    if(totalSalas == 0 || totalAlunos == 0) {
        mensagem("Cadastre salas e alunos primeiro!");
        pausar();
        return;
    }

    int capacidadeTotal = 0;

    for(int i = 0; i < totalSalas; i++) {
        capacidadeTotal += salas[i].capacidade;
    }

    printf("\nAlunos cadastrados: %d\n", totalAlunos);
    printf("Salas disponiveis: %d\n", totalSalas);
    printf("Capacidade total: %d\n", capacidadeTotal);

    if(totalAlunos > capacidadeTotal) {
        mensagem("Capacidade insuficiente!");
        pausar();
        return;
    }

    int confirma = lerInteiro(
        "\nDeseja gerar o ensalamento? (1=Sim / 2=Nao): "
    );

    if(confirma != 1) {
        mensagem("Operacao cancelada.");
        pausar();
        return;
    }

    for (int i = 0; i < totalSalas; i++) {
        salas[i].ocupacao = 0;
    }

    int salaAtual = 0;

    for (int i = 0; i < totalAlunos; i++) {

        while(salaAtual < totalSalas &&
               salas[salaAtual].ocupacao >= salas[salaAtual].capacidade) {
            salaAtual++;
        }

        if(salaAtual < totalSalas) {
            alunos[i].sala = salaAtual;
            salas[salaAtual].ocupacao++;
        }
    }

    ensalamentoGerado = 1;

    cabecalho("RESULTADO DO ENSALAMENTO");

    printf("\nDistribuicao realizada com sucesso!\n\n");

    int utilizadas = 0;
    int vagas = 0;

    for(int i = 0; i < totalSalas; i++) {
        if(salas[i].ocupacao > 0) {
            utilizadas++;
        }

        vagas += salas[i].capacidade - salas[i].ocupacao;

        printf("Sala %-3d | %-20.20s | %d/%d alunos\n",
               salas[i].numero,
               salas[i].nome,
               salas[i].ocupacao,
               salas[i].capacidade);
    }

    linha();

    printf("Alunos distribuidos: %d\n", totalAlunos);
    printf("Salas utilizadas: %d\n", utilizadas);
    printf("Vagas restantes: %d\n", vagas);

    pausar();
}

void relatorioGeral() {
    cabecalho("RELATORIO GERAL");

    printf("\nInstituicao: %s\n", escola);
    printf("Total de salas: %d\n", totalSalas);
    printf("Total de alunos: %d\n", totalAlunos);

    if (!ensalamentoGerado) {
        mensagem("Ensalamento ainda nao foi gerado.");
        pausar();
        return;
    }

    int capacidadeTotal = 0;
    int ocupacaoTotal = 0;

    printf("\nDISTRIBUICAO DAS SALAS\n\n");

    for (int i = 0; i < totalSalas; i++) {
        capacidadeTotal += salas[i].capacidade;
        ocupacaoTotal += salas[i].ocupacao;

        printf("Sala %02d - %-20.20s\n",
               salas[i].numero,
               salas[i].nome);

        printf("Ocupacao: %d/%d\n\n",
               salas[i].ocupacao,
               salas[i].capacidade);
    }

    linha();

    printf("Capacidade total: %d\n", capacidadeTotal);
    printf("Alunos alocados: %d\n", ocupacaoTotal);
    printf("Vagas restantes: %d\n",
           capacidadeTotal - ocupacaoTotal);

    pausar();
}

void menuSalas() {
    int opcao;

    do {
        cabecalho("GERENCIAMENTO DE SALAS");

        printf("\n[1] Cadastrar sala\n");
        printf("[2] Listar salas\n");
        printf("[3] Consultar sala\n");
        printf("[4] Excluir sala\n");
        printf("\n[0] Voltar ao menu principal\n");

        opcao = lerInteiro("\nEscolha: ");

        switch(opcao) {
            case 1: cadastrarSala(); break;
            case 2: listarSalas(); break;
            case 3: consultarSala(); break;
            case 4: excluirSala(); break;
            case 0: break;
            default:
                mensagem("Opcao invalida!");
                pausar();
        }

    } while(opcao != 0);
}

void menuAlunos() {
    int opcao;

    do {
        cabecalho("GERENCIAMENTO DE ALUNOS");

        printf("\n[1] Cadastrar aluno\n");
        printf("[2] Listar alunos\n");
        printf("[3] Buscar aluno\n");
        printf("[4] Editar aluno\n");
        printf("[5] Excluir aluno\n");
        printf("\n[0] Voltar ao menu principal\n");

        opcao = lerInteiro("\nEscolha: ");

        switch(opcao) {
            case 1: cadastrarAluno(); break;
            case 2: listarAlunos(); break;
            case 3: buscarAluno(); break;
            case 4: editarAluno(); break;
            case 5: excluirAluno(); break;
            case 0: break;
            default:
                mensagem("Opcao invalida!");
                pausar();
        }

    } while(opcao != 0);
}

void menuPrincipal() {
    int opcao;

    do {
        cabecalho("PAINEL PRINCIPAL");

        printf("\n");
        printf("  INSTITUICAO\n");
        printf("  [1] Cadastrar / alterar escola\n");

        printf("\n  CADASTROS\n");
        printf("  [2] Gerenciar salas\n");
        printf("  [3] Gerenciar alunos\n");

        printf("\n  ENSALAMENTO\n");
        printf("  [4] Gerar ensalamento automatico\n");
        printf("  [5] Consultar distribuicao\n");

        printf("\n  RELATORIOS\n");
        printf("  [6] Relatorio geral\n");

        printf("\n  SISTEMA\n");
        printf("  [0] Encerrar sistema\n");

        linha();

        printf("  Salas cadastradas: %d\n", totalSalas);
        printf("  Alunos cadastrados: %d\n", totalAlunos);

        printf("  Situacao: %s\n",
               ensalamentoGerado ?
               "Ensalamento gerado" :
               "Aguardando ensalamento");

        linha();
        opcao = lerInteiro("\nDigite uma opcao: ");

        switch (opcao) {
            case 1:
                cadastrarEscola();
                break;
            case 2:
                menuSalas();
                break;
            case 3:
                menuAlunos();
                break;
            case 4:
                gerarEnsalamento();
                break;
            case 5:
                listarSalas();
                break;
            case 6:
                relatorioGeral();
                break;
            case 0:
                cabecalho("ENCERRAMENTO");
                sucesso("Sistema encerrado");
                break;
            default:
                mensagem("Opcao inexistente");
                pausar();
        }

    } while(opcao != 0);
}

int main() {
    setlocale(LC_ALL, "");

    menuPrincipal();

    return 0;
}
