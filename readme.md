[toc]

_Diese README soll einen kurzen Überblick über Projekt, Gruppenmitglieder, Codestruktur (Applikation und Tests) und eine Übersicht über die implementierten Funktionen der UI geben. Abschließend folgt ein kurzes Resümee und eine Auflistung von Funktionen die nicht umgesetzt wurden._

## Die Gruppe

Gruppenname: **CACHE ME IF YOU CAN**

Gruppenmitglieder:

| _Name_ | _Matrikelnummer_ | _Commits unter_ |
| - | - | - |
| Bill Darius Bene Fomoudjou | 100873 | bibe3220 |
| Franz Linden | 101052 | ceng6078 |
| Cedric Macaire Ngandeu Ngandeu | 100114 | frli6498 |
| Dennis Kramp | 100952 | dekr3988 |

## Das Projekt

Im Modul Software Engineering 1 hat unsere Gruppe sich unter dem Titel _Systemspezifikation einer Waschanlage für Personenkraftfahrzeuge_ zusammengefunden und eine Portalwaschanlage aus Softwaresicht spezifiziert. Folglich haben wir uns im Modul Software Engineering 2 an die Umsetzung anhand dieser Spezifikation gemacht.

> [!note] Commit-History
> _Zunächst sei angemerkt, dass sich alle Teilnehmer dieser Gruppe in wesentlichem Maße am Projekt beteiligt haben. Es gab über den gesamten Projektzeitraum regen Austausch über Ablauf, Umsetzung, Codestil und anderen Dingen die zur Umsetzung nötig waren. Trotz aller Kommunikation kam es im Repository zu viel Redundanz, weil die initiale Strategie des Branching nicht ideal funktioniert hatte und durch simultane Arbeit zu dutzenden Merge-Konflikten auf den `main`-Branch geführt hat. Die Auflösung dieser Konflikte war so zeitintensiv, dass entschieden wurde Merges manuell und lokal abzuwickeln. Aufgrund dessen sind unsere Commits/Pushes leider nicht repräsentativ für die tatsächlich geleistete Arbeit der jeweiligen Gruppenmitglieder._

Initial wurden alle Basisklassen nach dem Klassendiagramm aus SE1 implementiert (<a href="https://gitlab.bht-berlin.de/dekr3988/se2-cache-me-if-you-can/-/tree/class-diagram-implemented-and-instantiated?ref_type=tags">Implementierung der Basisklassen</a>). Nach dieser Umsetzung wurde begonnen am Grundkonstrukt zwischen Simulation und Businesslogik zu arbeiten.

Während der Implementierung wurde zunehmend klarer, dass wir uns insgesamt wesentlich zu viel vorgenommen hatten, als dass wir es in diesem Semester vollständig hätten umsetzen können. Aus diesem Grund findet sich weiter in diesem Dokument eine Liste von Funktionen und die ursprunglich angedacht waren, dann aus Zeitgründen nicht umgesetzt wurden.

Direkt zu Beginn unserer Implementierung mussten wir einen konzeptionellen Fehler eingestehen. Im <a href="https://gitlab.bht-berlin.de/dekr3988/se2-cache-me-if-you-can/-/blob/main/app/core/HardwareManager.cpp?ref_type=heads">`HardwareManager`</a> wurden alle Sensoren und Aktoren direkt mit `new` erzeugt. Dadurch entstanden mehrere Nachteile:

- Die Lebenszeit musste manuell verwaltet und die Objekte explizit wieder gelöscht werden.
- Es wäre sauberer gewesen, wenn der Konstruktor eine Liste an Sensoren und Aktoren von außen erhalten hätte. Somit hätte Qt als Parent-Owner oder Smart-Pointer-Management die Lebenszyklen übernehmen können.
- Da wir `new` verwendeten, lagen überall Pointer vor, die mit `->` dereferenziert werden mussten. Ein nachträgliches Refactoring auf Value-Semantik hätte großen Umbauaufwand bedeutet.

