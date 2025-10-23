
#ifndef FUNCIONES_UTILES_H
#define FUNCIONES_UTILES_H


// Declaración de los meses
extern char *meses[];
extern int total_empleados;
extern int total_proyectos;
// Definición de la estructura FECHA
//entero guarda la fecha en su forma entera, lol
//-------------------DOCUMENTADO-------------------
typedef struct {
    int dia;
    int mes;
    int anio;
    int entero;
} FECHA;

//-------------------DOCUMENTADO-------------------
typedef struct direccion {
  char calle[31];
  char colonia[31];
  int numero_casa;
  int cp;
  char municipio[31];
} DIRECCION;

//-------------------DOCUMENTADO-------------------
typedef struct empleados{
    char clave_proyecto[11];
    int num_empleado;
    char nombre[21];
    char curp[19];
    int fecha_nacimiento;
    char correo[31];
    char telefono[11];
    int perfil;  
    float tarifa_mensual;
    DIRECCION direccion;
    int estatus;
} EMPLEADO;

//-------------------DOCUMENTADO-------------------
typedef struct {
    char clave[11];
    char nombre[31];
    float monto;
    float nomina;
    int inicio;
    int fin;
    int estatus;
}PROYECTO;

//-------------------DOCUMENTADO-------------------
typedef struct{
    char clave[11];
    char CURP[19];
    int mes;
    int anio;
    int horas;
    float sueldo_mensual;
}NOMINA;

extern int regresar_menu;
extern int total_proyectos;
extern int total_empleados;
#define caracter_salida "*"



//-------------------DOCUMENTADO-------------------
//imaginate haber hecho todo esto nomas pq el señorito queria lo del "*"
#define ingreso_entero(puntero){\
    validar_entero(puntero);\
    checar_corte();\
}
#define ingreso_flotante(puntero){\
    validar_flotante(puntero);\
    checar_corte();\
}
#define ingreso_string(puntero,longitud,exactitud,espacios){\
    validar_string(puntero,longitud,exactitud,espacios);\
    checar_corte();\
}
#define validar_clave(puntero,modo){\
    validar_clave_proyecto(puntero,modo);\
    checar_corte();\
}
#define ingreso_fecha(puntero,modo){\
    validar_fecha(puntero,modo);\
    checar_corte();\
}

#define cerrar_archivos(){\
    if(file_proyectos){\
        fclose(file_proyectos);\
        }\
    if(file_empleados){\
        fclose(file_empleados);\
        }\
        if(file_nominas){\
        fclose(file_nominas);\
        }\
}

#define checar_corte(){\
    if(regresar_menu){\
        cerrar_archivos();\
        return;\
    }\
}
// Declaración de funciones
void validar_flotante();
void validar_entero();
void validar_string();
void validar_fecha();
void validar_clave_proyecto();
FECHA int_fecha();
void registro_empleado();
int max_dia_mes();
void fecha_actual();
void clear_screen();
//se van a quitar al final I think
void lista_proyectos();
void lista_empleados();
void alta();
void lista_nominas();
#endif 

//cosas que cambiaron

// hay una funcion para moverte entre directorios

//cosas que faltan
//carpetas

//color y texto bonito if possible

