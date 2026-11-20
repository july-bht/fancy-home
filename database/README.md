# OVERORDNET DATABASE README
Sist redigeret av Emil Østberg, 12/11/2026 kl 13:31
## Status Table:
| Funktion                                             | Implementeret? | Funktion                                                                     |
|------------------------------------------------------|----------------|------------------------------------------------------------------------------|
| Hente preferencer for home                           | ✅             | `bool fetchPreferencesByHome(int home_id, std::vector& out);`                |
| Hente preferencer for hub                            | ✅             | `bool fetchPreferencesByHub(int hub_id, std::vector& out);`                  |
| Hente preferencer for enkelt enhed                   | ✅             | `bool fetchPreferencesByInput(int input_id, std::vector& out);`              |
| Hente enheder for et hjem                            | ✅             | `bool fetchDevicesByHomeID(int home_id, std::vector<device>& out);`          |
| Hente admins for et hjem                             | ✅             | `bool fetchAdmin(int home_id, admin& admins);`                               |
| Logge ind (LES DOKUMENTASJON)                        | ✅             | `bool login(std::string username, std::string password, int home_id)`        |
| Hente hub data                                       | ✅             | `bool fetchHubByID(int hub_id, hub& hub);`                                   |
| Hente hubID for et hjem(hurtigfunktion)              | ✅             | `int getHubIDbyHomeID(int home_id);`                                         |
| Legge til en reading                                 | ✅             | `bool appendReading(int device_id, float value, std::string timestamp);`     |
| Legge til ny preference, med input og output device. | ✅             | `bool appendPreference(int input_id, int output_id, std::string timestamp);` |
| Lave tabeller                                        | ✅             | `init()`                                                                     |
| Lave nytt hjem                                       | ✅             | `bool addHome(std::string homename);`                                        |
| Lave nytt hub med tilhørende hjem                    | ✅             | `bool addHub(std::string hub_name, int home_id);`                            |
| Legge til ny admin for et hjem                       | ✅             | `bool addAdmin(std::string username, std::string password, int home_id);`    |
| Legge til nye devices for en hub                     | ✅             | `bool addDevice(std::string type, int hub_id, std::string device_name);`     |
## LES DETTE FØRST!
Hvis du ikke har lavet en database endnu så skal du køre executable med navn "AddFunctionsTest" så kan du etterfølgene
køre executable med navn GetFetchOtherFunctionsTest! Der vil gi fejl om du prøver å runne AddFunctionsTest med en eksisterende database.

**Nedenfor er dokumentasjon for de funktionene server/API kan kanlde for at tilgå databasedata:**

<details>
<summary>======== Hente alle preferencer for et home ========</summary>
`std::vector<preference> out;`

`bool fetchPreferencesByHome(int home_id, std::vector<preference>& out);`

Her vil du få en vector med alle preferencer til hub nummer 1. Den vil se slik ud hvis der er 2 preferencer til devicesene på hub 1:

```
out = {
    preference
        {pref_id, input_id, output_id,timestamp},
    preference
        {pref_id, input_id, output_id,timestamp}
    }
```

Og i et ekte eksempel:

```
out = {
    preference
        {1, 1, 2,2026-11-12T10:36:36},
    preference
        {2, 1, 3,2026-11-12T10:36:36}
```

</details>

<details>
<summary>======== Hente preferencer for en hub ========</summary>

#### Jeg vil gjerne hente alle preferencene til min hub!
`std::vector<preference> out;`

`bool fetchPreferencesByHub(int hub_id, std::vector<preference>& out);`

Her vil du få en vector med alle preferencer til hub nummer 1. Den vil se slik ud hvis der er 2 preferencer til devicesene på hub 1:

```
out = {
    preference
        {pref_id, input_id, output_id,timestamp},
    preference
        {pref_id, input_id, output_id,timestamp}
    }
```

Og i et ekte eksempel:

```
out = {
    preference
        {1, 1, 2,2026-11-12T10:36:36},
    preference
        {2, 1, 3,2026-11-12T10:36:36}
```

