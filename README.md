# Sistema de Gestión de Proyectos y Nóminas

## Descripción del Proyecto

Este es un **Sistema de Gestión Integral** desarrollado en C que permite administrar proyectos, empleados y nóminas de una organización. El proyecto fue desarrollado como trabajo final de la materia de Programación Estructurada, implementando conceptos fundamentales de programación en C.

El sistema permite:
- Registrar y gestionar proyectos con fechas de inicio y fin
- Dar de alta, baja y modificar empleados
- Calcular y generar nóminas mensuales
- Generar reportes detallados de proyectos, empleados y pagos
- Validación de datos (CURP, correos, fechas, etc.)
- Almacenamiento persistente mediante archivos binarios

## Aprendizajes Obtenidos

Durante el desarrollo de este proyecto, se aplicaron y reforzaron los siguientes conceptos de programación estructurada en C:

### Conceptos Fundamentales
- **Estructuras de datos (structs)**: Definición de estructuras complejas como `EMPLEADO`, `PROYECTO`, `NOMINA`, `FECHA` y `DIRECCION`
- **Manejo de archivos binarios**: Lectura y escritura de datos persistentes usando `fopen`, `fread`, `fwrite`, `fclose`
- **Punteros y referencias**: Uso intensivo de punteros para manipular estructuras y archivos
- **Funciones y modularización**: Separación del código en múltiples archivos (.c) con cabeceras (.h)

### Validación de Datos
- Implementación de validaciones personalizadas para:
  - CURP (Clave Única de Registro de Población)
  - Correos electrónicos usando expresiones regulares
  - Fechas con verificación de días válidos por mes
  - Números de teléfono
  - Claves de proyectos únicas

### Manejo de Errores
- Control de errores al abrir archivos
- Validación de entradas del usuario
- Manejo de casos excepcionales (ej: empleados menores de edad)

### Sistema de Archivos
- Creación automática de directorios (`mkdir`)
- Gestión de carpetas para organizar nóminas y proyectos
- Persistencia de datos mediante archivos binarios

### Macros y Preprocesador
- Uso de macros para simplificar validaciones repetitivas
- Definiciones de constantes
- Inclusión condicional de código

### Buenas Prácticas
- Código modular y reutilizable
- Separación de lógica de negocio por módulos
- Uso de funciones auxiliares (`funciones_utiles.c`)
- Sistema de menús jerárquicos

## Tecnologías Utilizadas

- **Lenguaje**: C (C11 Standard)
- **Sistema de Build**: CMake 3.22+
- **Compilador**: GCC (a través de MinGW/MSYS2 en Windows)
- **Control de versiones**: Git

## Estructura del Proyecto

```
Proyecto-Final-Programacion-Estructurada/
│
├── main.c                    # Punto de entrada del programa
├── menu.c                    # Sistema de menús principales
├── empleados.c               # Gestión de empleados
├── proyectos.c               # Gestión de proyectos
├── nominas.c                 # Cálculo y gestión de nóminas
├── reportes.c                # Generación de reportes
├── login.c                   # Sistema de autenticación
├── login_append.c            # Agregar usuarios al sistema
├── funciones_utiles.c        # Funciones auxiliares y validaciones
├── funciones_utiles.h        # Declaraciones de estructuras y funciones
│
├── CMakeLists.txt            # Configuración de CMake
├── build_and_run.bat         # Script para compilar y ejecutar (Windows)
│
├── empleados.bin             # Base de datos de empleados (generado)
├── proyectos.bin             # Base de datos de proyectos (generado)
├── nominas.bin               # Base de datos de nóminas (generado)
│
├── Nominas/                  # Carpeta con reportes de nóminas (generado)
├── Proyectos/                # Carpeta con reportes de proyectos (generado)
└── build/                    # Archivos de compilación (generado)
```

## Requisitos Previos

### Windows

Para ejecutar este proyecto en Windows, necesitas:

1. **CMake** (versión 3.22 o superior)
   - Descargar desde: https://cmake.org/download/
   - Asegúrate de agregar CMake al PATH durante la instalación

2. **MinGW-w64 o MSYS2** (para compilador GCC y herramientas Unix)
   - **Opción 1 - MSYS2 (Recomendado)**:
     - Descargar desde: https://www.msys2.org/
     - Después de instalar, abrir MSYS2 y ejecutar:
       ```bash
       pacman -S mingw-w64-x86_64-gcc
       pacman -S mingw-w64-x86_64-make
       ```
     - Agregar al PATH: `C:\msys64\mingw64\bin` y `C:\msys64\usr\bin`
   
   - **Opción 2 - MinGW**:
     - Descargar desde: http://mingw-w64.org/
     - Agregar al PATH la carpeta `bin` de MinGW

3. **Make** (normalmente incluido con MinGW/MSYS2)

### Verificar Instalación

Abre PowerShell o CMD y ejecuta:

```powershell
cmake --version
gcc --version
make --version
```

Si todos los comandos funcionan, estás listo para compilar el proyecto.

## Instalación

1. **Clonar el repositorio** (o descargar el código):
   ```powershell
   git clone <url-del-repositorio>
   cd Proyecto-Final-Programacion-Estructurada
   ```

