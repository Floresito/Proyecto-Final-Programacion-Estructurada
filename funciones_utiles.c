#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funciones_utiles.h"
#include <ctype.h>
#include <time.h>




char *meses[]=  {"Enero","Febrero","Marzo","Abril",
"Mayo","Junio","Julio","Agosto","Septiembre",
"Octubre","Noviembre","Diciembre"};


void clear_screen() {
#if defined(_WIN32) || defined(_WIN64)
    system("cls");
#elif defined(__unix__) || defined(__APPLE__) && defined(__MACH__)
    system("clear");
#else
    fprintf(stderr, "Unsupported OS\n");
#endif
}

//*puntero_retorno=a donde se va regresar la string
//longitud: la longitud maxima de la string a ingresar
//exactitud: 0.menor o igual a la longitud, 1.exactamente igual la longitud
//espacios 1.si se permiten espacios en blanco, 0.no se permiten espacios en blanco
void validar_string(char *puntero_retorno, int longitud, int exactitud, int espacios) {
    char string[200];
    int band, i;

    do {
        band=1;

        fgets(string, sizeof(string), stdin);
        int len = strlen(string);
        //si solo se da un enter, la string estara com \n\0, no entra a validacion
        if(string[0]!='\n'){
            //a veces el simbolo de nueva linea esta al final en vez de \0
            if (len > 1 && string[len - 1] == '\n') {
                string[len - 1] = '\0';
                len--;
            }
            if (!strcmp(string, caracter_salida)) {
                regresar_menu = 1;
                return;
            }
            //valida que la longitud sea exacta
            if (exactitud) {
                if (len == longitud) {
                    band = 0;
                } else {
                    printf("ERROR: La entrada debe ser de %d caracteres, ingrese nuevamente: ", longitud);
                    }
                }else{
                    //valida que la longitud sea menor o igual
                    if (len <= longitud) {
                        band = 0;
                    } else {
                        printf("ERROR: La entrada es demasiado grande, ingrese nuevamente: ");
                    }
            }
            //checa que no haya espacios en la string
            if (!espacios) {
                for (i = 0; i < len; i++) {
                    if (isspace(string[i])) {
                        if(!band) printf("ERROR: No se permiten espacios, ingrese nuevamente: ");
                        band=1;
                        break;
                    }
                }
            }
        }
    } while (band);
    
    //convierte a mayusculas la string
    for (i = 0; i < strlen(string); i++) {
        string[i] = toupper((unsigned char)string[i]);
    }

    strcpy(puntero_retorno, string);
}


void validar_entero(int *puntero_retorno){
    FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;

    char *end;
    int i,band=0;
    long long int val;
    do{
        band=0;
        char numero[200];
        ingreso_string(numero,200,0,0);
        //valida que solo haya numeros en el string
        val = strtoll(numero, &end, 10); 
        if (*end != '\0') {
            printf("ERROR: El valor no es un numero entero valido, ingrese nuevamente: ");
            band = 1;
        }
        else{
            if(val>2000000000){
                printf("ERROR: el numero es demasiado grande, ingrese nuevamente: ");
                band=1;
            }
        }
    } while (band);
        *puntero_retorno = (int)val; // Safe conversion to int
    }



void validar_flotante(float *puntero_retorno){
    FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
    char numero[200];
    char *num,*end;
    int i,band;
    long long val;
    do{
        band=0;
        ingreso_string(numero,200,0,0);
        val = strtof(numero, &end); 
        //valida que la string se convirtio a float correctamente
        if (*end != '\0') {
            printf("ERROR: El valor no es un valor real, ingrese nuevamente: ");
            band = 1;
        }
        
        } while (band);

        *puntero_retorno = (float)val;//creo que no se ocupa long long, lo dejare por si acaso
    
}