Der pref_id er primary key og skiller preferences fra hinanden, det er ikke den samme som device_id.
**Input ID = 1** her, og er DEVICE_ID i tabellen devices. 1 kan være en knapp i dette tilfellet
Det er så i første preference i vektoren koblet til **Output ID = 2** Som kan være et lys (output type i device tabellen)
og i preference nummer to er samme knapp koblet til **Output ID = 3**.

Så hvis du som database vil si til hub hvordan preferencene fungerer skal du bare parse denne struct!
</details>

<details>
<summary>======== Hente preferencer for en enkelt enhed ========</summary>

Her vil du få en vektor som inneholder structs af typen preferences eftersom det kan være flere preferences til en enhed
`struct preference {
        int pref_id;
        std::string input_id;
        std::string output_id;
        std::string timestamp;
    }; `


</details>

<details>
<summary>======== Hente enheder for et hjem ========</summary>

Her vil du få en vektor som inneholder structs af typen devices 
`struct device {
        std::string device_id;
        std::string type;
        int hub_id;
        std::string device_name;
    }; `

</details>

<details>
<summary>======== Hente admins for et hjem ========</summary>

NOTE: *her kan vi godt støtte flere admins for et hjem, men per nu er det 1 admin per hjem*


*"Jeg vil se hvem der er admin(s) for et hjem!" -Server person sandsynligvis*

Så skal du calle funktionen:
```
bool fetchAdmin(int home_id, admin& admins);
```
Der vil blive populeret en admin struct som ser slik ud:
```
struct admin {
        int admin_id;
        std::string username;
        std::string password;
        int home_id;
    };
```
Så hvis du ønsker at f.eks hente administratorinfo for hjem 1 (f.eks for at lave noget login logikk) skal du skrive
```
admin admin;
fetchAdmin(1, admin); 
```

Der 1 er hjem iden, så vil admin structen blive populert med:
```
struct admin {
    1, Emil, ElskerChristiansRøv, 3
};
```
</details>

<details>
<summary>======== Logge ind ========</summary>

*Denne funktion er optional*
*"Jeg vil logge ind! men uden at behandle data fra en struct.. 
kan du ikke bare gi meg en true eller false om det er et gyldigt login?" -Server person sandsynligvis*

Så fint, så kan du bruge min funktion

```bool login(std::string username, std::string password, int home_id)```

Du gir et username og password og hjem_id og den vil returnere true hvis det er en gyldig admin for det hjemmet og false hvis ikke.
Den er implementeret slik:
```
bool Database::login(std::string username, std::string password, int home_id) {
    admin admin1;
    fetchAdmin(home_id, admin1);
    if (admin1.username == username && admin1.password == password && admin1.home_id == home_id) {
        return true;
    }
    else {
        return false;
    }
}
```
Jeg har lagt til en testbruger og caller den med:
```
 if (db.login("DjSwaxy", "ILoveMyDog1234", 1)) {
            std::cout << "\n\n Login successful" << std::endl;
        }
```
Så ser du 1 er admin_id, Emil er brugernavnet, ElskerChristiansRøv er passordet og 3 er hjem_id den admin tilhører.
Og den giver login successfull!
Det er testet i testfilen med en bruger med fejl brugernavn og den giver login failure.




</details>

<details>
<summary>======== Hente hub data  ========</summary>
*Jeg vil hente detaljer for en hub*

Da skal du køre fetchHubByID og gi et hub id og din ønskede output struct efter hub formen,
defineret i database.h:
```bool fetchHubByID(int hub_id, hub& hub);```
Et eksempel:

```hub hub;```

```fetchHubByID(1, hub);```

Så vil din output struct se slik ud:

```hub{1, Emil's Hub, 2}```

Der 1 er hub id'en du søgte efter, Emil's hub er navnet på hubben og 3 er tilhørende hjem_id.
</details>


<details>
<summary>======== Hente hub_id for et hjem ========</summary>

Du vil ha hub_id men har bare et hjem id? og du vil bare ha det som 
int så du kan hurtig genbruge det uden parsing? Så brug denne:

`int getHubIDbyHomeID(int home_id);`

