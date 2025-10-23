#include <stdio.h>
#include <string.h>
typedef struct login {
  int usuario;
  char contrasena[10];
  int estado;
} USUARIO;

int login_append() {

  FILE *usr;
  USUARIO user;
  // hay que borrar el contenido del archivo antes de crearlo, sino la
  // contraseña no cambia creo que falta lo de crear mas usuarios
  remove("usuarios.data");
  usr = fopen("usuarios.data", "ab");
  if (usr == NULL) {
    printf("Error al abrir el archivo");
  }

  user.usuario = 12345;
  strcpy(user.contrasena, "root123");
  user.estado = 1;

  fwrite(&user, sizeof(USUARIO), 1, usr);

  user.usuario = 54321;
  strcpy(user.contrasena, "123root");
  user.estado = 1; // activo

  fwrite(&user, sizeof(USUARIO), 1, usr);

  user.usuario = 123;
  strcpy(user.contrasena, "123");
  user.estado = 1;

  fwrite(&user, sizeof(USUARIO), 1, usr);

  return 0;
}