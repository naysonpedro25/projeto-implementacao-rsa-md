#include <stdio.h>
#include <string.h>


typedef unsigned long long int uInt;
typedef long long int Int;


uInt expMod(uInt base, uInt exp, uInt mod) {
    base %= mod;
    uInt res = 1;
    while (exp > 0) {
        if (exp & 1) res = (base * res) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

uInt invMod(uInt a, uInt m) {
    Int x1 = 1, y1 = 0;
    Int x2 = 0, y2 = 1;
    uInt a1 = a, m1 = m;

    while (m1) {
        Int q = a1 / m1;
        Int r = a1 % m1;

        Int x3 = x1 - q * x2;
        Int y3 = y1 - q * y2;

        a1 = m1;
        m1 = r;
        x1 = x2;
        y1 = y2;
        x2 = x3;
        y2 = y3;
    }
    while (x1 < 0)
        x1 += m;

    return x1 % m;
}

uInt mdc(uInt a, uInt b) {
    while (b) {
        uInt r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int ehPrimo(uInt n) {
    if (n < 2) return 0;
    for (uInt i = 2; i * i <= n; i++)
        if (n % i == 0)
            return 0;
    return 1;
}


char intParaLetra(uInt v) {
    if (v == 28) return ' ';
    if (v >= 2 && v <= 27) return (v + 'A' - 2);
    return '?';
}


int letraParaInt(char c) {
    if (c == ' ') return 28;
    return (c - 'A' + 2);
}


void gerarChavePublica() {
    uInt p, q, e;

    printf("Digite p: ");
    scanf("%llu", &p);
    while (!ehPrimo(p)) {
        printf("O valor de p nao e um primo");
        scanf("%llu", &p);
    }

    printf("Digite q: ");
    scanf("%llu", &q);
    while (!ehPrimo(q)) {
        printf("O valor de q nao e um primo");
        scanf("%llu", &q);
    }

    printf("Digite e: ");
    scanf("%llu", &e);

    const Int phi = (p - 1) * (q - 1);
    while (mdc(e, phi) != 1) {
        printf("O valor de e e phi nao sao coprimos\n");
        scanf("%llu", &e);
    }

    const Int n = p * q;
    // n,e -> pbk
    FILE *f = fopen("./chave-publica.txt", "w");
    if (!f) {
        perror("Erro ao gravar a chave no arquivo");
    }

    fprintf(f, "%llu %llu", n, e);
    fclose(f);

    printf("%llu %llu", n, e);
}

void criptografar() {
    uInt n, e;

    char txt[256];
    printf("Digite o texto: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    fgets(txt, 256, stdin);
    txt[strcspn(txt, "\n")] = 0;

    printf("Digite n: ");
    scanf("%llu", &n);

    printf("Digite e: ");
    scanf("%llu", &e);

    FILE *f = fopen("mensagem-criptografada.txt", "w");
    if (!f) perror("Erro ao gravar no arquvio");

    for (int i = 0; txt[i] != 0; i++) {
        if (txt[i] >= 'a' && txt[i] <= 'z') txt[i] -= 32;
        int v = letraParaInt(txt[i]);
        uInt cifra = expMod(v, e, n);

        printf("%llu ", cifra);

        fprintf(f, "%llu ", cifra);
    }
    fclose(f);
}

void descriptografar() {
    uInt p, q, e;

    printf("Digite p: ");
    scanf("%llu", &p);
    while (!ehPrimo(p)) {
        printf("O valor de p nao e um primo");
        scanf("%llu", &p);
    }

    printf("Digite q: ");
    scanf("%llu", &q);
    while (!ehPrimo(q)) {
        printf("O valor de q nao e um primo");
        scanf("%llu", &q);
    }

    printf("Digite e: ");
    scanf("%llu", &e);

    const uInt phi = (p - 1) * (q - 1);
    while (mdc(e, phi) != 1) {
        printf("O valor de e e phi nao sao coprimos");
        scanf("%llu", &e);
    }

    uInt n = p * q;

    uInt d = invMod(e, phi);
    // n,d -> prk

    FILE *f = fopen("mensagem-criptografada.txt", "r");

    char buf[128];
    while (fscanf(f, "%127s", buf) == 1) {
        uInt num = 0;
        for (int i = 0; buf[i] != '\0'; i++) {
            num = num * 10 + (buf[i] - '0');
        }
        uInt cifra = expMod(num, d, n);
        char c = intParaLetra(cifra);
        putchar(c);
    }
    fclose(f);
}

int main(void) {
    int es;
    printf("Escolha uma ação:\n[1] - Gerar chave pública\n[2] - Criptografar uma mensagem\n[3] - Descriptografar uma mensagem\n");
    scanf("%d", &es);
    switch (es) {
        case 1: gerarChavePublica();
            break;
        case 2: criptografar();
            break;
        default: descriptografar();
    }
    return 0;
}