Den vil returnere tilhørende hub_id for et hjem ELLER returnere -1 hvis det ikke findes en hub til det hjemmet.
</details>

<details>
<summary>======== Legge til en reading ========</summary>

#### Jeg vil gjerne legge til en reading!

Nemt nok!

Du skal calle funktionen *appendReading(device, value, timestamp)* og den er definert slik i database.h:
*device id skal måske snart endres til string f.ex ("knap-000001") men det er foreløpgt en int*

```bool appendReading(int device_id, float value, std::string timestamp);```
Funktionen vil returnere TRUE hvis der ikke er en fejl, og FALSE med en cerror hvis der er en fejl.
Så la oss si vår kære knapp blir trykket, så sier vår hub til server at knappen trykkes og du som server vil logge det. Så skal du skrive
der 1 er device id for input device, 0 er enten slukket eller tændt(1) og timestamp er tidspunktet det skjedde.
Det er opp til server/hub at bestemme tidspunkt slik at det er mulig at logge gamle readings.

```appendReading(1, 0, 2026-11-12T10:36:36)```

Der udskrives en fejlbesked hvis der ikke kan legges til en reading.
</details>

<details>
<summary>======== Legget til ny preference med input og output device ========</summary>
Funktionen du vil kalle heder: 

`bool appendPreference(int input_id, int output_id, std::string timestamp)`

Der skal bestemmes en input id og en output id, f.eks en knapp til et lys. 
En knapp kan tænde flere lys ved at legge til enda en preference. input_id og output_id er device_id'er og 
skal matche hva de er i device_id
Funktionen vil returnere TRUE hvis der ikke er en fejl, og FALSE med en cerror hvis der er en fejl.
</details>

<details>
<summary>======== Lave tabeller ========</summary>
Kør AddFunctionsTest executable

`init()`
Funktionen laver tabellene hvis de IKKE eksisterer fra før,
altså kun hvis de ikke er en eksisterende database med de tabeller.
*Dokumentasjon kommer her*
</details>

<details>
<summary>======== Lave nytt hjem ========</summary>

*Dokumentasjon kommer her*
</details>

<details>
<summary>======== Lave ny hub med tilhørende hjem ========</summary>

*Dokumentasjon kommer her*
</details>

<details>
<summary>======== Legge til ny admin for et hjem ========</summary>

*Dokumentasjon kommer her*
</details>

<details>
<summary>======== Leggge til nye enheder for en hub ========</summary>

`bool addDevice(std::string type, int hub_id, std::string device_name);`

Hvis du vil legge til en device, skal du ha en type som er enten 'input' eller 'output'
og det er CASE SENSITIVE! Der skal defineres en hub id og et navn f.eks "Loftlys".

Eksempelcall på funktionen: 

```db.addDevice("input", 1, "Knapp i stuen");```
En error vil bli udskrivet hvis der ikke kan legges til en device av en eller anden grunn. 
Funktionen vil returnere TRUE hvis der ikke er en fejl, og FALSE med en cerror hvis der er en fejl.

</details>

#####  - - - - - - DIVERSE GOOD TO KNOWS - - - - - 

Beste måde at åbne og se database på: https://sqlitebrowser.org
SQL tabeller starter med 1 for første rekke satt ind!

ER Diagram:
TODO: sett ind ER diagram her
ER diagram notion (mermaid):
https://app.notion.com/p/DB-1-1-Som-udvikler-vil-jeg-have-et-ER-diagram-over-tabellerne-s-alle-ved-hvordan-data-h-nger-sa-40c72f40d80981b49855fa4e79ede068
ER diagram link drawio:
https://drive.google.com/file/d/1Wm8qawO5Pti0dQdplzySi37-kmVbvGKg/view?usp=sharing

Hej alle lesere af denne readme
Nu kan calle init som i main funktionen og den vil lave alle tablesene koblet sammen korrekt. 
Der er ikke testet legge til funktionene endnu og denne readme'en vil bli oppdatert løpende!
#Mindre viktig TODO (sprint 3 og videre)
Evaluere at gå fra exec til sql prepare 
Adde mulighed for flere preferencer