//NO DOCUMENTADO!!!!!!!!!!!!!!!
//might not use
int max_dia_mes(int mes,int anio){
    int dia_mes=30;
    if(mes % 2) dia_mes=31;
    if(mes==2){
        //si es febrero y bisiesto
        if((anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0)){
            dia_mes=29;
        }
        else dia_mes=28;
    }
    return dia_mes;
}

//modo 1: si valida el dia
//modo 2: no valida el dia
//cuando no se valida el dia, el dia es 1 por default
//-------------------DOCUMENTADO-------------------
void validar_fecha(FECHA *fecha,int modo){
    FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
    int band;
    int dia_mes;
    do{
        band=0;
        if(modo==1){
            printf("ingrese el dia: ");
            ingreso_entero(&fecha->dia);
        }else fecha->dia=1;
        printf("ingrese el mes: ");
        ingreso_entero(&fecha->mes);
        printf("ingrese el año: ");
        ingreso_entero(&fecha->anio);
        if(fecha->anio<1000 || fecha->anio>10000){
          printf("ERROR: año no valido,no puede ser antes de 1000 o despues de 9999\n");
          band=1;
        }
        if(fecha->mes < 1 || fecha->mes > 12){
          printf("ERROR: mes no valido\n");
          band=1;
        }
        dia_mes=max_dia_mes(fecha->mes,fecha->anio);
      //si el año es par, tiene 30 dias, sino tiene 31
        if(fecha->mes % 2) dia_mes=31;
        if(fecha->dia < 1 ){
            printf("ERROR: dia no valido, no puede ser menor que 1\n");
            band=1;
        }
        else if(fecha->dia > dia_mes){
            printf("ERROR: dia no valido, %s solo tiene %i dias\n",meses[fecha->mes-1],dia_mes);
            band=1;
        }
                //dia, primeros 2 digitos
                //mes, siguientes 2 digitos
                //año, ultimos 4 digitos
              fecha->entero=fecha->dia*1000000+fecha->mes*10000+fecha->anio;
            }while(band);
    return;
}

//convierte el entero a la estructura de fecha
//-------------------DOCUMENTADO-------------------
FECHA int_fecha(int fecha_int){
    FECHA fecha;
    fecha.dia = fecha_int / 1000000;
    fecha.mes = (fecha_int / 10000) % 100;
    fecha.anio = fecha_int % 10000;
    fecha.entero=fecha_int;
  return fecha;
}

