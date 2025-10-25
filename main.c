#include <stdio.h>
#include <string.h>

#define Int __uint128_t

Int mod_exp(Int b, Int exp, Int mod) {
    b = b % mod;
    Int res = 1;
    while (exp > 0) {
        if (exp & 1)
            res = (b * res) % mod;
        b = (b * b) % mod;
        exp >>= 1;
    }
    return res;

}

Int invMod(Int a, Int b) {
    Int x1 = 1, y1 = 0;
    Int x2 = 0, y2 = 1;
    Int a1 = a, b1 = b;

    while (b1) {
        Int q = a1 / b1;
        Int r = a1 % b1;

        Int x3 = x1 - q * x2;
        Int y3 = y1 - q * y2;


        a1 = b1;
        b1 = r;
        x1 = x2;
        y1 = y2;
        x2 = x3;
        y2 = y3;
    }
    while ((long long)x1 < 0)
        x1 += b;

    return x1 % b;
}

Int mdc(Int a, Int b) {
    while (b) {
        Int t = a;
        a = b;
        b = a % t;
    }
    return a;

}


int ehPrimo(Int n) {
    if (n < 2) return 0;
    for (Int i = 2; i * i <= n; i++)
        if (n % i == 0)
            return 0;
    return 1;
}
char intParaLetra(int v) {
    if (v == 28) return ' ';
    return (v + 'A' - 2);
}

int letraParaInt(int c) {
    if (c == ' ') return 28;
    return (c - 'A' + 2);
}

void printInt(Int x) {
    if (x == 0) {
        putchar('0');
        return;
    }

    char buf[64];
    int i = 0;
    while (x > 0) {
        buf[i++] = '0' + (x % 10);
        x /= 10;
    }
    while (i--)
        putchar(buf[i]);

}

Int lerInt() {
    char buf[128];
    scanf("%127s", buf);
    Int v = 0;
    for (int i = 0; buf[i]; i++)
        v = v * 10 + (buf[i] - '0');
    return v;
}


void gerarChavePublica() {
    Int p, q, e;

    do {
        printf("Digite p: ");
        p = lerInt();
    } while (!ehPrimo(p));

    do {
        printf("Digite q: ");
        q = lerInt();
    } while (!ehPrimo(q));

    printf("Digite e: ");
    e = lerInt();

    Int phi = (p - 1) * (q - 1);
    while (mdc(e, phi) != 1) {
        printf("e e phi nao sao coprimos");
        e = lerInt();
    }

    Int n = p * q;

    FILE* f = fopen("./chave-publica.txt", "w");
    if (!f) {
        perror("Erro ao criar chave publica");
    }
    char bufN[64], bufE[64];
    sprintf(bufN, "%llu", (unsigned long long)(n % ((Int)1 << 64)));
    sprintf(bufE, "%llu", (unsigned long long)(e % ((Int)1 << 64)));
    fprintf(f, "%s %s", bufN, bufE);
    fclose(f);
    printInt(n);
    printf(" ");
    printInt(e);


}

void criptografar() {
    Int n, e;
    char txt[256];
    printf("Digite o texto: ");
    fgets(txt, 256, stdin);
    txt[strcspn(txt, "\n")] = 0;

    printf("Digite n: ");
    n = lerInt();

    printf("Digite e: ");
    e = lerInt();

    FILE* f = fopen("msg-criptografada.txt", "w");
    if (!f) perror("Erro ao criptografar");

    for (int i = 0; txt[i] != 0; i++) {
        if (txt[i] >= 'a' && txt[i] <= 'z') txt[i] -= 32;
        int v = letraParaInt(txt[i]);
        int cifra = mod_exp(v, e, n);

        char bufCifra[64];
        sprintf(bufCifra, "%llu", (unsigned long long)(cifra % ((Int)1 << 64)));
        printInt(cifra);
        printf(" ");

        fprintf(f, "%s ", bufCifra);
    }
    fclose(f);
}
void descriptografar() {
    Int p, q, e;

    do {
        printf("Digite p: ");
        p = lerInt();
    } while (!ehPrimo(p));

    do {
        printf("Digite q: ");
        q = lerInt();
    } while (!ehPrimo(q));

    printf("Digite e: ");
    e = lerInt();

    Int phi = (p - 1) * (q - 1);
    while (mdc(e, phi) != 1) {
        printf("e e phi nao sao coprimos");
        e = lerInt();
    }

    Int n = p * q;

    Int d = invMod(e, phi);

    FILE* f = fopen("msg-criptografada.txt", "r");

    char buf[128];
    while (fscanf(f, "%127s", buf) == 1) {
        Int num = 0;
        for (int i = 0; buf[i] != 0; i++) {
            num = num * 10 + (buf[i] - '0');
        }
        Int decri = mod_exp(num, d, n);
        char c = intParaLetra(decri);
        putchar(c);
    }

}
int main() {

    int opt;
    scanf(" %d", &opt);
    getchar();
    if(opt == 1){
        gerarChavePublica();
    }else if(opt == 2){
        criptografar();
    }else {
        descriptografar();
    }
    return 0;
}