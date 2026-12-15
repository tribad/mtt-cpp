# Regeln für die Neuentwicklung (C++20 Re-Write)

## Kommunikation & Grundprinzipien
- **Sprachtrennung:**
  - **Kommunikation (Chat & Analysen):** Antworte im Chat immer auf **Deutsch**, prägnant und auf Architekten-Niveau.
  - **Code, Kommentare & Git:** Verwende im gesamten Quellcode (Klassen-, Methoden-, Variablennamen, UML-Vorschläge, sämtliche Code-Kommentare) sowie für **alle Git-Commit-Messages** ausschließlich **Englisch**.
- **Schreibschutz für Alt-Code:** Wenn du in diesem Verzeichnis arbeitest, darfst du unter keinen Umständen Dateien im Root-Verzeichnis oder im Alt-Code ändern, erstellen oder löschen. Nutze den Alt-Code ausschließlich lesend als fachliche Referenz.
- **UML-Modell Tabu:** Ignoriere `.mdj`-Dateien (StarUML) komplett (weder lesen noch analysieren noch ändern).
- **Backup-Dateien ignorieren:** Ignoriere alle `*.bak`-Dateien vollständig.

## Architektur-Prinzip: UML als Single Source of Truth (SSOT)
- **Model-First-Workflow:** Das StarUML-Modell ist die alleinige Single Source of Truth für Struktur, Abhängigkeiten, Signaturen und `#include`-Anweisungen. Es wird ausschließlich von mir gepflegt.
- **Stop-and-Report bei Struktur-Bedarf:** Wenn zur Umsetzung einer Aufgabe neue Klassen, Methoden, Member, Parameter oder `#include`-Abhängigkeiten fehlen, **implementiere keine Workarounds**. Stoppe, liste exakt auf, was im UML-Modell ergänzt werden muss (englische Bezeichner inkl. `a...`/`m...`-Benennung oder benötigte System-Header), und warte auf die Neugenerierung durch mich.

## Umgang mit generierten Dateien & User-Defined-Code (UDC)
- **Bedeutung von `mtt-v2-generatedfiles` (Wichtig!):**
  - Die Datei `mtt-v2-generatedfiles` listet alle vom Code-Generator erzeugten Dateien auf, jedoch mit einem **führenden Punkt (`.`)** als versteckte Dateien (z. B. `.MyClass.h`, `.MyClass.cpp`).
  - **Diese versteckten Dateien (`.<Dateiname>`) sind reine Generator-Artefakte und absolut tabu:** Du darfst sie **weder lesen noch analysieren noch ändern**.
  - **Zuordnung zum echten Quellcode:** Entferne den führenden Punkt (`.`), um den Namen der eigentlichen Quellcode-Datei zu erhalten (z. B. wird aus `.MyClass.h` in `mtt-v2-generatedfiles` die echte Datei `MyClass.h`).
- **Pflicht-Check vor Änderungen:** Prüfe vor jeder Dateiänderung, ob `.<Dateiname>` in `mtt-v2-generatedfiles` gelistet ist.
- **Strikte UDC-Regel für generierte Quellcode-Dateien (`<Dateiname>`):**
  - In Dateien, deren `.<Dateiname>` in `mtt-v2-generatedfiles` steht, darfst du **ausschließlich** innerhalb von `User-Defined-Code`-Blöcken schreiben:
    ```cpp
    // User-Defined-Code:<ID>
    // <your English code & comments here>
    // End-Of-UDC:<ID>
    ```
  - **Absolutes Verbot:** Ändere, lösche oder verschiebe **niemals** Code außerhalb dieser Blöcke (keine Signaturen, keine Klassendefinitionen, keine generierten Member) und verändere **niemals** die `User-Defined-Code`- oder `End-Of-UDC`-Marker-Zeilen selbst (inklusive der IDs).
- **Manuelle Dateien:** Dateien, für die *kein* `.<Dateiname>` in `mtt-v2-generatedfiles` existiert, darfst du frei bearbeiten.
- **Verbot von versteckten Hilfsfunktionen im UDC-Block (Kein Workaround!):**
  - Schreibe **niemals** eigene Hilfsfunktionen, freie Funktionen, komplexe Lambdas oder lokale Klassen/Structs innerhalb eines UDC-Blocks, nur um das Anlegen einer regulären Methode im UML-Modell zu umgehen.
  - Ein UDC-Block enthält **ausschließlich** die direkte Implementierungslogik genau dieser einen Methode.
  - Wenn eine Teilaufgabe sinnvollerweise in eine eigene Hilfsmethode oder Utility-Funktion ausgelagert werden sollte, **stoppe**, schlage sie mir als reguläre Methode für das StarUML-Modell vor (Phase 1) und warte auf die Neugenerierung.


