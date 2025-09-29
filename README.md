# Entorno de Desarrollo EFL con Docker

Este proyecto configura un entorno de desarrollo para aplicaciones EFL (Enlightenment Foundation Libraries) usando Docker. Permite editar el código en macOS con tu editor favorito (como VS Code) y compilar/ejecutar la aplicación dentro de un contenedor Linux, con la interfaz gráfica redirigida a macOS vía XQuartz.

## Requisitos

- Docker Desktop instalado en macOS
- XQuartz instalado para redirigir la salida gráfica X11

## Configuración Inicial

1. **Instalar XQuartz**:

   - Descarga e instala XQuartz desde https://www.xquartz.org/
   - Abre XQuartz y ve a XQuartz > Preferences > Security
   - Marca la opción "Allow connections from network clients"
   - Reinicia XQuartz

2. **Permitir conexiones desde Docker**:

   - Abre XQuartz desde Applications > Utilities > XQuartz (debe aparecer en la barra de menú)
   - Abre una terminal en macOS y ejecuta: `xhost +local:docker`
   - Si `xhost` no se encuentra, usa: `/opt/X11/bin/xhost +local:docker`
   - Si obtienes "unable to open display", verifica que XQuartz esté completamente abierto y ejecutándose
   - Esto permite que el contenedor Docker acceda al servidor X11

3. **Construir la imagen Docker**:
   - En la raíz del proyecto, ejecuta: `docker-compose build`
   - Esto creará la imagen con Debian, EFL y todas las dependencias

## Uso

1. **Editar el código**:

   - Edita los archivos en `src/` usando VS Code u otro editor en macOS
   - Los cambios se reflejan automáticamente en el contenedor vía el volumen montado

2. **Compilar la aplicación**:

   - Ejecuta: `./build.sh`
   - Esto compila la app usando Meson y Ninja dentro del contenedor

3. **Ejecutar la aplicación**:
   - Ejecuta: `./run.sh`
   - La ventana gráfica aparecerá en tu Mac a través de XQuartz

## Estructura del Proyecto

- `Dockerfile`: Define la imagen base con Debian, EFL y herramientas de build
- `docker-compose.yml`: Configura el contenedor, volúmenes y variables de entorno para X11
- `src/main.c`: Código fuente de la aplicación de ejemplo (Hello World)
- `meson.build`: Configuración de build para Meson
- `build.sh`: Script para compilar la aplicación
- `run.sh`: Script para ejecutar la aplicación
- `README.md`: Esta documentación

## Desarrollo

Para desarrollar tu propia aplicación EFL:

- Modifica `src/main.c` o agrega más archivos fuente
- Actualiza `meson.build` si es necesario
- Ejecuta `./build.sh` para compilar
- Ejecuta `./run.sh` para probar

El contenedor incluye todas las librerías EFL necesarias, por lo que puedes usar cualquier funcionalidad de EFL en tu código.

## Notas

- Asegúrate de que XQuartz esté ejecutándose antes de intentar ejecutar aplicaciones gráficas
- Si hay problemas con X11, verifica que `xhost +local:docker` se haya ejecutado y que XQuartz permita conexiones de red
- El contenedor usa Debian como base, por lo que el comportamiento es idéntico a un sistema Linux real
