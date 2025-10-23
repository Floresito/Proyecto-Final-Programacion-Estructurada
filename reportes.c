#include <stdio.h>
#include <string.h>
#include <time.h>
#include <limits.h>
#include <stdlib.h>
#include <unistd.h>

#include "funciones_utiles.h"


//union, more like zzzzzzzzzzz
typedef union{
    int i;
    char c[21];
    FECHA fecha;

}VARIABLES;

void menu_reportes();
void lista_proyectos_activos();
void lista_nomina();
void generar_nombre_reporte();
void perfiles();
void guardar_archivo();
//hay que hacer un sortttttt, zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz
//classic bubblesort de toda la vida
// es cine definitivamente 🚬🚬🚬
void bubble_sort(int *arr, int n) {
  VARIABLES varia;
  int temp;
  int j;
  for ( varia.i= 0; varia.i < n-1; varia.i++) {
      for (j = 0; j < n-varia.i-1; j++) {
          if (arr[j] > arr[j+1]) {
              temp = arr[j];
              arr[j] = arr[j+1];
              arr[j+1] = temp;
          }
      }
  }
}

//-------------------DOCUMENTADO-------------------
void lista_proyectos_activos(){
  VARIABLES variables;
  if(total_proyectos==0){
      printf("No hay proyectos registrados\n");
      return;
  }
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
  char clave[11];
  PROYECTO proyecto;
  validar_clave(&proyecto,1);
  strcpy(clave,proyecto.clave);
  if ((file_proyectos = fopen("proyectos.bin", "rb")) == NULL) {
    printf("Error al abrir el archivo proyectos.bin\n");
    return;
  }
  float total_mes=0,total_fecha=0;

  if(proyecto.estatus) {
    FILE *texto;
    char nombre[50];
    generar_nombre_reporte(nombre,proyecto.clave,0);
    if((texto=fopen(nombre,"w"))==NULL){
      printf("Error al abrir el archivo txt\n");
      cerrar_archivos();
      return;
    }
    char linea[200];
    snprintf(linea,sizeof(linea),"Nombre del proyecto: %s\n", proyecto.nombre);printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"Clave del proyecto: %s\n", proyecto.clave);printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"-----------------------------------------------------------------------------------------------------------------\n");printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"| No. Empleado  |        Nombre        |        CURP        | Fecha Nac  |       Perfil       |      Tarifa     |\n");printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"-----------------------------------------------------------------------------------------------------------------\n");printf("%s",linea);fputs(linea,texto);
    file_empleados = fopen("empleados.bin", "rb");
    if (file_empleados == NULL) {
      printf("Error al abrir el archivo empleados.bin\n");
      return;
      }
      EMPLEADO empleado;
      while (fread(&empleado, sizeof(EMPLEADO), 1, file_empleados) == 1) {
        if (strcmp(empleado.clave_proyecto, clave) == 0 && empleado.estatus) {
          FECHA fecha_nacimiento;
          fecha_nacimiento = int_fecha(empleado.fecha_nacimiento);
          perfiles(variables.c,empleado.perfil);
           snprintf(linea,sizeof(linea),"| %-13d | %-20s | %-18s | %02d/%02d/%4d | %-18s |  $%-12.2f  |\n", 
                empleado.num_empleado, 
                empleado.nombre, 
                empleado.curp, 
                fecha_nacimiento.dia,fecha_nacimiento.mes,fecha_nacimiento.anio, 
                variables.c, 
                empleado.tarifa_mensual);printf("%s",linea);fputs(linea,texto);
        }
      }
    snprintf(linea,sizeof(linea),"-----------------------------------------------------------------------------------------------------------------\n\n\n");printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"Presupuesto del proyecto: $%.2f\n", proyecto.monto);printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"----------------------------------\n");printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"| Mes |  Año  |   Total Nómina   |\n");printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"----------------------------------\n");printf("%s",linea);fputs(linea,texto);
    if ((file_nominas = fopen("nominas.bin", "rb")) == NULL){
        printf("Error al abrir el archivo nominas.bin\n");
        return; 
    }
    NOMINA nominas;
     //hay que imprmir las nominas en orden, de mayor a menor antiguedad
    FECHA inicio=int_fecha(proyecto.inicio);
    FECHA fin=int_fecha(proyecto.fin);
    //se declara un array, de tamano de la diferencia entre el inicio fin del proyecto, inclusive
    int lista_anios[fin.anio-inicio.anio+2];
  
    int i,band;
    //cantidad_anios
    int total_anios=0;
    int count=0;
    //extrae de nominas, todos los meses, sin repetir, que existen en el archivo
    while(fread(&nominas, sizeof(NOMINA), 1, file_nominas)){
      count++;
      variables.i=0;
      if(!strcmp(nominas.clave,clave)){
        if(!total_anios) lista_anios[total_anios++]=nominas.anio;
        for(i=0;i<total_anios;i++){
          if(nominas.anio==lista_anios[i]){
            variables.i=1;
            break;
          }
        }
        if(!variables.i){
          lista_anios[total_anios++]=nominas.anio;
        }
      }
    }
    //se ordenan de menor a mayor
    bubble_sort(lista_anios,total_anios);
  
    int mes;
    //se recorre mes por mes, viendo si existe nomina de ese mes, y con la clave dada
    for(i=0;i<total_anios;i++){
      for(mes=1;mes<=12;mes++){
        band=0;
        rewind(file_nominas);
        while(fread(&nominas, sizeof(NOMINA), 1, file_nominas)){
          if(!strcmp(nominas.clave,clave)){
            if(nominas.anio==lista_anios[i]){
              if(nominas.mes==mes){
                total_mes+=nominas.sueldo_mensual;
                band=1;
              }
            }
          }
        }

        if(band){
          snprintf(linea,sizeof(linea),"| %02d  | %5d | $%-15.2f |\n",mes,lista_anios[i],total_mes);printf("%s",linea);fputs(linea,texto);
          band=0;
        }
      total_fecha+=total_mes;
      total_mes=0;
        }
    }
    snprintf(linea,sizeof(linea),"----------------------------------\n");printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"         TOTAL: $%0.2f  \n",total_fecha);printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"\nPresupuesto a la fecha: $%0.2f  \n\n\n\n\n",proyecto.monto-total_fecha);printf("%s",linea);fputs(linea,texto);

    fclose(texto);
    fflush(texto);
    guardar_archivo(0,nombre);

  }
  else printf("El proyecto no esta activo\n");
  cerrar_archivos();
}


