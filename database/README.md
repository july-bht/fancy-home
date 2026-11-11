## LES DETTE FØRST!
Hvis du ikke har lavet en database endnu så skal du køre executable med navn "AddFunctionsTest" så kan du etterfølgene
køre executable med navn GetFetchOtherFunctionsTest! Der vil gi fejl om du prøver å runne AddFunctionsTest med en eksisterende database.
#TODO
Sist edit av Emil Østberg, 06/11/2026 kl 16:15
Beste måde at åbne og se database på: https://sqlitebrowser.org

Skrive funktion dokumentation
Getting funktioner
Update reading

Fungerer (hverfall nogelunde :P):
~~Unique regler for devicename og hub, og for preference input output~~
~~Inserte Homes~~
~~Inserte Admin~~
~~Inserte Hubs~~
~~Inserte Devices~~
~~Inserte Preferences~~
~~Inserte Readings~~



#husk


For alle primary keys der skal auto incrementes og ikke røres af server/user skal 
der kun stå INTEGER PRIMARY KEY og når der sakl insertes vil man IKKE inserte noget for de values på 
dens plads fordi Table't vil auto give den et id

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

#Funktion Dokumentation

``` void init()```

This function will create the database and all tables

``` void close()```

This function closes the database, be ***sure*** to call it after you are done with the database(end of main)!!!!

