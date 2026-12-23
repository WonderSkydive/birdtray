# Birdtray para Thunderbird — Edición comunitaria de WonderSkydive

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

Para 26.10 se han comprobado la instalación y la actualización en contenedores. La prueba gráfica en Plasma sigue pendiente. Las instrucciones siguientes corresponden a 26.04.

Edición comunitaria de Birdtray para **Ubuntu 26.04 Resolute (amd64)**, compatible con **X11 y KDE Plasma Wayland**.

### [Descargar Birdtray + repositorio APT (.deb)](https://wonderskydive.github.io/birdtray/downloads/r5/birdtray_1.14.0-5.resolute1%2Brepo1_amd64.deb) · Recomendado

Este paquete instala Birdtray y añade el repositorio firmado de la edición comunitaria. Si ya tienes el repositorio activo, actualiza desde Discover.

1. Cierra Birdtray si está abierto. Abre el archivo +repo1 con Discover y pulsa Instalar.
2. En Discover, abre Actualizaciones y pulsa Refrescar. Si no aparece Birdtray, vuelve a abrir Discover.
3. Aplica la actualización a +repo2 junto con birdtray-archive-keyring. Este paquete mantiene al día la clave pública. Después, inicia Birdtray.

[Instalación manual con APT](https://wonderskydive.github.io/birdtray/#manual) · [Actualizar y desinstalar](https://wonderskydive.github.io/birdtray/#update)

### [Descargar solo Birdtray (.deb)](https://github.com/WonderSkydive/birdtray/releases/download/v1.14.0/birdtray_1.14.0-5.resolute1_amd64.deb)

Instalación independiente. No añade el repositorio. Descarga cada nueva versión manualmente. Abre el paquete con Discover o ejecuta desde la carpeta de descargas

```bash
sudo apt install ./birdtray_1.14.0-5.resolute1_amd64.deb
```

[Código fuente](https://github.com/WonderSkydive/birdtray/releases/download/v1.14.0/birdtray-1.14.0-resolute-r5-sources.tar.gz) · [Empaquetado APT](https://wonderskydive.github.io/birdtray/apt/sources/birdtray-1.14.0-r5-apt-sources.tar.gz) · [SHA-256](https://wonderskydive.github.io/birdtray/downloads/r5/SHA256SUMS-r5) · [Firma](https://wonderskydive.github.io/birdtray/downloads/r5/SHA256SUMS-r5.asc)

### Configuración inicial para ambas opciones

1. Instala Thunderbird si aún no lo tienes. Ábrelo y deja que sincronice al menos una vez para que Birdtray encuentre los índices de las carpetas.
2. Inicia **Birdtray** desde el menú de aplicaciones. Haz clic derecho sobre su icono en la bandeja del sistema y selecciona **Preferencias**. En la pestaña **Avanzado** de Birdtray, comprueba que **Línea de comando de Thunderbird** apunta al ejecutable. Cámbiala si Thunderbird está instalado en otra ubicación. Después, en **Birdtray → Preferencias → Supervisar**, selecciona las carpetas de Thunderbird que quieras vigilar.
3. En la pestaña **Ocultar**, elige si el icono de la bandeja debe ocultar o restaurar Thunderbird y si quieres ocultar su ventana al minimizarla.

### Actualizar una instalación existente (.deb)

Si Birdtray está abierto, ciérralo desde el menú de la bandeja. Si activaste el cierre de Thunderbird al salir, también se cerrará Thunderbird. Instala el nuevo paquete con Discover o con el comando anterior y vuelve a abrir Birdtray. Se reutilizarán tus preferencias.

## Novedades de la 1.14.0

La revisión **5** corrige un fallo ocasional de X11 por el que Thunderbird quedaba en la barra de tareas al minimizarse. Recupera el estado de ocultación después de restaurar la ventana por otra vía. La compilación de prueba se usó aproximadamente cinco días sin que el usuario observara de nuevo el fallo.

El control de ventanas en Plasma Wayland utiliza KWin. X11 sigue disponible y ambas sesiones usan el contador con la recuperación de la vigilancia de índices introducida en la edición comunitaria. Esta versión también actualiza la interfaz en inglés y español y los metadatos del paquete.

## Compilación y ayuda

Consulta [Compilar Birdtray](BUILD.es.md) para compilar, ejecutar las pruebas y generar el paquete. Para pedir ayuda, usa [Discusiones](https://github.com/WonderSkydive/birdtray/discussions). Si encuentras un fallo reproducible, indícalo en [Incidencias](https://github.com/WonderSkydive/birdtray/issues) con tu tipo de sesión y versión de Thunderbird.

## Créditos y licencia

La integración con KWin se inspiró en [stark1tty/birdtray-wayland](https://github.com/stark1tty/birdtray-wayland). Consulta los [créditos](CREDITS.md) y la [licencia GPLv3](LICENSE.txt).

## Apoyo al proyecto

Si quieres apoyar el trabajo realizado y el mantenimiento de esta edición comunitaria, puedes hacerlo aquí: [Support WonderSkydive](https://www.paypal.com/ncp/payment/KWEHYT4HDTARE)
