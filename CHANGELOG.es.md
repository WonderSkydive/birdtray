[English](CHANGELOG.md) | **Español**

# Cambios

## 1.15.0 — revisión 1 — 2026-12-28

- Comprueba si hay actualizaciones desde la bandeja o Preferencias. La consulta diaria es opcional y viene desactivada en instalaciones nuevas.
- Birdtray consulta el canal de Ubuntu correspondiente y distingue las revisiones del paquete. No instala actualizaciones por su cuenta.
- La web permite elegir entre instalación independiente y con APT, con tamaño y SHA-256 de cada archivo.

## 1.14.0 — Ubuntu 26.10 Stonking (amd64) — 2026-12-22

- Añadimos las [descargas para Ubuntu 26.10](https://wonderskydive.github.io/birdtray/stonking.html#downloads) junto a las de Ubuntu 26.04 LTS. Ambas distribuciones utilizan Birdtray 1.14.0, revisión 5 del paquete. Se amplía la distribución sin cambios en las funciones de la aplicación.
- Compilamos `1.14.0-5.stonking1` para Ubuntu 26.10. El repositorio APT firmado cuenta ahora con dos canales independientes, `stonking` y `resolute`. Cada canal ofrece los paquetes de su versión de Ubuntu.
- Ampliamos la renovación automática de los índices y las comprobaciones de integridad a ambos canales.
- Ubuntu 26.10 superó las ocho pruebas automatizadas. También verificamos en [contenedores](https://github.com/WonderSkydive/birdtray/actions/runs/51187818806) la instalación, la actualización mediante APT de `+repo1` a `+repo2` y la desinstalación. Queda pendiente la prueba gráfica en un escritorio Plasma de Kubuntu 26.10.

## 1.14.0 — Ubuntu 26.04 LTS Resolute · Instalador con APT — 2026-12-22

- Añadimos un [instalador conjunto](https://wonderskydive.github.io/birdtray/#downloads) que instala Birdtray y configura el repositorio firmado. El paquete independiente sigue disponible y deja intactas las fuentes de APT.
- La primera actualización desde el repositorio pasa de `1.14.0-5.resolute1+repo1` a `1.14.0-5.resolute1+repo2` e instala la versión 2 de `birdtray-archive-keyring`. A partir de ahí, APT puede actualizar las claves públicas independientemente de Birdtray.
- Verificamos la instalación y la actualización mediante Discover en Kubuntu 26.04. Se conservaron las preferencias y siguieron funcionando el icono de la bandeja, el contador de mensajes sin leer y los controles de ventana de Thunderbird.

## 1.14.0 — Ubuntu 26.04 LTS Resolute · Repositorio firmado — 2026-12-21

- Publicamos la web bilingüe y el [repositorio APT firmado](https://wonderskydive.github.io/birdtray/apt/) para amd64, con instrucciones de configuración, actualización y retirada.
- Publicamos las fuentes correspondientes y las sumas SHA-256 junto a las descargas.

## 1.14.0 — Resolute — revisión de paquete 5 — 2026-12-10

Esta revisión mantiene la compatibilidad con **KDE Plasma Wayland y X11**. El control de ventanas mediante KWin en Wayland se incorporó el 17 de noviembre. La corrección de esta revisión afecta específicamente a X11.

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
