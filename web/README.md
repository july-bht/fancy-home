# Hjemmesiden (`web/`) 

Hjemmesiden er den del af Fancy Home, som administratoren bruger i browseren. Den kan logge ind, vise målinger og enheder fra eget hjem og ændre præferencer.

Serveren sender filerne fra denne mappe (API-2). Hjemmesiden henter alle data fra serverens API (`interfaces/api/README.md`).

---

## Filer

```text
web/
├── index.html     ← Hele siden: login og oversigt
├── app.js         ← Al JavaScript: login, API-kald, vis data
├── tailwind.css   ← Input til Tailwind. Ret her
├── style.css      ← Bygget af Tailwind. Ret IKKE i hånden
└── README.md      ← Denne fil
```

Serveren kender kun disse tre adresser:

| Adresse | Fil |
|---|---|
| `GET /` | `index.html` |
| `GET /style.css` | `style.css` |
| `GET /app.js` | `app.js` |

---

## Sådan er siden bygget

Hele hjemmesiden er **én side** med flere dele (`<section>`). `app.js` viser den del, der skal ses, og skjuler resten med `hidden`.

| Del i `index.html` | Story |
|---|---|
| `#login-view` | WEB-1: login |
| `#overview-view` | WEB-2: målinger og enheder |
| Præferencer (kommer) | WEB-3: ændre præferencer |
| Menu (kommer) | WEB-4: menu og log ud |

---

## Login og token

1. `POST /api/login` giver et **token** og hjemmets navn.
2. Tokenet gemmes i `sessionStorage`. Det bliver slettet, når fanen lukkes.
3. Alle andre API-kald sender tokenet i headeren:
   ```text
   Authorization: Bearer <token>
   ```
4. Svarer serveren `401`, er tokenet ikke gyldigt mere, fx fordi serveren er genstartet. Så slettes tokenet, og login vises igen.

---

## API-kald

Brug **`callApi()`** til alle kald, undtagen selve login. Den sender tokenet med og håndterer fejl ens overalt (API-1.2). Funktionen står i guide-API-1.2.md og skal sættes ind i `app.js` i WEB-2:

```javascript
const readings = await callApi("GET", "/api/readings?limit=20");
await callApi("PUT", "/api/preferences/knap-1", { outputs: ["lys-1", "lys-2"] });
```

| Svar | `callApi()` gør |
|---|---|
| `200` | Returnerer JSON |
| `400`, `404` | Viser `error` fra serveren og returnerer `null` |
| `401` | Sletter tokenet og viser login |
| Alt andet | Viser "Noget gik galt. Prøv igen." og returnerer `null` |

**Login bruger `fetch()` direkte**, fordi `401` her betyder "forkert kodeord" og ikke "du er logget ud".

Se alle adresser, JSON og svar i `interfaces/api/README.md`.

---

## Udseende med Tailwind

Siden bruger [Tailwind CSS](https://tailwindcss.com). Klasserne skrives direkte i HTML, fx:

```html
<button class="rounded-lg bg-green-700 px-4 py-2 font-semibold text-white hover:bg-green-800">
  Log ind
</button>
```

Tailwind laver `style.css` ud fra de klasser, den finder i `index.html` og `app.js`.

Programmet `tailwindcss` står i `.gitignore` og må ikke committes.

### Mens man arbejder på siden

```bash
./tailwindcss -i web/tailwind.css -o web/style.css --watch
```

Lad den køre i sin egen fane i Terminal. Den bygger `style.css` igen, hver gang du gemmer. Stop den med `Ctrl+C`.

### Før du committer

```bash
./tailwindcss -i web/tailwind.css -o web/style.css --minify
git add web/
```

Commit **både** `tailwind.css` og `style.css`. Pi'en har ikke Tailwind og bruger den færdige `style.css`.

---

## Kør siden

### Mod den rigtige server

Start serveren fra **roden** af repoet, så den finder `web/`:

```bash
./build/server/server
```

Åbn `http://<pi-navn>.local:8080`, fx `http://server.local:8080`.

### Uden C++-serveren

`mock_api_server.py` er en falsk server, der svarer som API'et og sender filerne fra `web/`. Den ligger på API-featurens side i Notion, **ikke** i repoet. Start den fra roden af repoet:

```bash
python3 <sti>/mock_api_server.py
```

Åbn `http://localhost:8080`.

### Testbrugere

| Brugernavn | Kodeord | Hjem |
|---|---|---|
| `julie` | `test123` | Julies lejlighed |
| `anna` | `hemmelig` | Sommerhuset |

---

## Regler

- [ ] Al kode og alle kommentarer er på **engelsk**. Tekst, som brugeren ser, er på **dansk**
- [ ] Alle elementer, som `app.js` bruger, har et `id`. Omdøb ikke et `id` uden at rette `app.js`
- [ ] Brug `textContent` og ikke `innerHTML`, når data fra serveren vises. Så kan en enhed med et mærkeligt navn ikke ødelægge siden
- [ ] Ret aldrig `style.css` i hånden. Den bliver overskrevet af Tailwind
- [ ] Tekst og tal skal kunne læses fra 1 meters afstand (WEB-4.2, NFR-4)

---

## Fejlsøgning

| Problem | Løsning |
|---|---|
| `{"error": "File not found: index.html"}` | Serveren er startet fra den forkerte mappe. Start den fra roden af repoet |
| Siden viser den gamle udgave | Tryk `Cmd+Shift+R` for at hente filerne igen |
| En Tailwind-klasse virker ikke | `--watch` kører ikke, eller klassen er sat sammen af flere dele (se "Husk") |
| `{"error": "Not found"}` ved et API-kald | Serveren har ikke den story endnu. Tjek branchen, eller brug `mock_api_server.py` |
| `Cannot read properties of null` i konsollen | Et `id` i `app.js` passer ikke med `index.html` |
| Altid logget ud efter genstart af serveren | Det er meningen. Tokens ligger kun i serverens hukommelse (API-3.2) |

Åbn DevTools med `Cmd+Option+I`:
- **Console** viser fejl i JavaScript.
- **Network** viser hvert API-kald og dets statuskode.
- **Application → Session Storage** viser det gemte token.