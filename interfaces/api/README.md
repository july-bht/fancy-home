## API-oversigt

| Handling | Metode | Adresse | Token? | 200 | 400 | 401 | 404 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Log ind og få et token | `POST` | `/api/login` | Nej | Rigtigt login | Mangler `username` eller `password`, eller ugyldig JSON | Forkert brugernavn eller kodeord | – |
| Log ud | `POST` | `/api/logout` | Ja | Logget ud | – | Ugyldigt token | – |
| Se målinger fra eget hjem | `GET` | `/api/readings` | Ja | [Målinger], også `[]` | Ugyldig `limit`, `from` eller `to` | Ugyldigt token | – |
| Se enheder i eget hjem | `GET` | `/api/devices` | Ja | [Enheder], også `[]` | – | Ugyldigt token | – |
| Se nuværende præferencer | `GET` | `/api/preferences` | Ja | [Præferencer], også `[]` | – | Ugyldigt token | – |
| Erstat listen af lys for én knap | `PUT` | `/api/preferences/:input` | Ja | Gemt | Ugyldig JSON, ukendt lys, eller et lys to gange | Ugyldigt token | Knappen findes ikke i eget hjem |

**405** gælder alle adresser med en forkert metode. **500** gælder alle kald, hvis serveren fejler.

## Fejl

Alle fejl har samme form, så hjemmesiden altid kan vise `error`:

    { "error": "En kort beskrivelse på dansk" }

| Kode | Navn | Betyder |
| --- | --- | --- |
| **`200`** | OK | Alt gik godt |
| **`400`** | Bad Request | Det sendte indhold er forkert |
| **`401`** | Unauthorized | Ikke logget ind, eller tokenet er ugyldigt |
| **`404`** | Not Found | Det, der blev spurgt efter, findes ikke |
| **`405`** | Method Not Allowed | Adressen findes, men ikke med den metode |
| **`500`** | Internal Server Error | Serveren fejlede. Det er ikke brugerens skyld |

## Login

### `POST /api/login`

Log ind med brugernavn og kodeord. Kræver **ikke** token.

**Request:**

```json
{
  "username": "Bob",
  "password": "test123"
}
```

**Svar 200, rigtigt login:**

```json
{
  "token": "a3f9c2e17b4d",
  "home": {
    "id": 1,
    "name": "Bobs lejlighed"
  }
}
```

**Svar 401, forkert brugernavn eller kodeord:**

```json
{
  "error": "Forkert brugernavn eller kodeord"
}
```

**Svar 400, mangler et felt:**

```json
{
  "error": "Udfyld manglende felt: kodeord"
}
```

- Serveren siger **ikke**, om det var brugernavnet eller kodeordet, der var forkert. Så kan man ikke gætte brugernavne.
- Tokenet gælder, indtil man logger ud, eller serveren genstarter (tokens ligger kun i hukommelsen, API-3.2).

### `POST /api/logout`

Gør tokenet ugyldigt. Ingen body.

**Svar 200:**

```json
{
  "status": "logget ud"
}
```

---

## Data for eget hjem

Alle kald herunder kræver token. Serveren finder hjemmet ud fra tokenet, så **man kan kun få data fra sit eget hjem** (UC-03).

### `GET /api/readings`

De nyeste målinger fra eget hjem, nyeste først.

**Valgfrie parametre:**

| Parameter | Eksempel | Betydning | Standard |
| --- | --- | --- | --- |
| `from` | `2026-11-03T00:00:00` | Kun målinger fra dette tidspunkt | Ingen grænse |
| `to` | `2026-11-03T23:59:59` | Kun målinger til dette tidspunkt | Ingen grænse |
| `limit` | `50` | Højst så mange målinger | `100` |

Eksempel: `GET /api/readings?from=2026-11-03T00:00:00&limit=20`

**Svar 200:**

```json
[
  {
    "deviceId": "knap-1",
    "value": 1,
    "timestamp": "2026-11-03T10:16:30"
  },
  {
    "deviceId": "lys-1",
    "value": 1,
    "timestamp": "2026-11-03T10:16:30"
  }
]
```

Hvad `value` betyder:

| Enhed | `value` |
| --- | --- |
| Knap | `1` = trykket, `0` = sluppet |
| Lys | `1` = tændt, `0` = slukket |

Er der ingen målinger, er svaret en tom liste: `[]`.

**Svar 400, ugyldig parameter:**

```json
{
  "error": "limit skal være mindst 1"
}
```

### `GET /api/devices`

Alle enheder i eget hjem.

**Svar 200:**

```json
[
  { "deviceId": "knap-1", "type": "input" },
  { "deviceId": "lys-1",  "type": "output" },
  { "deviceId": "lys-2",  "type": "output" }
]
```

---

## Præferencer (koblinger)

En præference er en **kobling**: én knap styrer ét eller flere lys (HUB-1.1).

### `GET /api/preferences`

Alle koblinger i eget hjem.

**Svar 200:**

```json
[
  {
    "input": "knap-1",
    "outputs": ["lys-1", "lys-2"]
  }
]
```

### `PUT /api/preferences/:input`

Erstat listen af lys for **én** knap. `:input` er knappens enheds-ID, fx `knap-1`. Den nye liste **erstatter** den gamle helt.

Det er en **PUT**, fordi den erstatter én bestemt ting, som står i adressen. Sender man det samme kald to gange, er resultatet det samme (idempotent).

**Eksempel:** `PUT /api/preferences/knap-1`

**Request:**

```json
{
  "outputs": ["lys-1", "lys-2"]
}
```

En tom liste kobler knappen fra alle lys:

```json
{
  "outputs": []
}
```

**Svar 200, gemt:**

```json
{
  "input": "knap-1",
  "outputs": ["lys-1", "lys-2"]
}
```

**Svar 400, et af lysene er ugyldigt:**

```json
{
  "error": "Ukendt enhed: lys-9"
}
```

**Svar 404, knappen findes ikke i eget hjem:**

```json
{
  "error": "Ukendt input enhed: knap-9"
}
```

Så kan hjemmesiden se forskel på "knappen findes ikke" (404) og "et af lysene er forkert" (400).

**Serveren tjekker (SRV-3.1):**

- [ ] `:input` findes i eget hjem og er en input-enhed (ellers 404)
- [ ] Hver enhed i `outputs` findes i eget hjem og er en output-enhed (ellers 400)
- [ ] Ingen enhed står to gange i `outputs` (ellers 400)

**Svartid:** Serveren svarer, så snart koblingen er gemt i databasen. Den venter **ikke** på hubben. Så kan svaret komme inden for 100 ms (NFR-1, API-5.3). Er hubben ikke forbundet, får den koblingen, næste gang den forbinder (DB-4.2).

## HTTP-bibliotek

Serveren bruger **RESTinio** (version 0.6) til HTTP.

Hvorfor:
- Vi kender det fra KNP lektion 10.
- Det er C++ og kun header-filer, så det passer til CON-3 (mindst 90 % C/C++).
- Det har en router, så hver adresse får sin egen funktion.

Fravalgt:
- Egen HTTP-kode med sockets: for meget arbejde, og let at lave fejl.
- cpp-httplib: ksn også bruges men vi har ikke lært det.


## Tokens

- tokens kun ligger i hukommelsen, så alle logges ud, når serveren genstarter.