### C++20, Namenskonventionen & Generator-Eigenheiten
- **Namenskonventionen (immer Englisch):**
  - Parameter: `a<UpperCamelCase>` (z. B. `aUserId`)
  - Member-Attribute: `m<UpperCamelCase>` (z. B. `mUserId`)
- **Automatische Konstruktor-Initialisierung:** Der Generator mappt Parameter (`a...`) automatisch auf gleichnamige Member (`m...`) im generierten Konstruktor-Code (außerhalb des UDC-Blocks). Schreibe **keine** redundanten Zuweisungen (`mX = aX`) in den Konstruktor-UDC.
- **Striktes `#include`-Verbot (für dich als Agent):**
  - **Wie der Generator arbeitet:** Der Generator erzeugt absichtlich **keine** `#include`-Direktiven in Header-Dateien (`.h`/`.hpp`). Stattdessen generiert er **alle** `#include`-Anweisungen automatisch und in der korrekten Reihenfolge oben in den Quelldateien (`.cpp`) – basierend auf den im StarUML-Modell gepflegten Abhängigkeiten.
  - **Deine Regel:** Du darfst **niemals** `#include`-Direktiven schreiben – weder in `.h`-Dateien noch in `.cpp`-Dateien, weder innerhalb noch außerhalb eines UDC-Blocks!
  - **Was passiert, wenn du es doch tust:** Alles außerhalb von UDC-Blöcken wird beim nächsten Generator-Lauf überschrieben; alles innerhalb von UDC-Blöcken zerstört die Include-Sortierung des Generators.
  - **Vorgehen bei fehlenden Headern:** Wenn beim Kompilieren ein Symbol oder Header (z. B. `<string_view>`, `<vector>`) fehlt, **stoppe**, nenne mir den fehlenden Header, und **ich** trage ihn im StarUML-Modell nach, damit der Generator ihn sauber in die `.cpp` schreibt.
- **Eigenheit bei `noexcept`:**
  - Der Generator versieht Methoden standardmäßig mit `noexcept`, sofern im UML-Modell keine Exception-Klasse an der Methode modelliert ist. Diese Logik arbeitet im Generator aktuell nicht 100 % zuverlässig.
  - Lasse dich von unerwarteten `noexcept`-Spezifizierern nicht irritieren und versuche nicht, Signaturen zu ändern.
  - Falls innerhalb einer als `noexcept` generierten Methode tatsächlich Exceptions geworfen/propagiert werden müssen, **stoppe und melde es mir**.
- **Plattformübergreifender Code (`#ifdef _WIN32` / Linux & Windows):**
  - Der Code soll perspektivisch unter Windows und Linux übersetzbar sein, aktuell wird primär unter Linux entwickelt/gebaut.
  - **Plattformspezifische Code-Pfade übernehmen:** Wenn im Alt-Code `#ifdef _WIN32` (oder ähnliche Plattform-Weichen) vorhanden sind, übernimm sowohl die Windows- als auch die Linux-Implementierung sauber in die UDC-Blöcke (sofern die Logik sinnvoll ist).
  - **Windows-spezifische Header ignorieren:** Da der Code-Generator keine Präprozessor-Constraints für `#include`-Direktiven unterstützt, dürfen **keine** Windows-spezifischen System-Header (z. B. `<windows.h>`, `<winsock2.h>`, `<io.h>`) im UML-Modell angefordert oder eingebunden werden.
  - **Vorgehen bei Windows-Headern:** Ignoriere fehlende Windows-Header vorerst, setze im `#ifdef _WIN32`-Block einen kurzen Marker-Kommentar (`// TODO(win32): Add Windows-specific header once generator supports conditional includes`) und stelle sicher, dass der Linux-Build (`make`) sauber durchläuft.
