# Birdtray para Thunderbird — X11 y Plasma Wayland

[English](README.md) · [Web](https://wonderskydive.github.io/birdtray/) · [Descargas](https://wonderskydive.github.io/birdtray/#downloads) · [Instalar con APT](https://wonderskydive.github.io/birdtray/#apt)

Birdtray muestra los mensajes sin leer de Thunderbird en la bandeja del sistema y permite ocultar o restaurar su ventana. Esta edición comunitaria funciona en **X11 y KDE Plasma Wayland** sin extensiones de Thunderbird.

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

Edición comunitaria de Birdtray para **Ubuntu 26.04 Resolute (amd64)**, compatible con **X11 y KDE Plasma Wayland**. Descarga el paquete Debian desde [Publicaciones](https://github.com/WonderSkydive/birdtray/releases/latest). La revisión actual del paquete es `1.14.0-5.resolute1`.

### Repositorio APT firmado

Para recibir actualizaciones mediante APT o Discover, [añade el repositorio comunitario](https://wonderskydive.github.io/birdtray/#apt). Este paso también sirve si ya instalaste el archivo `.deb`. Después, usa Discover o ejecuta

```bash
sudo apt update && sudo apt install --only-upgrade birdtray birdtray-archive-keyring
```

### Primera instalación mediante descarga directa

El `.deb` por sí solo no añade el repositorio APT. Si no lo añades, tendrás que descargar las nuevas versiones manualmente.

1. Instala Thunderbird si aún no lo tienes. Ábrelo y deja que sincronice al menos una vez para que Birdtray encuentre los índices de las carpetas.
2. Abre el archivo `birdtray_1.14.0-5.resolute1_amd64.deb` con Discover y pulsa **Instalar**. Si prefieres usar la terminal, ejecuta desde la carpeta de descargas:

   ```sh
   sudo apt install ./birdtray_1.14.0-5.resolute1_amd64.deb
   ```

3. Inicia **Birdtray** desde el menú de aplicaciones. Haz clic derecho sobre su icono en la bandeja del sistema y selecciona **Preferencias**. En la pestaña **Avanzado** de Birdtray, comprueba que **Línea de comando de Thunderbird** apunta al ejecutable. Cámbiala si Thunderbird está instalado en otra ubicación. Después, en **Birdtray → Preferencias → Supervisar**, selecciona las carpetas de Thunderbird que quieras vigilar.
4. En la pestaña **Ocultar**, elige si el icono de la bandeja debe ocultar o restaurar Thunderbird y si quieres ocultar su ventana al minimizarla.

### Actualizar una instalación existente (.deb)

Si Birdtray está abierto, ciérralo desde el menú de la bandeja. Si activaste el cierre de Thunderbird al salir, también se cerrará Thunderbird. Instala el nuevo paquete con Discover o con el comando anterior y vuelve a abrir Birdtray. Se reutilizarán tus preferencias.

## Novedades de la 1.14.0

La revisión **5** corrige un fallo ocasional de X11 por el que Thunderbird quedaba en la barra de tareas al minimizarse. Recupera el estado de ocultación después de restaurar la ventana por otra vía. La compilación de prueba se usó aproximadamente cinco días sin que el usuario observara de nuevo el fallo.

El control de ventanas en Plasma Wayland utiliza KWin. X11 sigue disponible y ambas sesiones usan el contador con la recuperación de la vigilancia de índices introducida en la edición comunitaria. Esta versión también actualiza la interfaz en inglés y español y los metadatos del paquete.

## Compilación y ayuda

Consulta [Compilar Birdtray](BUILD.es.md) para compilar, ejecutar las pruebas y generar el paquete. Para pedir ayuda, usa [Discusiones](https://github.com/WonderSkydive/birdtray/discussions). Si encuentras un fallo reproducible, indícalo en [Incidencias](https://github.com/WonderSkydive/birdtray/issues) con tu tipo de sesión y versión de Thunderbird.

## Créditos y licencia

WonderSkydive mantiene esta edición comunitaria, desarrollada a partir de [Birdtray 1.11.4](https://github.com/gyunaev/birdtray/tree/v1.11.4). La integración con KWin se inspiró en [stark1tty/birdtray-wayland](https://github.com/stark1tty/birdtray-wayland). Consulta los [créditos](CREDITS.md) y la [licencia GPLv3](LICENSE.txt).

## Apoyo al proyecto

Si quieres apoyar el trabajo realizado y el mantenimiento de esta edición comunitaria, puedes hacerlo aquí: [Support WonderSkydive](https://www.paypal.com/ncp/payment/KWEHYT4HDTARE)