Ergänzend erschwert diese Architektur das Testen massiv. <a href="https://gitlab.bht-berlin.de/dekr3988/se2-cache-me-if-you-can/-/blob/main/app/core/HardwareManager.cpp?ref_type=heads">`HardwareManager`</a> ist keine reine Business Logic Class, sondern bildet einen Composition Root. Es werden konkrete Sensor- und Aktor-Instanzen erzeugt, sowie der <a href="https://gitlab.bht-berlin.de/dekr3988/se2-cache-me-if-you-can/-/blob/main/app/core/SensorMonitorService.cpp?ref_type=heads">`SensorMonitorService`</a>, verbindet diese Instanzen untereinander und verwaltet deren Lebenszyklus. Durch das direkte Erzeugen aller Abhängigkeiten innerhalb der Klasse ist es unmöglich ein Dependency Injection Pattern zu nutzen.

Mit Blick auf das Unit Testing standen uns daher drei Optionen offen:

1. Refactoring zur Dependency Injection, bei dem Sensoren, Aktoren und der Sensor Monitor Service von außen in den Konstruktor injiziert werden.
2. Die aktuelle Architektur als Integrationstest zu testen. Dies liefert funktionale Sicherheitstests, ist jedoch kein reiner Unit Test.
3. Factory Injection Pattern, bei dem `HardwareManagerTestable` von <a href="https://gitlab.bht-berlin.de/dekr3988/se2-cache-me-if-you-can/-/blob/main/app/core/HardwareManager.cpp?ref_type=heads">`HardwareManager`</a> erbt und Methoden wie `createSensor` und `createActuator` überschreiben würde, um Mocks zurückzugeben.

Wir haben uns für Option 2 entschieden, da wir ohnehin Integrationstests benötigen und dies im Zeitrahmen praktikabel war. Abhängigkeiten, die leicht mockbar waren, wurden separat in Unit Tests getestet. Dieses Testprojekt ist namentlich als Integrationstest geprefixed, um diesen Charakter zu verdeutlichen. Für den <a href="https://gitlab.bht-berlin.de/dekr3988/se2-cache-me-if-you-can/-/blob/main/app/core/SensorMonitorService.cpp?ref_type=heads">`SensorMonitorService`</a> existiert ein separater Unit Test. Der Integrationstest des HardwareManagers prüft ausschließlich den Zusammenschluss der realen Implementierungen.

_Auch wenn es einige Herausforderungen gab, sind wir sehr stolz auf unsere Arbeit und die Umsetzung des Projekts. Wir hoffen, dass es Ihnen ebenso gefällt._

### QT-Projektstruktur

Unser Gesamtprojekt heißt `Waschanlage` und alle Unterprojekte werden in der Datei `Waschanlage.pro` definiert bzw. eingebunden. Diese umfassen unser Hauptprojekt `app`, welches die gesamte Implementierung der Waschanlage sowie alle Unit-, Integrations- und Systemtests enthält. Unser Hauptprojekt `app` beinhaltet unter anderem die beiden Ordner `core/` und `include/`, wobei das `include`-Verzeichnis unsere Headerdateien, Enums und Interfaces (relevant für Tests, zur Dependency Injection) enthält und `core/` die entsprechenden Source Files.

#### Waschphasen

Unsere Waschphasen gliedern sich mit Ausnahmen in grundlegend in drei verschiedene Kategorien:

1. Phase mit Portal: Phase die das Portal bewegen, ohne Verwendung von Bürsten

2. Phase mit Portal u. Bürste: Phase mit Portalbewegung und Bürstenbewegung

3. Zeitbasierte Phase: Keine Bewegung von Portal oder Bürste, ausschließlich zeitkontinuierlich ist.

