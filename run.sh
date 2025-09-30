#!/bin/bash

APP=${1:-helloworld}

# Configurar X11 para permitir conexiones desde el contenedor
export DISPLAY=:0
HOST_IP=$(ip route get 1 | awk '{print $7}')
xhost +$HOST_IP

# Ejecutar la aplicación dentro del contenedor
if [ "$APP" = "ephoto" ]; then
    docker-compose run --rm efl-dev ./src/ephoto/build/src/bin/ephoto
elif [ "$APP" = "e-settings" ]; then
    docker-compose run --rm efl-dev ./src/e-settings/build/src/bin/e-settings
else
    docker-compose run --rm efl-dev ./src/$APP/build/hello
fi