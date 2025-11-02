public static final Scanner scanner = new Scanner(System.in);

public static File gerarChavePublica() {
    BigInteger p, q, e;
    do {
        IO.println("Digite p");
        p = new BigInteger(scanner.next());
    }
    while (!p.isProbablePrime(100));

    do {
        IO.println("Digite q");
        q = new BigInteger(scanner.next());
    }
    while (!q.isProbablePrime(100));

    IO.println("Digite e");
    e = new BigInteger(scanner.next());

    BigInteger phi = p.subtract(BigInteger.ONE).multiply(q.subtract(BigInteger.ONE));
    BigInteger mdcEPhi = e.gcd(phi);

    while (!e.isProbablePrime(100) && !mdcEPhi.equals(BigInteger.ONE)) {
        IO.println("Digite e");
        e = new BigInteger(scanner.next());
    }

    BigInteger n = p.multiply(q);
    File f = new File("./chave-publica.txt");

    try {
        f.createNewFile();
        FileWriter fw = new FileWriter(f, false);

        fw.write(n.toString() + " " + e.toString());
        fw.close();
    } catch (IOException err) {
        err.printStackTrace();

    }
    return f;

}

public static int letraParaInt(char c) {
    if (c == ' ') return 28;
    return c - 'A' + 2;

}

public static char intParaLetra(int v) {
    if (v == 28) return ' ';
    return (char) ((v + 'A' - 2));

}

public static File criptografar() {
    BigInteger n, e;
    IO.println("Digite um texto");
    String txt = scanner.nextLine();
    IO.println("Digite sua key");

    n = new BigInteger(scanner.next());
    e = new BigInteger(scanner.next());
    StringBuilder sb = new StringBuilder();

    txt = txt.toUpperCase();
    for (char c : txt.toCharArray()) {
        int ctoi = letraParaInt(c);
        BigInteger cpt = BigInteger.valueOf(ctoi).modPow(e, n);
        sb.append(cpt).append(" ");
    }

    File f = new File("./mensagem-criptografada.txt");

    try {
        f.createNewFile();
        FileWriter fw = new FileWriter(f, false);

        fw.write(sb.toString());
        fw.close();
    } catch (IOException err) {
        err.printStackTrace();

    }

    return f;

}

public static String decriptografar(File f) throws FileNotFoundException {
    BigInteger p, q, e;

    IO.println("Digite p");
    p = new BigInteger(scanner.next());

    IO.println("Digite q");
    q = new BigInteger(scanner.next());

    IO.println("Digite e");
    e = new BigInteger(scanner.next());

    BigInteger n = p.multiply(q);
    BigInteger phi = p.subtract(BigInteger.ONE).multiply(q.subtract(BigInteger.ONE));
    BigInteger mdcEPhi = e.gcd(phi);
    if (!mdcEPhi.equals(BigInteger.ONE)) {

    }

    BigInteger d = e.modInverse(phi);
    StringBuilder msg = new StringBuilder();

    FileReader fr = new FileReader(f); 
    try {
        String[] cifras = fr.readAllAsString().split(" ");
        for (String c : cifras) {
            BigInteger i = new BigInteger(c);
            char dec = intParaLetra(i.modPow(d, n).intValue());
            msg.append(dec);
        }
    } catch (IOException ex) {
        throw new RuntimeException(ex);
    }
    return msg.toString();
}

void main() {

    try {
        int v = scanner.nextInt();
        if(v == 1){

        }else if(v ==2){

        }else{

        }

//        gerarChavePublica();
//        criptografar();
        IO.println("cript: " + decriptografar(new File("./mensagem-criptografada.txt")));
    } catch (Exception e) {
        throw new RuntimeException(e);
    }
}

