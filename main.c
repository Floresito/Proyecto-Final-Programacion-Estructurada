#include <stdio.h>
#include <sys/stat.h>
#include <errno.h>
/*
#include <direct.h> //_mkdir
#include <io.h> //_acces
*/
#include "funciones_utiles.h"
void menu_principal();
int regresar_menu=0;
int login();
int login_append();


int total_emp();
int total_proy();
int total_empleados=0;
int total_proyectos=0;
int crear_carpetas();
int main(void) {
  crear_carpetas();
  FILE *file;
  file=fopen("empleados.bin","ab");fclose(file);
  file=fopen("proyectos.bin","ab");fclose(file);
  file=fopen("nominas.bin","ab");fclose(file);
  total_empleados=total_emp();
  total_proyectos=total_proy();

  /*
  Solo se usa la primera vez para insetar el usuario mas pelon
  login_append();
  */
  //login();
  //quite la contraseña por mientras para no tener que ingresarla cada rato
  menu_principal();

  return 0;
}

int total_emp(){
  FILE *file;
  EMPLEADO empleado;
  int total=0;
  if((file=fopen("empleados.bin","rb")) == NULL)  {
    printf("error al abrir el archivo: total_emp\n");
    return 0;
  }
  while(fread(&empleado, sizeof(EMPLEADO), 1, file)){
    total++;
  }
  fclose(file);
  return total;
}

int total_proy(){
  FILE *file;
  PROYECTO proyecto;
  int total=0;
  if((file=fopen("proyectos.bin","rb")) == NULL)  {
    printf("error al abrir el archivo: total_proy\n");
    return 0;
  }
  while(fread(&proyecto, sizeof(PROYECTO), 1, file)==1){
    total++;
  }
  fclose(file);
  return total;
}

int crear_carpetas(){
  const char *carpeta_Nominas = "Nominas";
  const char *carpeta_Proyectos = "Proyectos";
  if (mkdir(carpeta_Nominas, 0755) != 0) {
    if (errno != EEXIST) {
      perror("Error creando la carpeta 'Nominas'");
    }
  }
  // Crear carpeta 'Proyectos'
  if (mkdir(carpeta_Proyectos, 0755) != 0) {
    if (errno != EEXIST) {
      perror("Error creando la carpeta 'Proyectos'");
    }
  }
  return 0;
}


