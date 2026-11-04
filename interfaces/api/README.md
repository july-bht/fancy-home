### API Grund regler

| Regel | Værdi |
| --- | --- |
| Adresse | `http://server.local:8080` |
| Alle API-kald starter med | `/api/` |
| Dataformat | JSON, med headeren `Content-Type: application/json` |
| Navne i JSON | camelCase, fx `deviceId` |
| Tidspunkter | ISO 8601 i dansk tid, fx `"2026-11-03T10:15:00"` |
| Login | Token i headeren `Authorization: Bearer <token>` |

**Hjemmesidens endpoints**

| Metode| Endpoint | Svar |
| --- | --- | --- |
| `GET` | `/` | `index.html` |
| `GET` | `/style.css` | `style.css` |
| `GET` | `/app.js` | `app.js` |

### API oversigt

| Handling | Metode | Adresse | 200 | 400 | 404 |
| --- | --- | --- | --- | --- | --- |
| Log ind og få et token | `POST` | `/api/login` | Rigtigt login | Mangler `username` eller `password` | - |
| Log ud, så tokenet ikke virker mere | `POST` | `/api/logout` | Logget ud |  | - |
| Se målinger fra eget hjem | `GET` | `/api/readings` | [Målinger] |  | - |
| Se enheder i eget hjem | `GET` | `/api/devices` | [Enheder] |  | - |
| Se nuværende præferencer | `GET` | `/api/preferences` | [Præferencer] |  | - |
<<<<<<< Updated upstream
| Ændre en eller flere præferencer | `PUT` | `/api/preferences/:input` | Gemt |  | Knappen findes ikke i hjemmet |
=======
| Ændre en eller flere præferencer | `PUT` | `/api/preferences/:input` | Gemt |  | Knappen findes ikke i hjemmet |

**405** gælder alle adresser med en forkert metode. **500** gælder alle kald, hvis serveren fejler.

**Statuskoder**

| Kode | Navn | Betyder |
| --- | --- | --- |
| **`200`** | OK | Alt gik godt |
| **`400`** | Bad Request | Sendt indhold er forkert |
| **`401`** | Unauthorized | Ikke logget ind, eller tokenet er ugyldigt |
| **`404`** | Not Found | Requestet indhold findes ikke |
| **`405`** | Method Not Allowed | Adressen findes, men ikke med den metode |
| **`500`** | Internal Server Error | Serveren fejlede.  |
>>>>>>> Stashed changes
