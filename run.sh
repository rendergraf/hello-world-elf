#!/bin/bash

APP=${1:-helloworld}

# Configurar X11 para permitir conexiones desde el contenedor
export DISPLAY=:0
xhost +192.168.1.250

# Ejecutar la aplicación dentro del contenedor
if [ "$APP" = "ephoto" ]; then
    docker-compose run --rm efl-dev ./src/ephoto/build/src/bin/ephoto
else
    docker-compose run --rm efl-dev ./src/$APP/build/hello
fi