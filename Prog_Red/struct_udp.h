struct conn{
  int id;
};

struct data{
  int cliente;
  char buffer[1024];
};

struct packet{
  int tipo;
  union{struct conn conn; struct data data;};
};