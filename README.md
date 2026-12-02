# Fancy Home – Smart Home System (Gruppe 4)

SW3PRJ3, Aarhus Universitet.

Systemet består af fire slags Raspberry Pi'er, der taler sammen over netværket:
server, hub, inputenhed og outputenhed. Derudover er der en database på serveren og en hjemmeside.

## CMAKE

### Byg

Kør fra roden af repoet:

```bash
cmake -S . -B build
cmake --build build
./build/server/server
```

De færdige programmer ligger bagefter i `build/`.

### Kør tests

```bash
ctest --test-dir build
```

### Byg forfra

Hvis noget mærkeligt sker, så slet `build/` og byg igen:

```bash
rm -rf build
cmake -S . -B build
cmake --build build
rm -f ../TestingDatabase.db*
./build/database/AddExampleDataToDB
./build/server/server

```

## Mappestruktur

| Mappe | Indhold |
| --- | --- |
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

## Git arbejdsgang

Vi bruger git-flow workflow

- Lav én branch pr. feature fra `develop`, fx `feature/SRV-1-modtag-data`.
- Lav én branch pr. user story fra feature-branchen, fx `story/SRV-1.1-tcp-listener`.
- Skriv storyens ID forrest i commit-beskeden, fx `SRV-1.1: Add TCP listener`.
- Pull request: feature → `develop`, når featuren er færdig. En anden i gruppen skal godkende det!
- Ingen æ, ø eller å i branch-navne (skriv `FAEL` for `FÆL`).
- Alt kode og alle kommentarer i koden skrives på engelsk.

### Opret en feature-branch (én gang pr. feature)

Når der startes på en feature, oprettes branchen fra develop:

1. Get the newest develop:
git checkout develop
git pull

2. Create the feature branch and send it to GitHub:
git checkout -b feature/SRV-1
git push -u origin feature/SRV-1

### user story

1. Lav en story-branch fra feature-branchen (ikke fra develop):
git checkout feature/SRV-1
git pull
git checkout -b story/SRV-1.1

2. Commit ofte med storyens ID forrest:
git add .
git commit -m "SRV-1.1: decribe commit"
git push -u origin story/SRV-1.1