2. **Compilar el proyecto**:
   
   Puedes usar el script automatizado o compilar manualmente:

   ### Opción A: Usando el script `build_and_run.bat` (Recomendado)
   
   Simplemente ejecuta:
   ```powershell
   .\build_and_run.bat
   ```
   
   Este script automáticamente:
   - Crea la carpeta `build/` si no existe
   - Configura el proyecto con CMake
   - Compila el código con Make
   - Ejecuta el programa `pia.exe`

   ### Opción B: Compilación Manual
   
   ```powershell
   # Crear y entrar al directorio de build
   mkdir build
   cd build
   
   # Configurar con CMake
   cmake -G "Unix Makefiles" ..
   
   # Compilar
   make
   
   # Ejecutar
   .\pia.exe
   ```

## Cómo Usar el Programa

### Ejecución

Una vez compilado, puedes ejecutar el programa de las siguientes formas:

1. **Usando el script** (compila y ejecuta):
   ```powershell
   .\build_and_run.bat
   ```

2. **Ejecutando directamente** (si ya está compilado):
   ```powershell
   .\build\pia.exe
   ```

### Navegación por el Sistema

El programa presenta un menú principal con las siguientes opciones:

```
-----MENU PRINCIPAL-----
1. Proyectos
2. Empleados
3. Nómina
4. Reportes
5. Salir
```

#### 1. Menú de Proyectos
- **Registrar proyecto**: Crear un nuevo proyecto con clave única, nombre, monto y fechas
- **Listar proyectos**: Ver todos los proyectos registrados
- **Consultar proyecto**: Buscar un proyecto específico por clave
- **Modificar proyecto**: Actualizar información de un proyecto existente
- **Dar de baja proyecto**: Desactivar un proyecto

#### 2. Menú de Empleados
- **Registrar empleado**: Dar de alta un nuevo empleado
  - Asignar a un proyecto existente
  - Ingresar datos personales (nombre, CURP, fecha de nacimiento)
  - Validación de mayoría de edad (18+ años)
  - Datos de contacto (correo, teléfono)
  - Dirección completa
  - Perfil y tarifa mensual
- **Listar empleados**: Ver todos los empleados registrados
- **Consultar empleado**: Buscar empleado por número
- **Modificar empleado**: Actualizar datos de un empleado
- **Dar de baja empleado**: Desactivar un empleado

#### 3. Sistema de Nómina
- Generar nóminas mensuales
- Registrar horas trabajadas
- Calcular sueldos automáticamente
- Guardar nóminas en archivos de texto

#### 4. Reportes
- **Reporte de proyectos**: Lista completa de proyectos con detalles
- **Reporte de empleados**: Lista de empleados por proyecto
- **Reporte de nóminas**: Historial de pagos realizados
- Los reportes se guardan en las carpetas `Proyectos/` y `Nominas/`

### Funciones Especiales

- **Salida rápida**: En cualquier momento puedes escribir `*` para regresar al menú principal
- **Validación automática**: El sistema valida todos los datos ingresados
- **Persistencia**: Todos los datos se guardan automáticamente en archivos binarios

## Archivos Generados

El programa crea automáticamente los siguientes archivos y carpetas:

- `empleados.bin`: Base de datos binaria de empleados
- `proyectos.bin`: Base de datos binaria de proyectos
- `nominas.bin`: Base de datos binaria de nóminas
- `Nominas/`: Carpeta con reportes de nómina en formato texto
- `Proyectos/`: Carpeta con reportes de proyectos en formato texto

## Notas Importantes

1. **Sistema de Login**: El código incluye un sistema de autenticación (`login.c`), pero está comentado en el `main.c` para facilitar el desarrollo. Para habilitarlo, descomentar las líneas correspondientes.

2. **Usuario inicial**: Para crear el primer usuario administrador, descomentar la línea `login_append();` en `main.c` la primera vez.

3. **Validaciones**:
   - La CURP debe tener 18 caracteres
   - Los empleados deben ser mayores de 18 años
   - Los correos electrónicos deben tener formato válido
   - Las claves de proyecto son únicas y no se pueden repetir

4. **Fechas**: El sistema usa un formato especial donde las fechas se guardan como enteros para facilitar comparaciones.

## Solución de Problemas

### Error: "CMake not found"
- Asegúrate de haber instalado CMake y agregado al PATH
- Reinicia PowerShell después de instalar

### Error: "gcc not found" o "make not found"
- Verifica que MinGW/MSYS2 esté instalado correctamente
- Asegúrate de agregar la carpeta `bin` al PATH del sistema
- En MSYS2: usa `mingw64\bin` y `usr\bin`

### Error al compilar: "cannot find -lregex"
- Asegúrate de tener todas las bibliotecas de MinGW instaladas

### El programa no guarda datos
- Verifica que tienes permisos de escritura en la carpeta del proyecto
- Los archivos `.bin` deben crearse automáticamente

### Problema con caracteres especiales
- Asegúrate de usar la codificación correcta en la terminal
- En PowerShell: `[Console]::OutputEncoding = [System.Text.Encoding]::UTF8`

## Autores

Proyecto desarrollado como parte del curso de **Programación Estructurada**.

## Licencia

Este proyecto es de uso académico y educativo.
