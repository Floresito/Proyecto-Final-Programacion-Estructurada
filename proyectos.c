#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include "funciones_utiles.h"
//1.registro,2.baja
void baja_empleado();
//-------------------DOCUMENTADO-------------------
void registro_proyecto(){
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
  PROYECTO proyecto;
  FECHA fecha_inicio,fecha_fin,fecha;
  char texto[40];
  if((file_proyectos=fopen("proyectos.bin","ab")) == NULL){
    printf("Error al abrir el archivo\n");
    return;
  }
  printf("-----INGRESE LA CLAVE DEL PROYECTO-----\n");
  validar_clave(&proyecto,0);
  printf("Ingrese el nombre del proyecto(max. 30 caracteres): ");
  ingreso_string(texto,30,0,1);
  strcpy(proyecto.nombre,texto);
  do{
    printf("ingrese el monto del proyecto: ");
    ingreso_flotante(&proyecto.monto);
    if(proyecto.monto<=0) printf("el monto no puede ser menor o igual a 0\n");
  }while(proyecto.monto<=0);
  
  proyecto.nomina=0;
  //valida que las fechas esten correctas
  int band;
  fecha_actual(&fecha);
  printf("-----FECHA DE INCIO-----\n");
  do{
    band=0;
    ingreso_fecha(&fecha_inicio,1);
    //valida que la fecha de inicio no sea antes que la actual
    if(
      fecha_inicio.anio<fecha.anio ||
      (fecha_inicio.anio==fecha.anio && fecha_inicio.mes<fecha.mes) || 
      (fecha_inicio.anio==fecha.anio && fecha_inicio.mes==fecha.mes &&fecha_inicio.dia<fecha.dia)){
      printf("la fecha de inicio no puede ser anterior a la actual, ingrese nuevamente\n");
      band=1;
      }
    }while(band);
  
  printf("-----FECHA DE FIN-----\n");
  do{
    ingreso_fecha(&fecha_fin,1);
    //valida que la fecha de incio no sea mas grande que la final
    if(fecha_inicio.anio>fecha_fin.anio){
      printf("la fecha de inicio debe ser menor que la fecha de finalizacion\n");
    }else if(fecha_inicio.anio==fecha_fin.anio && fecha_inicio.mes>fecha_fin.mes ){
      printf("la fecha de inicio debe ser menor que la fecha de finalizacion\n");
    }else if(fecha_inicio.anio==fecha_fin.anio && fecha_inicio.mes==fecha_fin.mes && fecha_inicio.dia>fecha_fin.dia){
      printf("la fecha de inicio debe ser menor que la fecha de finalizacion\n");
    }else break;
  }while(1);
  
  proyecto.inicio=fecha_inicio.entero;
  proyecto.fin=fecha_fin.entero;
  proyecto.estatus=1;
  printf("nombre: %s\n",proyecto.nombre);
  printf("clave: %s\n",proyecto.clave);
  printf("monto: %f\n",proyecto.monto);
  printf("nomina: %f\n",proyecto.nomina);
  printf("inicio: %d\n",proyecto.inicio);
  printf("fin: %d\n",proyecto.fin);
  printf("estatus: %d\n",proyecto.estatus);

  fwrite(&proyecto, sizeof(PROYECTO), 1, file_proyectos);
  total_proyectos++;
  cerrar_archivos();
  return;
}

//-------------------DOCUMENTADO-------------------
void baja_proyecto(){
  if(total_proyectos==0){
    printf("no hay proyectos registrados\n");
    return;
  }

  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL,*file=NULL;
  PROYECTO proyecto;
  EMPLEADO empleado;
  char buscar[20];
  int band=1,print=1;
  FECHA fecha;
  if(total_proyectos==0){
    printf("no hay proyectos registrados\n");
    return;
  }
  if((file_proyectos=fopen("proyectos.bin","rb+")) == NULL){
    printf("Error al abrir el archivo\n");
    return;
  }
  printf("ingrese la clave del proyecto a dar de baja: ");
  ingreso_string(buscar,10,0,0);
  while(fread(&proyecto, sizeof(proyecto), 1, file_proyectos)==1){
    if(!strcmp(buscar,proyecto.clave)){
      printf("proyecto: %s\n",proyecto.nombre);
      printf("clave: %s\n",proyecto.clave);
      printf("monto: %f\n",proyecto.monto);
      printf("nomina: %f\n",proyecto.nomina);
      fecha=int_fecha(proyecto.inicio);
      printf("inicio: %d/%d/%d\n",fecha.dia,fecha.mes,fecha.anio);
      fecha=int_fecha(proyecto.fin);
      printf("fin: %d/%d/%d\n",fecha.dia,fecha.mes,fecha.anio);
      proyecto.estatus=0;
      printf("estatus: %d\n",proyecto.estatus);
      fseek(file_proyectos, -sizeof(proyecto), SEEK_CUR);
      fwrite(&proyecto, sizeof(proyecto), 1, file_proyectos);
      //falta lo de quitar a los empleados del proyecto
      baja_empleado(proyecto.clave,0);
    }
  }
  if(band){
    printf("ERROR: no se encontro el proyecto\n\n");
  }
  cerrar_archivos();
}

//-------------------DOCUMENTADO-------------------
void menu_proyecto(){
  FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL,*file=NULL;
  int opc=1,repetir=1;
  do{
    if(opc>0 && opc<4){
      printf("-----MENU DE PROYECTOS-----\n"); 
      printf("1. Registrar nuevo proyecto\n");
      printf("2. Dar de baja proyecto\n");
      printf("3. Regresar al menu principal\n");
    }
    printf("Ingrese una opcion: ");
    ingreso_entero(&opc);
    switch(opc){
      case 1:
        clear_screen();
        do{
          printf("en cualquier momento ingrese %s para regresar al menu principal\n",caracter_salida);
        printf("-----REGISTRO DE PROYECTO-----\n");
        registro_proyecto();
        if(!regresar_menu){
          printf("desea registrar otro proyecto? 1.si 0.no: ");
          //validar la repeticion  
          do{
            ingreso_entero(&repetir);
            if(repetir<0 || repetir>1) printf("opcion invalida, ingrese nuevamente: ");
            }while(repetir<0 || repetir>1);
          clear_screen();
        }
      }while(repetir && !regresar_menu);
        clear_screen();
        break;
      case 2:
        clear_screen();
        printf("----DAR DE BAJA PROYECTO-----\n");
        baja_proyecto();
        break;
      case 3:
        clear_screen();
        printf("regresando al menu principal...\n");
        break;
      default:
        printf("Opcion invalida\n");
        break;
    }
    } while(opc != 3 && !regresar_menu);
  }

