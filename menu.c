#include <stdio.h>
#include <stdlib.h>

#include "funciones_utiles.h"
FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL,*file=NULL;
void menu_proyecto();
void menu_empleado();
void menu_reportes();
void solicitar_datos();
void menu_principal(){
  regresar_menu=0;
  int opc=1;
  do{
    if(regresar_menu==1){ 
      clear_screen();
      printf("regresando al menu principal...\n\n");
    }
    regresar_menu=0;
    //EVITA que se borre los mensajes de error con clear, ademas no imprime el menu si se ingresa mal,muy aesthetic
    if(opc > 0 && opc < 6){
      printf("total empleados: %d\n",total_empleados);
      printf("total proyectos: %d\n",total_proyectos);
      printf("-----MENU PRINCIPAL-----\n"); 
      printf("1. Proyectos\n");
      printf("2. Empleados\n");
      printf("3. Nómina\n");
      printf("4. Reportes\n");
      printf("5. Salir\n");
    }
    printf("Ingrese una opcion: ");
    ingreso_entero(&opc);
    switch(opc){
      case 1:
        clear_screen();
        menu_proyecto();
        break;
      case 2:
        clear_screen();

        menu_empleado();
        break;
      case 3:
        clear_screen();

        solicitar_datos();
        break;
      case 4:
        clear_screen();
        menu_reportes();
        break;
      case 5:
        printf("Salir\n");
        break;
      default:
        printf("Opcion invalida\n");
        break;
    }
  } while(opc != 5);

  printf("Saliendo del programa...\n");
}