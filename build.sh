#!/bin/bash

# Compilar la aplicación dentro del contenedor
docker-compose run --rm efl-dev sh -c "meson build && ninja -C build"