//-------------------DOCUMENTADO-------------------
void lista_nomina(){
  VARIABLES variables;
  if(total_proyectos==0){
      printf("Error: No hay proyectos registrados\n");
      return;
  }
  if(total_empleados==0){
      printf("Error: No hay empleados registrados\n");
      return;
  }
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
  if ((file_nominas = fopen("nominas.bin", "rb")) == NULL) {
    printf("Error al abrir el archivo nomina.bin\n");
    return;
  }
  if ((file_empleados = fopen("empleados.bin", "rb")) == NULL) {
    printf("Error al abrir el archivo empleados.bin\n");
    return;
  }

  NOMINA nomina;
  PROYECTO proyecto;
  EMPLEADO empleado;
  char empleados_con_horas_insuficientes[1024] = ""; // Almacena empleados con horas insuficientes
  validar_clave(&proyecto,1);
  printf("-----INGRESE LA FECHA A CONSULTAR-----\n");
  validar_fecha(&variables.fecha,2);

  // obtengo fechas del proyecto dado y reviso además, que el mes y año dado formen parte del proyecto
  FECHA fecha_inicio, fecha_fin;
  fecha_inicio = int_fecha(proyecto.inicio);
  fecha_fin = int_fecha(proyecto.fin);
  if (variables.fecha.anio < fecha_inicio.anio || (variables.fecha.anio == fecha_inicio.anio && variables.fecha.mes < fecha_inicio.mes)){
      system("clear");
      printf("ERROR: La fecha no puede debe ser posterior a la fecha inicio del proyecto\n\n");
      cerrar_archivos();
      return;
  }

  // debo checar que el mes y año del proyecto coincida con el mes y año de la nomina que se solicita
  int encontrado=0;
  while(fread(&nomina, sizeof(NOMINA), 1, file_nominas)){
    if(!strcmp(nomina.clave, proyecto.clave) && nomina.mes == variables.fecha.mes && nomina.anio == variables.fecha.anio){
      encontrado=1;
      break;
    }
  }
  if(encontrado){
    char perfil[20];
    char linea[300],nombre[50];
    FILE *texto;
    generar_nombre_reporte(nombre,proyecto.clave,1);
    if((texto=fopen(nombre,"w"))==NULL){
      printf("Error al abrir el archivo txt\n");
      cerrar_archivos();
      return;
    }
    float total_nomina=0;
    snprintf(linea,sizeof(linea),"Nombre del proyecto: %s\n",proyecto.nombre);printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"Clave del proyecto: %s\n", proyecto.clave);printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"-------------------------------------------------------------------------------------------------------\n");printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"| No. Empleado  |        Nombre        |       Perfil       |     Tarifa    | Horas |  Sueldo Mensual |\n",proyecto.nombre);printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"-------------------------------------------------------------------------------------------------------\n");printf("%s",linea);fputs(linea,texto);
    rewind(file_nominas);
    while(fread(&nomina, sizeof(NOMINA), 1, file_nominas)){
      if (!strcmp(nomina.clave, proyecto.clave) && nomina.mes == variables.fecha.mes && nomina.anio == variables.fecha.anio) {
        rewind(file_empleados);
        while (fread(&empleado, sizeof(EMPLEADO), 1, file_empleados)) 
          if (!strcmp(empleado.clave_proyecto, proyecto.clave)) {

            // estoy en el empleado activo que corresponde al proyecto de la nomina del año y mes buscados
            // busco en la nomina correspondiente al empleado que tiene el curp de mi empleado actual
            perfiles(perfil,empleado.perfil);
            if(!strcmp(nomina.CURP, empleado.curp)) {
              total_nomina+=nomina.sueldo_mensual;
              snprintf(linea,sizeof(linea),"| %-013d | %-20s | %-18s | $%-12.2f |  %-03d  | $%-14.2f |\n",
                empleado.num_empleado,
                empleado.nombre,
                perfil,
                empleado.tarifa_mensual,
                nomina.horas,
                nomina.sueldo_mensual);
              if(nomina.horas < 180) {
                // Agrega información del empleado con horas insuficientes a la lista
                char linea_insuficiente[100];
                snprintf(linea_insuficiente, sizeof(linea_insuficiente), "Empleado: %-20s | Horas: %-3d\n", empleado.nombre, nomina.horas);
                strcat(empleados_con_horas_insuficientes, linea_insuficiente);
              }
              printf("%s",linea);fputs(linea,texto);
            }
          }
        }
      }
    snprintf(linea,sizeof(linea),"-------------------------------------------------------------------------------------------------------\n");printf("%s",linea);fputs(linea,texto);
    snprintf(linea,sizeof(linea),"                                                                               TOTAL: $%0.2f  \n\n", total_nomina);printf("%s",linea);fputs(linea,texto);

    // Imprime los empleados con horas insuficientes después de la tabla
    if(strlen(empleados_con_horas_insuficientes) > 0) {
      snprintf(linea, sizeof(linea), "\n** Empleados con horas insuficientes:\n%s", empleados_con_horas_insuficientes);
      printf("%s", linea);
      fputs(linea, texto);
    } else {
      snprintf(linea, sizeof(linea), "\n** Todos los empleados cumplieron con las horas mínimas.\n");
      printf("%s", linea);
      fputs(linea, texto);
    }

    fclose(texto);
    guardar_archivo(1,nombre);
  } else {
    printf("No hay nominas registradas para la fecha indicada\n");
  }
  cerrar_archivos();
  printf("\n");


}

