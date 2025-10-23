#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "funciones_utiles.h"
#include <regex.h>
#include <stdbool.h>

bool email_valido(const char *email);
bool curp_valido(const char *curp);
void baja_empleado();
void ingreso_curp();
void ingreso_telefono();
void ingreso_perfil();
EMPLEADO empleado;
FECHA fecha;
int nacimiento;
 char email[256];

//-------------------DOCUMENTADO-------------------
void registro_empleado(){
  if(total_proyectos==0){
      printf("No hay proyectos registrados\n");
      return;
  }
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
  int band = 1;
  if((file_empleados = fopen("empleados.bin", "ab")) == NULL){
    printf("Error al abrir el archivo");
    return;
  }
  validar_clave(empleado.clave_proyecto,1);



  printf("Ingrese el nombre del empleado: ");
  ingreso_string(empleado.nombre,20,0,1);

  ingreso_curp();
  checar_corte();
  printf("-----------FECHA DE NACIMIENTO-----------\n");
  //validar fecha de nacimiento
  FECHA fecha_hoy;
  fecha_actual(&fecha_hoy);
  ingreso_fecha(&fecha,1);
  if((fecha_hoy.anio-fecha.anio)<18 ||
    ((fecha_hoy.anio-fecha.anio)==18 &&(fecha_hoy.mes<fecha.mes))||
    ((fecha_hoy.anio-fecha.anio)==18 &&(fecha_hoy.mes==fecha.mes)&&(fecha_hoy.dia<fecha.dia))){
    clear_screen();
    printf("ERROR: el empleado debe ser mayor de edad\n\n");
    regresar_menu=2;
    cerrar_archivos();
    return;
  }
  empleado.fecha_nacimiento=fecha.entero;

  printf("Ingrese el correo del empleado: ");
  ingreso_string(email,255,0,0);
  while(email_valido(email) != 0){
    printf("ERROR: el correo ingresado no es valido\n");
    printf("Ingrese el correo del empleado: ");
    ingreso_string(email,255,0,0);
  }
  strcpy(empleado.correo,email);
  ingreso_telefono();
  checar_corte();
  ingreso_perfil();
  checar_corte();
  empleado.estatus=1;

  do {
    band=0;
    printf("Ingrese la tarifa mensual del empleado: ");
    ingreso_flotante(&empleado.tarifa_mensual);
    if(empleado.tarifa_mensual<=0){
      printf("la tarifa no puede ser menor que 0\n");
      band=1;
    }
  } while(band);

  printf("-----Direccion------\n");
  printf("Ingrese la calle del empleado: ");
  ingreso_string(empleado.direccion.calle,30,0,1);
  printf("Ingrese la colonia del empleado: ");
  ingreso_string(empleado.direccion.colonia,30,0,1);
  printf("Ingrese el numero de casa del empleado: ");
  ingreso_entero(&empleado.direccion.numero_casa);
  printf("Ingrese el codigo postal del empleado: ");
  ingreso_entero(&empleado.direccion.cp);
  printf("Ingrese el municipio del empleado: ");
  ingreso_string(empleado.direccion.municipio,30,0,1);
  printf("clave: %s\n", empleado.clave_proyecto);
  empleado.num_empleado = ++total_empleados;
  printf("num empleado: %d\n", empleado.num_empleado);
  printf("nombre: %s\n", empleado.nombre);
  printf("nombre: %s\n", empleado.curp);
  printf("fecha nacimiento: %d\n", empleado.fecha_nacimiento);
  printf("correo: %s\n", empleado.correo);
  printf("telefono: %s\n", empleado.telefono);
  printf("perfil: %d\n", empleado.perfil);
  printf("tarifa mensual: %f\n", empleado.tarifa_mensual);
  printf("calle: %s\n", empleado.direccion.calle);
  printf("colonia: %s\n", empleado.direccion.colonia);
  printf("numero: %d\n", empleado.direccion.numero_casa);
  printf("cp: %d\n", empleado.direccion.cp);
  printf("municipio: %s\n", empleado.direccion.municipio);
  printf("estatus: %d\n", empleado.estatus);
  fwrite(&empleado, sizeof(EMPLEADO), 1, file_empleados);

  cerrar_archivos();
}

