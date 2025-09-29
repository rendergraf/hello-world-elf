#!/bin/bash

APP=${1:-helloworld}

# Compilar la aplicación dentro del contenedor
docker-compose run --rm efl-dev sh -c "cd src/$APP && meson build && ninja -C build"