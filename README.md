# Fancy Home – Smart Home System (Gruppe 4)

SW3PRJ3, Aarhus Universitet.

Systemet består af fire slags Raspberry Pi'er, der taler sammen over netværket:
server, hub, inputenhed og outputenhed. Derudover er der en database på serveren og en hjemmeside.

## Byg

Kør fra roden af repoet:

```bash
cmake -S . -B build
cmake --build build
```

De færdige programmer ligger bagefter i `build/`.

## Kør tests

```bash
ctest --test-dir build
```

## Byg forfra

Hvis noget mærkeligt sker, så slet `build/` og byg igen:

```bash
rm -rf build
cmake -S . -B build
cmake --build build
```

## Mapper

| Mappe | Indhold |
|---|---|
| `server/` | Serverprogrammet |
| `hub/` | Hubprogrammet |
| `database/` | Databasen (SQLite-bibliotek, som serveren bruger) |
| `devices/input/` | Inputenhed (knap) |
| `devices/output/` | Outputenhed (lys) |
| `interfaces/` | Grænsefladerne: `net`, `enh` og `api` |
| `lib/` | Fælles kode, fx logning |
| `web/` | Hjemmesiden |
| `tests/` | Unit tests |
| `config/` | Indstillinger |
| `docs/` | Dokumentation |

## Arbejdsgang

- Lav én branch pr. feature fra `develop`, fx `feature/SRV-1-modtag-data`.
- Lav én branch pr. user story fra feature-branchen, fx `story/SRV-1.1-tcp-listener`.
- Skriv storyens ID forrest i commit-beskeden, fx `SRV-1.1: Add TCP listener`.
- Pull request: story → feature, og feature → `develop`, når featuren er færdig. En anden i gruppen skal godkende det!
- Ingen æ, ø eller å i branch-navne (skriv `FAEL` for `FÆL`).
- Alt kode og alle kommentarer i koden skrives på engelsk.