Die Kategorien 1 und 2 decken insgesamt acht der zehn Phasen ab: Aktivschaum, Trocknen, Schaumwachs, Insektenlöser, Hauptwäsche, Polieren, Vorwäsche und Klarspülen. Diese Phasen werden durch die Klasse <a href="https://gitlab.bht-berlin.de/dekr3988/se2-cache-me-if-you-can/-/blob/main/app/core/phases/PortalBasedWashPhase.cpp">`PortalBasedWashPhase`</a> abgebildet. Die Klasse implementiert durch drei Betriebsmodi, Portalbewegung ohne Bürsten, mit Bürsten oder mit Trockner, die Funktionalität all dieser Phasen. Die konkrete Phase überschreibt `initializeHardware` und `shutdownHardware`, um phasenspezifische Anpassungen wie z. B. Flüssigkeiten zu steuern.

Zwei Phasen stellen Sonderfälle dar:

Radwäsche: Benötigt sowohl Portalbewegung als auch Bürsten, verwendet jedoch spezielle Bürsten ausschließlich für die Räder.

Trocknen: Gehört zur Kategorie "Portal mit", benötigt aber zusätzlich die Bewegung des Trockners, der im Gegensatz zu den Bürsten nicht über Drucksensoren gesteuert wird.

Die Unterbodenwäsche bildet die einzige Phase der Kategorie "zeitbasiert" und unterscheidet sich im Ablauf wesentlich von allen anderen.

### Tests

Es wird die Logik aller UI-unabhängigen Klassen in Form von Unit-Tests, Integrationstests und Systemtests getestet. Einschränkung zum vorgenannten stellen Klassen dar die naive Getter/Setter Methoden bereitstellen. Folgend entfallen Unit Tests für die Klassen `Hardware`, `Sensor` und `Actuator`.

Viele unserer Tests verwenden ähnliche Mocks und Funktionalitäten, weshalb wir oft Code von einem Testprojekt ins nächste kopiert haben. Das führte zu viel Redundanz. Positiv war dabei, dass sich unsere Mock-Klassen im Laufe der Zeit stetig verbessert haben. Sauberer wäre es jedoch gewesen, häufig genutzte Mocks in ein gemeinsames Verzeichnis auszulagern, per include einzubinden und wiederzuverwenden.

Einige unserer Tests sind stark zeitabhängig. Die Timings variieren je nach Geräteleistung – was bei einem Gerät funktioniert, kann bei einem anderen fehlschlagen. Zudem kam es vor, dass ein Test beim ersten Durchlauf erfolgreich war, beim zweiten jedoch nicht.

Bei all diesen Tests findet sich ein Kommentar mit dem Prefix `NOTE`, der die jeweiligen Details erläutert. Besonders kritisch sind dabei Tests, die die Bürstenfunktionalität der `PortalBasedWashPhase` verwenden. Diese Phase aktualisiert ihre Werte in 1ms-Intervallen (siehe `unittest_MainWash`).

Mögliche Lösungsansätze wären:

- **Entfernung der Tests:** Falls die Testunsicherheit zu häufig Problemen führt.
- **Implementierung von Flags in der `PortalBasedWashPhase`:** Insbesondere im Bürsten-Betriebsmodus könnten Flags eingeführt werden, auf die gewartet wird, um den Ablauf deterministischer zu gestalten.

Dies betrifft speziell den Übergang von **"Fahrzeug erkannt (Initialisiere Hardware)"** zu **"Warten bis Bürsten bereit"**. Dabei werden die in `InitializeHardware` mit Startwerten initialisierten Bürsten hochgefahren und beginnen in 1ms-Intervallen ihre Werte zu aktualisieren. Ein fester Prüfwert für die Startwerte existiert nicht, sodass der Test nicht immer erfolgreich ist.

- Bei **11ms** hatten wir eine Erfolgsquote von ca. 75%.
- Mit jedem weiteren Millisekunden-Schritt steigt die Wahrscheinlichkeit, dass sich die Startwerte bereits verändert haben.
- Bei **10ms** waren die Werte noch nicht gesetzt.

