# Birdtray para Thunderbird — Edición comunitaria de WonderSkydive

![Versión 1.15.0](https://img.shields.io/badge/Versi%C3%B3n-1.15.0-00796b) ![APT 26.04 442.7 KiB](https://img.shields.io/badge/APT%2026.04-442.7%20KiB-365d91) ![Licencia GPLv3](https://img.shields.io/badge/Licencia-GPLv3-00796b) ![GitHub](https://img.shields.io/github/last-commit/WonderSkydive/birdtray/main) [![Descargas DEB](https://img.shields.io/endpoint?url=https%3A%2F%2Fraw.githubusercontent.com%2FWonderSkydive%2Fbirdtray%2Fbirdtray-stats%2Fdownloads.json&label=Descargas%20DEB)](https://github.com/WonderSkydive/birdtray/releases)

[English](README.md) · [Web](https://wonderskydive.github.io/birdtray/) · [Descargas](https://wonderskydive.github.io/birdtray/#downloads) · [Instalar con APT](https://wonderskydive.github.io/birdtray/#apt)

Birdtray muestra los mensajes sin leer de Thunderbird en la bandeja del sistema y permite ocultar o restaurar su ventana. Esta edición comunitaria funciona en **X11 y KDE Plasma Wayland** sin extensiones de Thunderbird.

**WonderSkydive** mantiene esta edición a partir de [Birdtray 1.11.4 de George Yunaev y sus colaboradores](https://github.com/gyunaev/birdtray/tree/v1.11.4). Las versiones [1.13.0 y 1.14.0](CHANGELOG.es.md) forman parte de la misma edición comunitaria y siguen una numeración propia.

## Funciones

- Supervisa las carpetas que elijas y muestra el contador en distintos colores según la cuenta.
- Anima el icono al llegar correo nuevo y permite aplazar las notificaciones.
- Oculta y restaura Thunderbird desde la bandeja. También puede ocultarlo al minimizarlo.
- Puede iniciar Thunderbird junto con Birdtray, reabrirlo desde la bandeja o cerrarlo al salir de Birdtray.
- Permite personalizar el icono y redactar mensajes a partir de plantillas.

## Captura de pantalla

[![Preferencias de Birdtray 1.14.0 en KDE Plasma](https://wonderskydive.github.io/birdtray/assets/birdtray-general.png)](https://wonderskydive.github.io/birdtray/#features)

Bandeja del sistema · ![0](https://wonderskydive.github.io/birdtray/assets/birdtray-tray-empty.png) Sin mensajes pendientes · ![3](https://wonderskydive.github.io/birdtray/assets/birdtray-tray.png) 3 mensajes sin leer

## Descarga e instalación

Elige el paquete para tu versión de Ubuntu. [26.04 LTS · Resolute](https://wonderskydive.github.io/birdtray/index.html#downloads) · [26.10 · Stonking](https://wonderskydive.github.io/birdtray/stonking.html#downloads)

Las instrucciones siguientes corresponden a Ubuntu 26.04.

Edición comunitaria de Birdtray para **Ubuntu 26.04 LTS y 26.10 (amd64)**, compatible con **X11 y KDE Plasma Wayland**.

### [Descargar Birdtray + repositorio APT (.deb)](https://github.com/WonderSkydive/birdtray/releases/download/v1.15.0/birdtray_1.15.0-1.resolute1%2Brepo1_amd64.deb) · Recomendado

Este paquete instala Birdtray y añade el repositorio firmado de la edición comunitaria. Si ya tienes el repositorio activo, actualiza desde Discover.

1. Cierra Birdtray si está abierto. Abre el archivo +repo1 con Discover y pulsa Instalar.
2. En Discover, abre Actualizaciones y pulsa Refrescar. Si no aparece Birdtray, vuelve a abrir Discover.
3. Aplica la actualización a +repo2 junto con birdtray-archive-keyring. Este paquete mantiene al día la clave pública. Después, inicia Birdtray.

[Instalación manual con APT](https://wonderskydive.github.io/birdtray/#manual) · [Actualizar y desinstalar](https://wonderskydive.github.io/birdtray/#update)

### [Descargar solo Birdtray (.deb)](https://github.com/WonderSkydive/birdtray/releases/download/v1.15.0/birdtray_1.15.0-1.resolute1_amd64.deb)

Instalación independiente. No añade el repositorio. Descarga cada nueva versión manualmente. Abre el paquete con Discover o ejecuta desde la carpeta de descargas

```bash
sudo apt install ./birdtray_1.15.0-1.resolute1_amd64.deb
```

[Código fuente](https://wonderskydive.github.io/birdtray/downloads/1.15.0-1/resolute/birdtray-1.15.0-resolute-r1-sources.tar.gz) · [Empaquetado APT](https://wonderskydive.github.io/birdtray/downloads/1.15.0-1/resolute/birdtray-1.15.0-resolute-r1-apt-sources.tar.gz) · [SHA-256](https://wonderskydive.github.io/birdtray/downloads/1.15.0-1/resolute/SHA256SUMS) · [Firma](https://wonderskydive.github.io/birdtray/downloads/1.15.0-1/resolute/SHA256SUMS.asc)

### Configuración inicial para ambas opciones

1. Instala Thunderbird si aún no lo tienes. Ábrelo y deja que sincronice al menos una vez para que Birdtray encuentre los índices de las carpetas.
2. Inicia **Birdtray** desde el menú de aplicaciones. Haz clic derecho sobre su icono en la bandeja del sistema y selecciona **Preferencias**. En la pestaña **Avanzado** de Birdtray, comprueba que **Línea de comando de Thunderbird** apunta al ejecutable. Cámbiala si Thunderbird está instalado en otra ubicación. Después, en **Birdtray → Preferencias → Supervisar**, selecciona las carpetas de Thunderbird que quieras vigilar.
3. En la pestaña **Ocultar**, elige si el icono de la bandeja debe ocultar o restaurar Thunderbird y si quieres ocultar su ventana al minimizarla.

### Actualizar una instalación existente (.deb)

Si Birdtray está abierto, ciérralo desde el menú de la bandeja. Si activaste el cierre de Thunderbird al salir, también se cerrará Thunderbird. Instala el nuevo paquete con Discover o con el comando anterior y vuelve a abrir Birdtray. Se reutilizarán tus preferencias.

## Novedades de la 1.15.0 · revisión 1

- Comprueba si hay actualizaciones desde la bandeja o Preferencias. La consulta diaria es opcional y viene desactivada en instalaciones nuevas.
- Birdtray consulta el canal de Ubuntu correspondiente y distingue las revisiones del paquete. No instala actualizaciones por su cuenta.
- La web permite elegir entre instalación independiente y con APT, con tamaño y SHA-256 de cada archivo.

## Compilación y ayuda

Consulta [Compilar Birdtray](BUILD.es.md) para compilar, ejecutar las pruebas y generar el paquete. Para pedir ayuda, usa [Discusiones](https://github.com/WonderSkydive/birdtray/discussions). Si encuentras un fallo reproducible, indícalo en [Incidencias](https://github.com/WonderSkydive/birdtray/issues) con tu tipo de sesión y versión de Thunderbird.

## Créditos y licencia

La integración con KWin se inspiró en [stark1tty/birdtray-wayland](https://github.com/stark1tty/birdtray-wayland). Consulta los [créditos](CREDITS.md) y la [licencia GPLv3](LICENSE.txt).

## Apoyo al proyecto

Si quieres apoyar el trabajo realizado y el mantenimiento de esta edición comunitaria, puedes hacerlo aquí: [Support WonderSkydive](https://www.paypal.com/ncp/payment/KWEHYT4HDTARE)
