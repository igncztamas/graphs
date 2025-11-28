A program konzolon kijelzett menüből begépelt választással képes:

- Új, a program keretein belüli gráfot létrehozni - _menüpont '1'_
  - Ez a konzolba begépelt szöveg által címezett, illetve a program által kijelzett módon választva lehet irányított és/vagy súlyozott is - 'y' / 'n'. Túl hosszú cím begépelésénél a program újat kér.
- Gráfot '.txt' formátumú fájlból beolvasni a program mappájából - _menüpont '2'_
  - Ez a fájl nevének konzolon való bevitelével történik, '.txt' kiterjesztéssel együtt. A fájl létezését a program ellenőrzi.
  - Csak a program saját alább leírt adat formátumában, a program nem ellenőrzi sem ennek helyességét, sem a fájlformátumnak.
- Gráfokat törölni - _menüpont '3'_
  - A gráf címének bevitelével, a létezőket a program konzolon kilistázza.
  - Létezését a program ellenőrzi, hiba esetén a program figyelmeztet és tovább halad a menübe.
  - Fájlba mentett gráfok nem törlődnek.
- Aktív gráfot választani, melyre az alábbi funkciók érvényesek lesznek - _menüpont '4'_
  - A gráf címének bevitelével, a létezőket a program konzolon kilistázza.
  - A program a menüben kijelzi az aktív gráf címét.
  - Létezését a program ellenőrzi.
- Aktív gráfot '.txt' formátumú fájlba menteni, a program mappájába - _menüpont '5'_
  - Az első sorban a gráf címe és a gráfot leíró típusok (irányított, súlyozott - '0' / '1'), majd a következő sorokban: csúcs név, majd a hozzá kapcsolódó csúcsok nevei (és adott esetben az odahúzó él súlya) kilistázva.
  - A fájlnév a gráf címe.
  - Már létező fájlok automatikusan felülíródnak.
- A gráfot '.svg' formátumú fájlba kirajzolni - _menüpont '6'_
  - A fájlt a program saját mappájába menti, címe a gráf címe.
  - A képen látható az összes csúcs, éleik, (ezeknek egymáshoz képest vett súlya a vastagságuk egymáshoz képest), és két pont közötti legrövidebb út, ha az előzőleg le lett kérve.
  - Már létező fájlok automatikusan felülíródnak.
- Két pont között a (-z egyik) (súlyozott gráf esetén a súly szerinti, ahol súly = távolság) legrövidebb utat megkeresni és kiírni - _menüpont '7'_
  - A két pont megnevezésének bevitelével (ha nem léteznek vagy ugyanazok a program újakat kér).
  - Ha talált utat a program konzolon írja ki csúcsonként.
  - Új utat keresve, majd a gráfot kirajzolva csak az új út lesz megjelenítve.
- Aktív gráfokot módosítani vagy megjeleníteni - _menüpont '8'_
  - Csúcsokat hozzáadni vagy törölni - _menüpont '1' és '2'_
    - A csúcs megnevezésének bevitelével, ennek létezését a program ellenőrzi, hiba esetén a program figyelmeztet és tovább halad a menübe. Túl hosszú csúcs név bevitelénél a program újat kér.
    - Egy gráfnak tetszőleges mennyiségű csúcsa lehet.
  - Éleket hozzáadni vagy törölni - _menüpont '3' és '4'_
    - Az összekötendő csúcsok megnevezéseinek a program szerinti, szöveges bevitelével, ezeknek, illetve az adott élnek létezését a program ellenőrzi.
    - Ha a gráf súlyozott, él bevitelekor a súlyt is a program szerinti formában meg kell adni, ha ez az él már létezik a súlya változik az új értékre. A súly 0 feletti egész szám lehet (ha nem az a program újat kér).
  - Csúcsokat és éleiket a konzolon kilistázni - _menüpont '5'_
    - A fájlkimenethez hasonló formában: csúcs, majd a kapcsolódó csúcsok (adott esetben a súllyal) és új sor.
  - Visszalépés a főmenübe - _menüpont '0'_
- A programból való kilépés - _menüpont '0'_
  - A manuálisan nem mentett gráfok nem lesznek mentve.

Kilépésen kívül minden menüpont a rendeltetésének végrehajtása (vagy ennek sikertelensége) után a menübe visszavezet.

A program nem kezel ékezetes betűket (se más nem ASCII kiírható karaktert) előfordulásuknál új bemenetet kér.