Die gesamte Ereigniskette läuft ohne Unterbrechung ab:
`Fahrzeug erkannt (Initialisiere Hardware)` → `Warten bis Bürsten bereit` → `Bewege Portal entlang des Fahrzeugs`

Letztendlich haben wir uns dazu entschlossen, die beiden von einer Millisekunde abhängigen Tests auszukommentieren, sie aber aus dokumentarischen Gründen im Code zu behalten. Es handelt sich um die Tests `testInitializeHardware` und `testBrushInitialization` im Unit Test `unittest_MainWash` in der Datei `tst_mainwash`.

#### Erster Unit Test (`WashPlant`)

`unittest_WashPlant` war unser Unit-Test-Prototyp und enthält daher auch einige leere oder unbenutzte Funktionen. Ziel war es, zunächst eine generische Testgrundstruktur zu schaffen, die wir für weitere Tests wiederverwenden konnten – z. B. die Funktionen `cleanupTestCase`, `createValidPhaseList` und `createMixedPhaseList`.

Im Rahmen des Tests der `WashPlant`-Klasse wurden verschiedene Ansätze erprobt, um Mocking- und Abhängigkeitsprobleme zu lösen, darunter:

- **Dependency Injection – Factory Pattern**
- **Dependency Injection – Wrapper-Klassen (Interfaces)**
- Verwendung von `defines`

Zwar hätte man alles konsequent über Dependency Injection abbilden können, allerdings wurde aus dokumentarischen Gründen bewusst auch der Einsatz von `defines` gezeigt. Konkret geht es um:

```cpp
DEFINES += TESTING_MODE
```

Diese Direktive wird in der `unittest_WashPlant.pro` gesetzt und in `WashPlant.cpp` über `#ifndef/#endif` abgefragt. So lässt sich das Einbinden der UI-Datei `mainwindow.h` vermeiden. Zusätzlich wird dadurch auch der Aufruf des UI-Elements selbst unterbunden:

```cpp
((MainWindow *)parent())->getSimManager()->stopCurrentSimulation();
```

Auch dieser Teil hätte durch **Dependency Injection via Wrapper-Klasse** umgesetzt werden können – beispielsweise durch eine abstrakte Klasse `ISimulationManagerWrapper` mit einer `pure virtual` Methode. Daraus ergeben sich zwei Implementierungen:

- **Produktive Klasse:** Implementiert das Interface und delegiert an die Originalfunktion im `MainWindow`.
- **Mock-Klasse:** Überschreibt die Methode und setzt z. B. ein Flag wie `stopSimulationCalled` auf `true`.

---

**Ziel des Ganzen:**
Getestet werden soll ausschließlich die funktionale Logik des Programms – ohne direkte Abhängigkeit zu UI-Elementen.

#### Umsetzungsbeschreibung Waschphasen

Aufbauend zu der vorangegangenen Ausführung von identischen Waschphasen wird für jeden Betriebsmodus der Klasse `PortalBasedWashPhase`, welche die Phasen-Logik beinhaltet, eine Phase repräsentativ für alle artverwandten Phasen getestet – sowie explizit die einzelnen Spezialfälle.

Damit haben wir als die drei einzeln zu testenden Spezialfälle:

- **Radwäsche**
- **Unterbodenwäsche**
- **Trocknen**

Repräsentativ getestet werden außerdem:

- Für **"Nur Portal"**: die Phase **Klarspülen** (`Rinse`)
- Für **"Portal + Bürste"**: die Phase **Hauptwäsche** (`MainWash`)

Vergleicht man die Unit Tests `Rinse` und `MainWash`, zeigt sich, dass diese weitgehend redundant sind. Sie unterscheiden sich hauptsächlich im Setzen bestimmter Aktoren und deren Werte – zusätzlich testet `MainWash` die Bürstenlogik.

Da jeder weitere Waschphasentest nahezu identisch zu einem der beiden wäre, wurde auf deren Implementierung verzichtet.

