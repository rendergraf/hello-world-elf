#!/bin/bash

# Configurar X11 para permitir conexiones desde el contenedor
export DISPLAY=:0
xhost +192.168.1.250

# Ejecutar la aplicación dentro del contenedor
docker-compose run --rm efl-dev ./build/hello