//-------------------DOCUMENTADON'T-------------------equisde
void lista_empleados(){
    FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL,*file=NULL;
    EMPLEADO empleado;
    int print=1;
    if((file_empleados=fopen("empleados.bin","rb+")) == NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    
    while(fread(&empleado, sizeof(empleado), 1, file_empleados)){
        if(print)printf("-----LISTA DE EMPLEADOS-----\n");
        print=0;
        printf("numero: %d  nombre: %30s\n",empleado.num_empleado,empleado.nombre);
        printf("proyecto asignado: %s\n",empleado.clave_proyecto);

        
    }
    cerrar_archivos();
}

//-------------------DOCUMENTADOn't-------------------
void lista_proyectos() {
    FILE *file_proyectos = NULL, *file_empleados = NULL, *file_nominas = NULL, *file = NULL;
    PROYECTO proyecto;
    int print = 1;

    if ((file_proyectos = fopen("proyectos.bin", "rb+")) == NULL) {
        printf("Error al abrir el archivo\n");
    }


    printf("\n%52s\n", "LISTA DE PROYECTOS");
    printf("╔══════════════════════════╦════════════════════════════════════════════════╗\n");


    printf("║ %-24s ║ %-46s ║\n", "Clave del Proyecto", "Nombre del Proyecto");
    printf("╠══════════════════════════╬════════════════════════════════════════════════╣\n");

    while (fread(&proyecto, sizeof(proyecto), 1, file_proyectos)) {
        print = 0;

        printf("║ %-24s ║ %-46s ║\n", proyecto.clave, proyecto.nombre);
    }


    printf("╚══════════════════════════╩════════════════════════════════════════════════╝\n");

    cerrar_archivos();
}


void lista_nominas(){
    FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
    NOMINA nomina;
    int print=1;
    if((file_nominas=fopen("nominas.bin","rb")) == NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    while(fread(&nomina, sizeof(nomina), 1, file_nominas)){
        if(print)printf("-----LISTA DE NOMINAS-----\n");
        print=0;
        printf("clave: %s\n",nomina.clave);
        printf("CURP: %s\n",nomina.CURP);
        printf("sueldo mensual: %f\n",nomina.sueldo_mensual);
        printf("mes: %d\n",nomina.mes);
        printf("anio: %d\n",nomina.anio);
        printf("horas: %d\n\n",nomina.horas);

    }
    cerrar_archivos();
}

void alta(){
    FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL,*file=NULL;
    PROYECTO proyecto;
    EMPLEADO empleado;
    if((file_proyectos=fopen("proyectos.bin","rb+")) == NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    if((file_empleados=fopen("empleados.bin","rb+")) == NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    while(fread(&proyecto, sizeof(proyecto), 1, file_proyectos)){
        if(!proyecto.estatus){
            proyecto.estatus=1;
            fseek(file_proyectos, -sizeof(proyecto), SEEK_CUR);
            fwrite(&proyecto, sizeof(proyecto), 1, file_proyectos);
        }  
    }
    while(fread(&empleado, sizeof(empleado), 1, file_empleados)){
        if(!empleado.estatus){
            empleado.estatus=1;
            fseek(file_empleados, -sizeof(empleado), SEEK_CUR);
            fwrite(&empleado, sizeof(empleado), 1, file_empleados);
        }
    }
    cerrar_archivos();
    clear_screen();
    printf("empleados y proyectos dados de alta\n");
    return;
}

//clave es el puntero en el cual vas a guardar el proyecto con clave validada
//modo 1:valida que la clave EXISTA en el archivo, para normas y empleados
//modo 2:valida que la clave NO EXISTA en el archivo, para registrar proyecto
//-------------------DOCUMENTADO-------------------
void validar_clave_proyecto(PROYECTO *proyecto, int modo){
    FILE *file_proyectos=NULL, *file_empleados=NULL, *file_nominas=NULL;
    char texto[20];
    int band=0;
    if((file_proyectos=fopen("proyectos.bin","rb")) == NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    lista_proyectos(); 
    printf("Ingrese la clave del proyecto: ");
    do{
        ingreso_string(texto,10,0,0);
        rewind(file_proyectos);
        band=0;
        while(fread(proyecto, sizeof(PROYECTO), 1, file_proyectos)){
            if(!strcmp(proyecto->clave,texto)){
                band++;
                break;
            }
        }
        if(modo==1){
            if(!band){
                printf( "ERROR: no se encontro la clave, ingrese nuevamente: ");
                band=1;
            }else band=0;
        }
        else{
            if(band)printf( "ERROR: la clave ingresada ya existe, ingrese nuevamente: ");
        }
    } while(band);
    strcpy(proyecto->clave,texto);
    cerrar_archivos();
    return;
}


//te da la fecha actual, en la estrucutra fecha


void fecha_actual(FECHA *fecha) {
    time_t t = time(NULL);
    struct tm tm_info;

#ifdef _WIN32
    // Use localtime_s on Windows
    if (localtime_s(&tm_info, &t) != 0) {
        // Handle error
        perror("localtime_s");
        return;
    }
#else
    // Use localtime_r on POSIX systems
    if (localtime_r(&t, &tm_info) == NULL) {
        // Handle error
        perror("localtime_r");
        return;
    }
#endif

    fecha->anio = tm_info.tm_year + 1900;  // años desde 1900
    fecha->mes = tm_info.tm_mon + 1;       // meses desde enero van del 0 al 11
    fecha->dia = tm_info.tm_mday;
}