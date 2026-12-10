[English](CHANGELOG.md) | **Español**

# Cambios

## 1.14.0 — Resolute — revisión de paquete 5 — 2026-12-10

- Recupera la ocultación automática en X11 después de restaurar Thunderbird por otra vía.
- Comprueba el estado visible de la ventana para actualizar el estado de ocultación guardado.
- Añade una prueba simulada que falla con la implementación anterior.
- Superadas las ocho pruebas automatizadas. La compilación de prueba se usó aproximadamente cinco días en Kubuntu X11 sin que el usuario observara de nuevo el fallo.

## 1.14.0 — Resolute — 2026-11-17

- Añade el control de ventanas de Thunderbird en KDE Plasma Wayland y conserva X11.
- Actualiza los textos en inglés y español, los enlaces de ayuda y los metadatos del paquete.

## 1.13.0 — Resolute / X11 — 2026-11-02

Publicación comunitaria basada en Birdtray v1.11.4, commit `7261ff0`.

- Recuperación de rutas perdidas de QFileSystemWatcher al sustituir o borrar índices.
- Relectura de recuperación cada 30 segundos cuando el intervalo del usuario es cero.
- Agrupación de cambios con espera acotada durante escrituras continuas.
- Vigilante asociado al hilo del monitor y parada de temporizadores en ese hilo.
- Retirada de rutas desconfiguradas y límite de conversión de intervalos.
- Prueba de regresión del monitor con doce comprobaciones.
- Empaquetado Debian como `birdtray`, con rutas y configuración habituales.
- Versión y Acerca de identificados como edición comunitaria Resolute / X11.

Las correcciones funcionales son las de la edición 1.12.0 que se ha probado en
Kubuntu 26.04. Esta publicación cambia numeración y documentación, conservando
el comportamiento del monitor.

Versión interna Debian: `1.13.0-1~resolute1`.
Nombre del archivo: `birdtray_1.13.0-1.resolute1_x11_amd64.deb`.

### Limitación comprobada

Thunderbird puede mostrar un contador en pantalla distinto del persistido en su
índice local después de reanudar. Birdtray refleja el contador del índice; abrir
la carpeta en Thunderbird corrigió la diferencia en el caso investigado.
