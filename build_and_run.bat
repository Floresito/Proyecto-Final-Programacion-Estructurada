@echo off
if not exist build mkdir build
cd build


echo Running CMake...
cmake -G "Unix Makefiles" ..
if errorlevel 1 (
    echo CMake configuration failed.
    pause
    exit /b %errorlevel%
)



rem Compila el proyecto
echo Compiling the project...
make
if errorlevel 1 (
    echo Compilation failed.
    pause
    exit /b %errorlevel%
)



rem Ejecuta el proyecto
echo Running the project...
if exist pia.exe (
    pia.exe
) else (
    echo "Compilation failed or executable not found."
)