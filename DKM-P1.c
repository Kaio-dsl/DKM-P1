#include <stdio.h>
#include <math.h>    // Para pow, fabs, floor, round
#include <string.h>  // Para strcmp, strcpy
#include <stdlib.h>  // Para exit
#include <windows.h> // Para aparecer acentos no terminal do Windows


double ajustar_precisao(double valor, int n, const char* metodo) {
    if (valor == 0.0) {
        return 0.0;
    }

    //  1. Normalização para notação científica
    double mantissa = fabs(valor);
    int expoente = 0;
    while (mantissa >= 1.0) {
        mantissa /= 10.0;
        expoente++;
    }
    while (mantissa > 0 && mantissa < 0.1) {
        mantissa *= 10.0;
        expoente--;
    }

    //  2. Aplicação do método de ajuste
    double fator = pow(10, n);
    double mantissa_ajustada;

    if (strcmp(metodo, "truncamento") == 0) {
        mantissa_ajustada = floor(mantissa * fator) / fator;
    } else { // Assumimos arredondamento como o outro caso
        mantissa_ajustada = round(mantissa * fator) / fator;
    }

    // 3. Desnormalização
    double sinal = (valor < 0) ? -1.0 : 1.0;
    return sinal * mantissa_ajustada * pow(10, expoente);
}

int main() {
    // Configura o terminal para exibir caracteres com acentos corretamente
    SetConsoleOutputCP(CP_UTF8);

    // 1. Declaração e Entrada de Dados
    double x, y, x_aprox, y_aprox;
    double valor_exato, valor_aproximado;
    double erro_absoluto, erro_relativo;
    char operacao;
    int n;
    char metodo[20];
    int escolha_metodo; 

    printf("Calculadora de Precisão Limitada\n");
    printf("----------------------------------\n");

    printf("Digite o primeiro número (x): ");
    scanf("%lf", &x);

    printf("Digite o segundo número (y): ");
    scanf("%lf", &y);

    printf("Digite a operação aritmética (+, -, *, /): ");
    scanf(" %c", &operacao);

    printf("Digite o número de dígitos significativos (n): ");
    scanf("%d", &n);

    // --- BLOCO ALTERADO ---
    printf("Digite o método de ajuste (1 para truncamento, 2 para arredondamento): ");
    scanf("%d", &escolha_metodo);

    // Validação de entradas
    if (n <= 0) {
        printf("Erro: O número de dígitos significativos deve ser positivo.\n");
        return 1;
    }

    // Converte a escolha numérica para a string correspondente
    if (escolha_metodo == 1) {
        strcpy(metodo, "truncamento");
    } else if (escolha_metodo == 2) {
        strcpy(metodo, "arredondamento");
    } else {
        printf("Erro: Opção '%d' inválida. Use 1 ou 2.\n", escolha_metodo);
        return 1;
    }
    // --- FIM DO BLOCO ALTERADO ---


    // 2. Processamento

    // Passo A: Calcular o valor EXATO usando os inputs originais
    switch (operacao) {
        case '+': valor_exato = x + y; break;
        case '-': valor_exato = x - y; break;
        case '*': valor_exato = x * y; break;
        case '/':
            if (y == 0.0) { printf("Erro: Divisão exata por zero!\n"); return 1; }
            valor_exato = x / y; break;
        default: printf("Erro: Operação '%c' inválida!\n", operacao); return 1;
    }

    // Passo B: Ajustar a precisão dos NÚMEROS DE ENTRADA
    x_aprox = ajustar_precisao(x, n, metodo);
    y_aprox = ajustar_precisao(y, n, metodo);

    // Passo C: Calcular o valor APROXIMADO usando os números ajustados
    switch (operacao) {
        case '+': valor_aproximado = x_aprox + y_aprox; break;
        case '-': valor_aproximado = x_aprox - y_aprox; break;
        case '*': valor_aproximado = x_aprox * y_aprox; break;
        case '/':
            if (y_aprox == 0.0) { printf("Erro: Divisão aproximada por zero!\n"); return 1; }
            valor_aproximado = x_aprox / y_aprox; break;
    }

    // Passo D: Calcular os erros
    erro_absoluto = fabs(valor_exato - valor_aproximado);
    erro_relativo = 0.0;
    if (valor_aproximado != 0.0) {
        erro_relativo = erro_absoluto / fabs(valor_aproximado);
    }

    // 3. Exibição dos Resultados
    printf("\n--- Análise com o Simulador ---\n");
    printf("Entradas Originais:   x = %.15g, y = %.15g\n", x, y);
    printf("Método de Ajuste:     %s com %d dígitos significativos\n", metodo, n);
    printf("Entradas Aproximadas: x_aprox = %.15g, y_aprox = %.15g\n", x_aprox, y_aprox);
    printf("--------------------------------------------------\n");

    // Usando %e para notação científica, o que facilita a visualização
    printf("Valor Exato (x %c y):          %.6e\n", operacao, valor_exato);
    printf("Valor Aproximado (x_aprox %c y_aprox): %.6e\n", operacao, valor_aproximado);
    printf("--------------------------------------------------\n");
    printf("Erro Absoluto:        %.6e\n", erro_absoluto);
    printf("Erro Relativo:        %.6e (ou %.2f%%)\n", erro_relativo, erro_relativo * 100);
    printf("--------------------------------------------------\n");

    return 0;
}