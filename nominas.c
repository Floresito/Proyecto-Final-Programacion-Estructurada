#include <stdio.h>
#include "funciones_utiles.h"
#include <string.h>
#include <stdlib.h>
#include <unistd.h>


char CLAVE_AUTORIZACION_REAL_NOFAKE[] = "CLAVE001";

NOMINA nomina;

void generar_nomina();
void print_all_proyectos();

//-------------------DOCUMENTADO-------------------
void solicitar_datos(){
    printf("-----NOMINAS-----\n\n");
    if(total_proyectos==0){
        printf("No hay proyectos registrados\n");
        return;
    }
    FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
    PROYECTO proyecto_archivo;
    FECHA fecha_inicio,fecha_fin,fecha_nomina;
    int encontrado = 0;
    
    if((file_proyectos=fopen("proyectos.bin","ab")) == NULL){
        printf("Error al abrir el archivo\n");
        return;
      }
    
    file_nominas = fopen("nominas.bin", "rb");
    if (file_nominas == NULL) {
        printf("Error al abrir el archivo nomina.bin\n");
        return;
    }
    printf("-----INGRESE LA CLAVE DEL PROYECTO-----\n");
    validar_clave(&proyecto_archivo,1);
    printf("-----INGRESE MES Y AÑO DE NOMINA-----\n");
    ingreso_fecha(&fecha_nomina,2);
    //se valida que no exista nomina para ese proyecto, en el mes y año ingresado
    while(fread(&nomina, sizeof(NOMINA), 1, file_nominas)){
        if(fecha_nomina.anio == nomina.anio && fecha_nomina.mes == nomina.mes && !strcmp(proyecto_archivo.clave,nomina.clave)){
            clear_screen();
            printf("ERROR: Ya existe una nomina para ese proyecto en ese mes y año\n\n");
            cerrar_archivos();
            return;
        }
    }
    strcpy(nomina.clave,proyecto_archivo.clave);
    nomina.mes=fecha_nomina.mes;
    nomina.anio=fecha_nomina.anio;   
    fecha_inicio = int_fecha(proyecto_archivo.inicio);
    fecha_fin = int_fecha(proyecto_archivo.fin);
    if (nomina.anio < fecha_inicio.anio || (nomina.anio == fecha_inicio.anio && nomina.mes < fecha_inicio.mes)){
        clear_screen();
        printf("ERROR: La fecha de nomina debe ser posterior a la fecha inicio del proyecto\n\n");
        cerrar_archivos();
        return;
    }
    else {
        if(nomina.anio < fecha_fin.anio || (nomina.anio == fecha_fin.anio && nomina.mes <= fecha_fin.mes)) {
        // Fecha válida hacer cosas de fecha valida    
        generar_nomina();
        //guarda la estructura en el archivo de nominas
        } 
        else {
            //fecha invalida
            printf("La fecha de nómina excede la duración del proyecto.\n");
            printf("¿Desea continuar? (Si=1 / No=0): ");
            int continuar;
            do{
                ingreso_entero(&continuar);
                if(continuar<0 || continuar>1) printf("opcion invalida, ingrese nuevamente");
            }while(continuar<0 || continuar>1);
            if (continuar) {
                char clave[31];
                printf("Ingrese clave de autorización: ");
                ingreso_string(clave, 31, 0, 0);
                if (strcmp(clave, CLAVE_AUTORIZACION_REAL_NOFAKE)) {
                    printf("Clave de autorización incorrecta. Operación cancelada.\n\n");
                    clear_screen();
                    cerrar_archivos();
                    return;
                }
                else {
                    generar_nomina();
                    cerrar_archivos();
                    return;
                    }
            } 
            else {
                clear_screen();
                printf("Operación cancelada.\n\n");
                cerrar_archivos();
                return;
            }
        }
    }
    cerrar_archivos();
}


//-------------------DOCUMENTADO-------------------
void generar_nomina() {
    FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
    EMPLEADO empleado;
    if((file_empleados = fopen("empleados.bin", "rb")) == NULL){
        printf("Error al abrir el archivo");
        return;
    }
    if((file_nominas=fopen("nominas.bin","ab"))==NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    int band=1;
    int cantidad=0;
    while(fread(&empleado, sizeof(empleado), 1, file_empleados)){
        if(!strcmp(nomina.clave, empleado.clave_proyecto) && empleado.estatus){
            strcpy(nomina.CURP, empleado.curp);
            if(band){ 
                printf("MES: %d\n",nomina.mes);
                printf("AÑO: %d\n",nomina.anio);
                printf("CLAVE DEL PROYECTO: %s\n",nomina.clave);
            }
            band=0;
            printf("\nempleado %d: nombre: %-30s\n",empleado.num_empleado,empleado.nombre);
            printf( "horas trabajadas: ");
            int dia_mes;
            do{
                ingreso_entero(&nomina.horas);
                dia_mes= max_dia_mes(nomina.mes,nomina.anio);
                if(nomina.horas<0 ||  nomina.horas>(dia_mes-8)*10) printf("horas invalidas, ingrese nuevamente: ");
                //se considera una jornada de 10 horas maximo al dia, con sabado y domingo libre
                //hay un minimo de 8 dias libres en un mes
            }while(nomina.horas<0 || nomina.horas>(dia_mes-8)*10);
            //se proporciona el pago dependiendo las horas, si trabaja 180 horas, se paga la tarifa mensual
            nomina.sueldo_mensual=empleado.tarifa_mensual*nomina.horas/180;
            fwrite(&nomina, sizeof(nomina), 1, file_nominas);
            cantidad++;
        } 
    }
    if(band){
        clear_screen();
        printf("ERROR, no se encontro ningun empleado para ese proyecto\n\n");
        return;
    }
    clear_screen();
    printf("%d nominas generadas exitosamente\n\n",cantidad);
    cerrar_archivos();
}

//imaginate solo tener dos funciones nominazzzzzz