# a830-chipid-shim

`LD_PRELOAD` shim that rewrites Adreno 830 `MSM_PARAM_CHIP_ID` from `0xe844050001` to `0x0044050001` so upstream Flatpak Mesa (`freedreno` / Turnip) uses hardware acceleration instead of falling back to `llvmpipe`.

## Install

```bash
make install
```

Applies to all user Flatpak apps via `flatpak override --user`.

## Uninstall

```bash
make uninstall
```
