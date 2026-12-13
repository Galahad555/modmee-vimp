# Modmee para vimp (fork)

Este repositorio es una copia (fork) de [Modmee Character Editor](https://github.com/Modmee/modmee-character-editor),
licencia GPL-3.0-or-later, con un solo agregado: una interfaz para otros mods (`modmee_ext`, en
`source/src/vimp_ext.inc` y al final de `source/src/plugin.cpp`).

La usa [vimp](https://github.com/Galahad555/vimp), el multijugador por LAN para VISE, para que el cuerpo que armas
en Modmee (tamano, color de piel y los sliders del cuerpo) se vea tambien en tu copia en las pantallas de los demas.
Todo lo demas es Modmee tal cual.

## Instalar

1. Instala Modmee como siempre (su `plugins` al lado de `vise_core.dll`).
2. Reemplaza `plugins\modmee.asi` y `plugins\modmee_core\modmee_core.dll` por los de este zip.
3. Tus personajes guardados y tu configuracion de Modmee se mantienen.

## Creditos

- Modmee Character Editor: los autores de Modmee (ver `NOTICE.md`).
- Incluye trabajo de **KLVS and Z-ROX** (ver `NOTICE-Z-ROX.md`).
- Interfaz para vimp: proyecto vimp.

Licencia: GPL-3.0-or-later (ver `LICENSE`). El codigo fuente completo esta en este repositorio.
