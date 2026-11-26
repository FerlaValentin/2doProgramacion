
struct Calculo{
    int num1;
    int num2;
    char operacion; // '+', '-', '*', '/'
    int res;
};

struct Usuario{
    int id_player;
    char nombre[50];
    int edad;
    int vida;
};

struct Latencia{
    long long t_cli_envio_ms; // t0 --> Si es <>0 es la latencia del cliente.
};

struct PKT{
    int tipo; //1 Calculo - 2 Usuario - 3 Latencia
    union{
        struct Calculo Calculo;
        struct Usuario Usuario;
        struct Latencia Latencia;
    };
};