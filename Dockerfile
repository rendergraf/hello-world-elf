# Usar Debian sid como base
FROM debian:sid

# Instalar EFL y herramientas de build desde repos oficiales
RUN apt-get update && apt-get install -y \
    build-essential \
    meson \
    ninja-build \
    pkg-config \
    libefl-all-dev \
    x11-apps \
    git \
    && rm -rf /var/lib/apt/lists/*

# Establecer directorio de trabajo
WORKDIR /workspace

# Comando por defecto
CMD ["/bin/bash"]