//-------------------DOCUMENTADO-------------------
void menu_reportes(){
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL,*file=NULL;
  int opc = 1, num_reporte = 1;
  char nombre_reporte[51];
  
  do{
    if(opc>0 && opc<4){
      printf("-----MENU DE REPORTES-----\n"); 
      printf("1. Lista de proyectos activos\n");
      printf("2.Lista nomina\n");
      printf("3. Regresar al menu principal\n");
    }
    printf("Ingrese una opcion: ");
    ingreso_entero(&opc);
    switch(opc){
      case 1:
        system("clear");
        printf("en cualquier momento ingrese %s para regresar al menu principal\n",caracter_salida);
        printf("-----LISTA PROYECTOS ACTIVOS-----\n");
        lista_proyectos_activos();
        // generar_nombre_reporte(nombre_reporte, num_reporte);
        
        /* lo voy a quitar por mientras
        FILE *archivo_salida = fopen(nombre_reporte, "w");

        */
        break;
      case 2:
        system("clear");
        printf("en cualquier momento ingrese %s para regresar al menu principal\n",caracter_salida);
        printf("-----LISTA NOMINAS-----\n");
        
        lista_nomina();
        break;
      case 3:
        printf("Regresando al menú principal...\n");
        system("clear");
        break;
      default:
        printf("Error: Opcion invalida\n");
        break;
    }
  }while(opc != 3 && !regresar_menu);
}