#### Integrationstest

Wie bereits zuvor im Punkt zum `HardwareManager` erwähnt, stellt die Klasse unseren ersten Integrationstest dar. Neben diesem wird der `HardwareManager`, wo möglich, auch klassisch als Unit Test getestet – dies wurde oben bereits ausführlich beschrieben.

Im Rahmen des Integrationstests wird der `HardwareManager` im Zusammenspiel mit den Klassen `SensorMonitorService`, `Sensor` und `Actuator` getestet. Dabei wird insbesondere die korrekte Weitergabe von Signalen überprüft. Diese Signale können unter anderem eine Notfall-Stopp-Bedingung auslösen, etwa wenn ein Sensor seinen erlaubten Wertebereich überschreitet.

Trotz vieler Überlegungen ist uns kein sinnvoller zweiter Integrationstest eingefallen. Der bestehende Integrationstest in Kombination mit dem Systemtest deckt bereits nahezu alle relevanten Komponenteninteraktionen ab. Zudem haben wir bewusst auf größere Tests mit umfassendem Inhalt gesetzt, um möglichst viele essenzielle Fälle abzudecken.

Wir hoffen, dass die Qualität der Tests deutlich macht, wie viel Aufwand und Sorgfalt in ihre Umsetzung geflossen ist.

#### Systemtest

Unser Systemtest besteht aus der Abarbeitung eines kompletten Waschprogramms – die Waschanlage erhält dabei eine festgelegte Abfolge von Waschphasen, welche vollständig und erfolgreich durchlaufen werden müssen.

Jede Phase greift dabei auf die erforderlichen Sensoren und Aktoren zu, um ihren regulären Ablauf auszuführen. Sobald alle vorgesehenen Phasen erfolgreich abgeschlossen wurden, gilt der Test als bestanden.

Folgende Klassen sind Bestandteil dieses Systemtests:  
`WashPlant`, `HardwareManager`, `Hardware`, `Sensor`, `Actuator`, `Washphase`, `PortalBasedWashPhase`, `ActiveFoam`, `Drying`, `FoamWax`, `InsectRepellent`, `MainWash`, `Polish`, `PreWash`, `Rinse` sowie verschiedene Enums und Interfaces.

Damit deckt der Systemtest nahezu alle Klassen der gesamten Logik ab.

## UI-Beschreibung

Das User Interface ist nicht vollkommen statisch und erfordert entsprechend Nutzerinteraktionen, um einen Waschablauf durchzuführen.

Das UI teilt sich in zwei Fenster auf, in Haupt- und Terminalfenster.

|Hauptfenster|Terminalfenster|
|-|-|
|![Mainwindow](mainwindow.png)|![Terminalwindow](terminalwindow.png)|

### Hauptfenster

Das Hauptfenster lässt sich in 4 Bereiche aufteilen. Von diesen sind zwei eigens implementierte Overlay-Menüs, die bei Bedarf ein- und ausgeklappt werden können.

- Am linken Bildrand zu sehen ist der Konfigurationsbereich
- Am rechten Bildrand ist der Simulationsstatus, u.a. mit Sensor und Aktor Werten
- Im oberen Bildbereich ist die Flüssigkeitsanzeige und die Lichtschranke zu sehen
- Darunter ist der Hauptbereich.

### Terminal

Das Terminalfenster öffnet sich mit Abschluss der Konfiguration und beinhält:

- Not-Aus Knopf, stoppt den gesamten Prozess und gibt Steuerung frei.
- Karteneingabe, started den Waschvorgang
- Zeigt initial die Aufforderung zum Einfahren als auch die aktuelle Waschphase an.

### Durchlauf