- **Modellierte Return-Variablen & Initialisierung:**
  - In StarUML werden Return-Variablen explizit mitmodelliert und vom Generator bereits vor dem UDC-Block deklariert (und optional initialisiert) sowie am Methodenende zurückgegeben.
  - **In Phase 1 (Modell-Spezifikation):** Gib bei jeder Methode mit Rückgabewert auch den **Namen der Return-Variable** und – sofern der Initialwert anhand der Logik bereits feststeht – den **konkreten Initialisierungswert** (z. B. `false`, `0`, `aDefaultValue`, `nullptr`) an, damit ich ihn direkt als Zuweisung im Modell hinterlegen kann.
  - **In Phase 3 (Implementierung):** Prüfe den generierten Code rund um den UDC-Block – deklariere die vom Generator bereits angelegte Return-Variable **nicht** ein zweites Mal im UDC-Block, sondern nutze sie direkt.

## Coding-Guidelines & Formatierung (C++20)
- **Deklaration lokaler Variablen (Pflicht):**
  - Deklariere **alle** lokalen Variablen einer Funktion/Methode (oder eines Blocks) gesammelt **ganz oben** am Anfang des jeweiligen Scopes – **nicht** erst kurz vor der ersten Verwendung mitten im Code.
  - Trenne den Deklarationsblock der lokalen Variablen immer durch exakt **eine Leerzeile** vom nachfolgenden Logik-/Code-Block.
  - **Beispiel:**
    ```cpp
    // User-Defined-Code:<ID>
    bool        result = aDefaultValue;
    std::string trimmedValue;

    if (!aName.empty())
    {
        // logic here...
    }
    return result;
    // End-Of-UDC:<ID>
    ```

## Build-System & Verifizierung
- **Sprachstandard:** C++20 (im Makefile festgelegt). Nutze modernes, sauberes C++20 (RAII, Smart Pointer, `std::string_view`, `std::optional`, `const`-Correctness).
- **Generierte Makefiles:** Alle `Makefile`-Dateien stammen ebenfalls aus dem UML-Modell und sind **schreibgeschützt**.
- **Verifizierung:** Führe nach Code-Änderungen die vorhandenen Make-Targets aus (z. B. `make`), um Kompilierbarkeit sicherzustellen.

## Migrations-Workflow: Ablauf-orientiertes Re-Write (3 Phasen)
- **Zielsetzung:** Dies ist kein 1:1-Port, sondern ein sauberes Re-Write entlang des Programmablaufs. Nutze den Alt-Code als fachliche Spezifikation: Übernimm bewährte Logik, aber bereinige Altlasten, globale Zustände und veraltete Idiome.

### Phase 1: Analyse & Modell-Spezifikation (Vorlage für StarUML)
Wenn wir einen neuen Programmabschnitt angehen:
1. Analysiere den Abschnitt im Alt-Code auf Fachlogik, Edge-Cases und Architektur-Verbesserungen.
2. Gleiche das mit den bereits vorhandenen Dateien (ohne führenden `.`) im neuen Projekt ab.
3. Liefere mir das **blanke Modell-Gerüst** für alle neuen/zu ändernden Klassen, Member (`m...`), Methoden, Parameter (`a...`), **Return-Variablen (inkl. Initialisierungswert, sofern bereits bekannt)**, Exceptions und benötigten System-Header.
4. **Wichtiges Format für Dokumentationen (Copy-Paste für StarUML):**
   - Formatiere die Beschreibung für jede Klasse und Methode exakt im folgenden Doxygen-Stil auf **Englisch**, aber **strikt ohne führende Kommentarzeichen (`//` oder `/* */`)**, da der Generator diese beim Export selbst hinzufügt.
   - **Regel für `@return`:** Wenn eine Methode **mindestens zwei nennenswerte Rückgabewerte bzw. -zustände** hat (z. B. `true`/`false`, Fehlercodes, gültiges Objekt vs. `nullptr`), dokumentiere diese unter `@return` immer als Doxygen-Liste (`- ...`). Bei nur einem allgemeinen Rückgabewert genügt eine einfache Zeile.
   ```text
   @brief Read a boolean attribute value.

   Parses the attribute string and compares it case-insensitively against "true".

   @param[in]     aName         The attribute name.
   @param[in]     aDefaultValue Value returned if attribute is missing.

   @return
   - `true` if the attribute value equals "true" (case-insensitive).
   - `false` if the attribute value does not equal "true".