//opcion 0, baja por clave de proyecto
//opcion 1, baja por nombre
//-------------------DOCUMENTADO-------------------
void baja_empleado(char *nombre_a_buscar,int modo){
  if(total_proyectos==0){
      printf("No hay proyectos registrados\n");
      return;
  }
  if(total_empleados==0){
      printf("No hay empleados registrados\n");
      return;
  }

  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
  EMPLEADO empleado_archivo;
  int encontrado = 0,exacto=0;
  if ((file_empleados = fopen("empleados.bin", "rb+")) == NULL) {
    printf("Error al abrir el archivo\n");
    return;
  }
  if(modo==1){
    while (fread(&empleado_archivo, sizeof(EMPLEADO), 1, file_empleados)) {
      if(!strcmp(nombre_a_buscar, empleado_archivo.nombre)) {
        exacto=1;
        encontrado = 1;
        break;
      }
      if (strstr(empleado_archivo.nombre,nombre_a_buscar) && empleado_archivo.estatus) {
        //checa cuantos nombres coinciden con la busqueda
        encontrado++;
      }
    }
    if(encontrado>1){
      system("clear");
      printf("ERROR: mas de un empleado coincide con el nombre ingresado\n\n");
      cerrar_archivos();
      return;
    }
    else if(encontrado==1){
      rewind(file_empleados);
      while (fread(&empleado_archivo, sizeof(EMPLEADO), 1, file_empleados)) {
        if(exacto) {
          if (!strcmp(empleado_archivo.nombre,nombre_a_buscar) && empleado_archivo.estatus) {
            break;
          }
        }
        else{
          if (strstr(empleado_archivo.nombre,nombre_a_buscar) && empleado_archivo.estatus) {
            break;
          }
        }
      }
        printf("Empleado encontrado:\n");
        printf("Nombre: %s\n", empleado_archivo.nombre);
        fecha = int_fecha(empleado_archivo.fecha_nacimiento);
        printf("Fecha de nacimiento: %d/%d/%d\n",fecha.dia,fecha.mes,fecha.anio);
        printf("Correo: %s\n", empleado_archivo.correo);
        printf("Teléfono: %s\n", empleado_archivo.telefono);
        printf("Perfil: %d\n", empleado_archivo.perfil);
        printf("Tarifa mensual: %f\n", empleado_archivo.tarifa_mensual);
        printf("Dirección: %s, %s, %d, CP: %d, Municipio: %s\n",
           empleado_archivo.direccion.calle, empleado_archivo.direccion.colonia,
           empleado_archivo.direccion.numero_casa, empleado_archivo.direccion.cp,
           empleado_archivo.direccion.municipio);
        int opcion;
        printf("¿Desea dar de baja al empleado? (1: Sí, 0: No): ");
        do{
          ingreso_entero(&opcion);
          if(opcion!=0 && opcion!=1) printf("Error: Ingrese una opcion valida: ");
        }while(opcion!=0 && opcion!=1);
        if (opcion == 1) {
          empleado_archivo.estatus = 0;
          fseek(file_empleados, -sizeof(EMPLEADO), SEEK_CUR);
          fwrite(&empleado_archivo, sizeof(EMPLEADO), 1, file_empleados);
          printf("Empleado dado de baja exitosamente.\n");
        }
      }
    }
  else{
    while (fread(&empleado_archivo, sizeof(EMPLEADO), 1, file_empleados)){
      if (!strcmp(empleado_archivo.clave_proyecto, nombre_a_buscar) && empleado_archivo.estatus){
        encontrado=1;
        if(encontrado--)printf("-----EMPLEADOS DADOS DE BAJA-----\n");
        empleado_archivo.estatus = 0;
        printf("Nombre: %s   CURP: %s\n", empleado_archivo.nombre,empleado_archivo.curp);
        fseek(file_empleados, -sizeof(EMPLEADO), SEEK_CUR);
        fwrite(&empleado_archivo, sizeof(EMPLEADO), 1, file_empleados);
      }
    }
  }

  if(!encontrado) {
    printf("ERROR: No se encontró ningún empleado con ese nombre.\n\n");
  }
  cerrar_archivos();
}



void ingreso_perfil(){
  printf("-----PERFIL DEL EMPLEADO-----\n");
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
  printf("1.Lider de proyecto\n");
  printf("2.Administrador de Base de Datos\n");
  printf("3.Analista\n");
  printf("4.Programador\n");
  printf("5.Tester\n");
  printf("ingrese el perfil del empleado: ");
  do{
  ingreso_entero(&empleado.perfil);
  if(empleado.perfil < 1 || empleado.perfil > 5)
    printf("opcion de perfil no valida, ingrese nuevamente: ");
  } while(empleado.perfil < 1 || empleado.perfil > 5);
}