| # | Thema | Beschreibung|
| - | - | - |
| 1 | Festlegen des Waschprogramms | Im Auswahlmenü kann ein beliebiges Waschprogramm konfiguriert werden oder eine Vorauswahl von Phasen (Basic, Premium, Full) geladen werden |
| 2 | Auswahl des Fahrzeugs | Alle Fahrzeuge haben unterschiedliche Dimensionen, um die Sensorerkennung und folglich die Aktorbewegung entlang des Fahrzeugs darzustellen |
| 3 | Konfiguration bestätigen | Etwas im Menü herunterscrollen, um die Konfiguration mit Button-Click zu bestätigen |
| 4 | Fahrzeug positionieren | Es öffnet sich rechts das Simulationsfeld und das Terminalfenster mit Aufforderung das Fahrzeug einzufahren (Ab jetzt kann das Fahrzeug bewegt werden: `↑ ; ↓` oder `W ; S` ) |
| 5 | Fahrzeug positioniert | Befindet sich das Fahrzeug zwischen den Lichtschranken, kann der Waschvorgang mit Klick auf dem Kartenslot im Terminal ausgelöst werden |
| 6 | Start Waschprogramm | Das Waschprogramm läuft ab. (Das Fahrzeug kann nicht bewegt werden) |

## Nicht umgesetzte Funktionen

| Thema | Beschreibung |
| - | - |
| Resizing | Das Hauptfenster reagiert nur bedingt auf Resizes. Alle Zeichenobjekte sind statisch, in Relation zur initialen Fenstergröße |
| Klassenimplementierung | `Terminal`, `Card`, `MaintenanceProgram` wurden nicht umgesetzt bzw. sind redundant geworden |
| Handling von Sensor Fehlern | Es gibt kein elegantes Umgehen für den `SensorErrorHandler` i.V.m. der `ErrorSeverity` |
| UI Marker | Alle Marker für Aktoren/Sensoren sind statisch und nicht an den tatsächlichen Positionen der Anlage |
| Darstellung Trockner | Es sollte analog zur Bürste auch ein Trocknerobjekt geben |
| Kollisionshandling | Keine Kollisionsprüfung von _Painted-Objects_. Fahrzeug kann bspw. durch das Portal durch, wenn es im Weg ist. |
| Out-Of-Bounds | Es gibt keine Prüfung ob das Fahrzeug im Sichtbereich ist |
| Dynamische Flüssigkeitsanzeige | Es fehlt die Umsetzung vom Flüssigkeitsabfluss aus den Tanks (inkl. Pegelstanddarstellung) |
| Fortschrittsanzeige | Es sollte ein ETA berechnet werden, wie lange eine Phase läuft und als visuelles Feedback dargestellt werden |

## Begriffserklärungen

### Dependency Injection (DI)

**DI** ist ein Architekturprinzip, bei dem Abhängigkeiten einer Klasse von außen "injiziert" statt intern erstellt werden.
--> **Beispiel**: Anstatt `new Sensor()` im Konstruktor aufzurufen, wird `Sensor* sensor` als Parameter übergeben.
**Vorteil**: Bessere Testbarkeit (Mocks / Stubs möglich), lose Kopplung, einfacheres Refactoring.

### Composition Root

Die **Composition Root** ist der zentrale Einstiegspunkt einer Anwendung, an dem alle Abhängigkeiten zusammengestellt werden.
--> Hier entscheidet der Code, welche konkreten Implementierungen (z.B. `RealSensor`, `MockSensor`) in welche Klassen injiziert werden.
**Beispiel**: `main.cpp` ruft `new HardwareManager(realSensor, realActuator)` auf.
**Vorteil**: Klare Trennung von Abhängigkeitsauflösung und Business Logic.

### Factory Injection

**Factory Injection** ist ein Workaround für fehlende DI:
Anstatt alle Abhängigkeiten von außen zu injizieren, überschreibt eine abgeleitete Testklasse Factory-Methoden (`createSensor()`), die im Produktivcode `new RealSensor()` und im Testcode `new MockSensor()` liefern.
**Vorteil**: Ermöglicht Mocking ohne komplettes DI-Refactoring.
**Nachteil**: Komplexer und weniger transparent als reines DI.
