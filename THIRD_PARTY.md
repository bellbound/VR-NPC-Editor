# Third-party parts

Everything not listed here is GPL-3.0-or-later with the exceptions in `EXCEPTIONS.md`.

These parts keep their own licence:

| Files | From | Licence |
|---|---|---|
| `external/PapyrusVR*`, `VRManagerAPI.h`, `VRHookAPI.h` | [SkyrimVRTools](https://github.com/artumino/SkyrimVRTools) | LGPL-3.0 |
| `external/OpenVRTypes.h` | Valve, OpenVR | BSD-3-Clause, text in the file |
| `src/MenuChecker.*` | [activeragdoll](https://github.com/adamhynek/activeragdoll) | GPL-3.0 |
| `src/higgsinterface001.h` | [HIGGS](https://github.com/adamhynek/higgs) | GPL-3.0 |
| `src/external/obody/API.h` | [OBody NG](https://github.com/Aietos/OBody-NG) | MIT, text in the file |
| `src/external/oskin/OSkinAPI.h` | [OSkin NG](https://github.com/Aietos/OSkin-NG) | MIT, text in the file |

`src/external/skee/IPluginInterface.h` is the plugin interface of [SKEE](https://github.com/expired6978/SKSE64Plugins), published without a licence. It is not covered by the GPL; the linking exception applies to it.

The icons in `assets/`, except `skin`, are by [Icons8](https://icons8.com) and stay under its licence, not the GPL.

The DLL also contains [CommonLibSSE-NG](https://github.com/alandtse/CommonLibVR) (GPL-3.0-or-later with the same exceptions) and the vcpkg packages named in `vcpkg.json`.
