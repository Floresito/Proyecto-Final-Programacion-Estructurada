#include <stdio.h>
#include <string.h>
#include "funciones_utiles.h"
void menu_principal();
typedef struct login
{
    int usuario;
    char contrasena[10];
    int estado;
} USUARIO;

int login(){
    USUARIO user;
    FILE *usr;
    int usuario, bandera = 0;
    char contrasena[10];
    usr = fopen("usuarios.data", "rb");
    if(usr == NULL){
        printf("Error al abrir el archivo");
    }

    do{
        printf("Ingresa el usuario: ");
        scanf("%i",&usuario);
        printf("Ingresa contrasena: ");
        scanf("%s",contrasena);
        rewind(usr);
        while (!feof(usr))
        {
            if(fread(&user, sizeof(USUARIO), 1, usr) == 1){
                //printf("--> %i %s \n", user.usuario, user.contrasena);
                if(usuario != user.usuario){
                    printf("%s","¡Nombre de usuario o   contraseña invalido, intente de nuevo!!!");
                    bandera++;
                    break;
                }

                if(strcmp(contrasena, user.contrasena) != 0){
                    printf("%s","¡Nombre de usuario o   contraseña invalido, intente de nuevo!!!");
                    bandera++;
                    break;
                }

                if(user.estado == 0) {
                    printf("Usuario bloqueado. Favor de                                 contactar al administrador del                                 sistema");
                    return 0;
                }
                menu_principal();

                return 0;
            }
        }

    }while(bandera <3);

    printf("Ha superado el limite de 3 fallos, bloqueando el usuario...");
    user.estado = 0;

    return 0;
}