//-------------------DOCUMENTADO-------------------
void ingreso_curp() {
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
  EMPLEADO empleado_archivo;
  int band = 1;
  char curp[19];

  if ((file_empleados = fopen("empleados.bin", "rb")) == NULL) {
      printf("Error al abrir el archivo\n");
      return;
  }

  // Solicita CURP y valida el formato
  do {
    band = 0;
    do {
        printf("Ingrese el CURP del empleado, formato ABCD123456QWEQWE08: ");
        ingreso_string(curp, 18, 1, 0);
    } while (!curp_valido(curp));  // Valida si el CURP es correcto
    // Verifica si el CURP ya está registrad

        rewind(file_empleados);
        while (fread(&empleado_archivo, sizeof(EMPLEADO), 1, file_empleados)) {
            if (strcmp(curp, empleado_archivo.curp) == 0) {
                printf("La CURP ya está registrada, ingrese nuevamente.\n");
                band = 1;
                break;
            }
        }
  } while (band);  // Valida el CURP nuevamente
  strcpy(empleado.curp,curp);
  fclose(file_empleados);  // Cierra el archivo
}


void ingreso_telefono(){
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
  int band,i;
  char *telefono=empleado.telefono;
  printf("Ingrese el numero de telefono del empleado: ");
  do{
    band=0;
    ingreso_string(telefono,10,1,0);
    for (i = 0; i < 10; i++) {
        if (!isdigit(*(telefono+i))) {
            printf("El número de teléfono solo puede contener números. Ingrese nuevamente: ");
            band=1;
            break;
        }
    }
  }while(band);
  strcpy(empleado.telefono, telefono);
}

//-------------------DOCUMENTADO-------------------
void baja_nombre(){
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
  char nombre_a_buscar[21];
  printf("Ingrese el nombre o parte del nombre del empleado a dar de baja: ");
  ingreso_string(nombre_a_buscar,20,0,1);
  baja_empleado(nombre_a_buscar,1);
  }

//-------------------DOCUMENTADO-------------------
void menu_empleado(){
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
  int opc=1;
  int repetir;
  do{
    if(opc>0 && opc<4){
    printf("-----MENU DE EMPLEADOS-----\n");
    printf("1. Registro\n");
    printf("2. Baja de empleado\n");
    printf("3. Regresar menú principal\n");
    }
    printf("Ingrese una opcion: ");
    ingreso_entero(&opc);
    switch(opc){
      case 1:
        clear_screen();
        do{
          printf("en cualquier momento ingrese %s para regresar al menu principal\n",caracter_salida);
          printf("-----REGISTRO DE EMPLEADO-----\n");
          registro_empleado();
           if(!regresar_menu){
            printf("desea registrar otro empleado? 1.si 0.no: ");
            //validar la repeticion
            do{
              ingreso_entero(&repetir);
              if(repetir<0 || repetir>1) printf("opcion invalida, ingrese nuevamente: ");
              }while(repetir<0 || repetir>1);
            clear_screen();
           }
        }while(repetir && !regresar_menu);
        break;
      case 2:
        clear_screen();
        printf("en cualquier momento ingrese %s para regresar al menu principal\n",caracter_salida);
        printf("-----BAJA DE EMPELADO-----\n");
        baja_nombre();
        break;
      case 3:
        clear_screen();
        printf("Regresando al menú principal....\n");
        break;
      default:
        printf("ERROR: Opcion invalida\n");
        break;
    }

  } while(opc != 3 && !regresar_menu);
}


bool email_valido(const char *email){

  const char *pattern = "^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$";
  regex_t regex;
  int result;

  // Compila la expresión regular
  result = regcomp(&regex, pattern, REG_EXTENDED);
  if (result) {
      fprintf(stderr, "No se pudo procesar su correo electrónico\n");
      return false;
  }

  // Ejecuta la expresión regular
  result = regexec(&regex, email, 0, NULL, 0);
  regfree(&regex);  // Libera el regex compilado

  // Si regexec devuelve 0, significa que el correo coincide con el patrón
  return result;
}


bool curp_valido(const char *curp){
  const char *pattern = "^[A-Z]{4}[0-9]{6}[HM][A-Z]{5}[A-Z0-9]{2}$";
  regex_t regex;
  int result;
  // Compila la expresión regular
  result = regcomp(&regex, pattern, REG_EXTENDED);
  if (result) {
      fprintf(stderr, "No se pudo validar su CURP\n");
      return false;
  }

  // Ejecuta la expresión regular
  result = regexec(&regex, curp, 0, NULL, 0);
  regfree(&regex);  // Libera el regex compilado
  // Si regexec devuelve 0, significa que el CURP coincide con el patrón
  return result==0;  // Regresa true si es válido, false si no
}
