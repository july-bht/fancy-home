## HTTP-bibliotek

Serveren bruger **RESTinio** (version 0.6) til HTTP.

Hvorfor:
- Vi kender det fra KNP lektion 10.
- Det er C++ og kun header-filer, så det passer til CON-3 (mindst 90 % C/C++).
- Det har en router, så hver adresse får sin egen funktion.

Fravalgt:
- Egen HTTP-kode med sockets: for meget arbejde, og let at lave fejl.
- cpp-httplib: ksn også bruges men vi har ikke lært det.