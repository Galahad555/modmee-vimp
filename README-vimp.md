# Modmee for vimp (fork)

This repository is a fork of [Modmee Character Editor](https://github.com/Modmee/modmee-character-editor),
licensed GPL-3.0-or-later, with a single addition: an interface for other mods (`modmee_ext`, in
`source/src/vimp_ext.inc` and at the end of `source/src/plugin.cpp`).

[vimp](https://github.com/Galahad555/vimp), the LAN multiplayer mod for VISE, uses it so that the body you build
in Modmee (size, skin colour and the body sliders) also shows on your copy on the other players' screens.
Everything else is Modmee as it is.

## Install

1. Install Modmee as usual (its `plugins` next to `vise_core.dll`).
2. Replace `plugins\modmee.asi` and `plugins\modmee_core\modmee_core.dll` with the ones from this zip.
3. Your saved characters and your Modmee settings are kept.

## Credits

- Modmee Character Editor: the Modmee authors (see `NOTICE.md`).
- Includes work by **KLVS and Z-ROX** (see `NOTICE-Z-ROX.md`).
- Interface for vimp: the vimp project.

License: GPL-3.0-or-later (see `LICENSE`). The complete source code is in this repository.

---

**Español:** este fork de Modmee agrega una conexión para [vimp](https://github.com/Galahad555/vimp), así el cuerpo
que armás en Modmee se ve en tu copia en las pantallas de los demás. Para instalarlo, instalá Modmee como siempre y
reemplazá `plugins\modmee.asi` y `plugins\modmee_core\modmee_core.dll` por los de este zip.