//-------------------DOCUMENTADO-------------------
void generar_nombre_reporte(char *nombre,char *clave_proyecto,int modo) {
  char nombre_reporte[51];
  FECHA fecha;
  fecha_actual(&fecha);
  time_t tiempo_raw;
  struct tm * tiempo_info;

  // Obtener la hora actual
  time(&tiempo_raw);
  tiempo_info = localtime(&tiempo_raw);

  // Obtener las horas, minutos y segundos
  int horas = tiempo_info->tm_hour;
  int minutos = tiempo_info->tm_min;
  int segundos = tiempo_info->tm_sec;

  // guarda la hora en el nombre del archivo
  if(!modo)snprintf(nombre_reporte, 51, "REPORTE_PROYECTO_%s_%d_%d_%02d_%02d_%02d.txt",clave_proyecto,fecha.anio,fecha.mes,horas,minutos,segundos);
  if(modo)snprintf(nombre_reporte, 51, "REPORTE_NOMINAS_%s_%d_%d_%02d_%02d_%02d.txt",clave_proyecto,fecha.anio,fecha.mes,horas,minutos,segundos);
  strcpy(nombre,nombre_reporte);
}
//modo 0, reporte de proyectos activos
//modo 1, reporte de nominas
void guardar_archivo(int modo,char *nombre) {
  //declara char que va a tener la direccion del directorio actual
  char directorio_destino[PATH_MAX];
  getcwd(directorio_destino, sizeof(directorio_destino));

  if(modo) {
    strcat(directorio_destino,"/Nominas/");
    strcat(directorio_destino,nombre);
  }
  if(!modo) {
    strcat(directorio_destino,"/Proyectos/");
    strcat(directorio_destino,nombre);
  }

  if(rename(nombre,directorio_destino)!=0) {
    printf("error al guardar el archivo");
    return;
  }
  printf("Archivo: %s, guardado exitosamente",nombre);
}
//-------------------DOCUMENTADO-------------------
void perfiles(char *perfil,int numero_perfil){
  switch(numero_perfil){
    case 1:
      strcpy(perfil,"Lider de proyecto");
      break;
    case 2:
      strcpy(perfil,"Base de datos");
      break;
    case 3:
      strcpy(perfil,"Analista");
      break;
    case 4:
      strcpy(perfil,"Programador");
      break;
    case 5:
      strcpy(perfil,"Tester");
      break;
  }
  return;
}