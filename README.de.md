# Futura

[🇬🇧 English](README.md) | 🇩🇪 Deutsch

**Eine retro-futuristische mechanische Low-Profile-Tastatur mit sichtbarer Platine.**

<p align="center">
  <img src="docs/images/hero.jpg" alt="Futura-Tastatur" width="900">
</p>

Futura ist die Tastatur, die ich haben wollte und nicht kaufen konnte: kabellos, low-profile, für den Mac gemacht, mit deutschem ISO-Layout, in Weiß mit orangen Akzenten. Platine, Gestell und Stabilizer habe ich selbst entworfen und meine Keycaps selbst gedruckt, angefangen im Mai 2026.

<p align="center">
  <img src="docs/media/reveal.webp" alt="Produktanimation" width="800">
</p>

## Besonderheiten

- **Sichtbare Platine:** kein klassisches Gehäuse. Die Platine sitzt auf einem 3D-gedruckten Gestell, und auf der Vorderseite sind keine Leiterbahnen zu sehen.
- **Flaches 75-%-Layout** mit 80 Tasten, ISO-DE-Beschriftung und ausschließlich Mac-Symbolen.
- **Selbst gedruckte Keycaps,** mit 0,2-mm-Düse gefertigt.
- **Eigene Stabilizer** für Low-Profile und Plate-Montage.
- **Bluetooth** mit 1200-mAh-Akku und Ein-/Ausschalter.
- **Eigener USB-C-Anschluss mit Ladeschaltung** auf der Platine.
- **Drehgeber,** Hotswap-Switches und orange Unterbeleuchtung mit 26 LEDs.
- **Magnetfüße,** die die Tastatur auf 5° anstellen.

## Warum ich sie gebaut habe

Meine erste mechanische Tastatur war eine günstige 60-%-„Gaming“-Tastatur mit hohem Profil und ANSI-Layout. Mit dem Studium kam ein MacBook, und ich habe das Tippen auf einer flachen Tastatur lieben gelernt. Apples Magic Keyboard war mir zu teuer und bot nichts von der Anpassbarkeit, die mich an mechanischen Tastaturen reizt.

Also habe ich mich durch mechanische Low-Profile-Tastaturen probiert:

- **NuPhy Air75 V2:** das beste Tippgefühl, und ich konnte Keycaps in meinem Stil dazukaufen. Aber sie hatte ANSI, und obwohl ich blind mit zehn Fingern schreibe, habe ich immer wieder Zeichen gesucht.
- **Lofree Flow Lite (ISO-DE):** endlich ein vertrautes Layout. Aber Low-Profile-Keycaps in ISO-DE sind sehr schwer zu finden, meist schlicht schwarz oder weiß. Die Screenshot-Taste über Backspace habe ich ständig versehentlich gedrückt, Home, End und die Bildtasten nie benutzt, und die doppelten Symbole für Mac und Windows waren unnötige Unruhe.

Dann entdeckte ich zwei Tastaturen von Work Louder. Die [KNOB](https://www.worklouder.cc/shop/keyboards/knob1) traf genau meinen Geschmack, Silber mit weißen Keycaps und orangen Akzenten, dazu eine Keycap-Form, die ich großartig fand. Sie hatte aber ANSI, lag über meinem Budget, und ihre Keycaps gab es nicht in ISO-DE mit den richtigen Zeichen. Beim [XYZ Work Board](https://www.worklouder.cc/shop/keyboards/xyz-work-board-2) ist die Platine auf einen gedruckten Stand geschraubt, was herrlich technisch aussieht, doch das kompakte ortholineare Layout und das Schwarz passten nicht zu mir.

Da habe ich beschlossen, meine eigene zu bauen und das Beste daraus zu verbinden: den offenen Look des Work Board, Keycaps nach dem Vorbild der KNOB, alle Tasten meines MacBooks und ein normales, versetztes Layout.

## Herausforderungen

- **Stabilizer:** Plate-montierte Low-Profile-Stabilizer habe ich nirgends zu kaufen gefunden. Ich habe sie selbst konstruiert und viele Iterationen gebraucht. Nur die Drähte stammen aus einem gewöhnlichen Stabilizer-Set.
- **Saubere Vorderseite:** Damit vorne keine Leiterbahnen zu sehen sind, musste alles sorgfältig platziert und geroutet werden.
- **Laden:** Durch die Position des Controllers war dessen USB-Buchse schlecht erreichbar. Ich habe eine externe USB-C-Buchse mit eigenem Lade-IC ergänzt. Trotz langer Suche habe ich dafür kein Vorbild gefunden.
- **Controller:** Den XIAO BLE habe ich gewählt, nachdem ich ihn in einem Video über eine ZMK-Tastatur gesehen hatte. Eine Platine mit nacktem Mikrocontroller habe ich mir damals noch nicht zugetraut.
- **Keycaps:** Gut lesbare Beschriftung und ein gutes Gefühl aus der 0,2-mm-Düse zu holen, hat viele Versuche gekostet.

## Technische Daten

| | |
|---|---|
| Layout | 75 %, 80 Tasten, ISO-DE |
| Switches | [Lofree Hades Low-Profile POM](https://www.lofree.co/products/hades-low-profile-pom-switches), Hotswap |
| Controller | Seeed Studio XIAO BLE (nRF52840) mit zwei MCP23017-I/O-Expandern |
| Verbindung | Bluetooth |
| Firmware | [ZMK](https://zmk.dev/) |
| Akku | 1200 mAh LiPo, mit Ein-/Ausschalter |
| Drehgeber | EC11, oberflächenmontiert |
| Beleuchtung | 3 Status-LEDs, 1 Lade-LED, 26 LEDs Unterbeleuchtung (orange) |
| Tippwinkel | flach, oder 5° mit den Magnetfüßen |
| Höhe | 2,3 cm (ohne Drehgeber) |
| Breite × Tiefe | etwa 32,5 × 13,5 cm |
| Gewicht | 417 g |

### Layout

<p align="center">
  <img src="docs/images/layout.svg" alt="Layout mit 80 Tasten in ISO-DE" width="900">
</p>

### Status-LEDs

| LED | Bedeutung |
|---|---|
| links | blinkt bei niedrigem Akkustand |
| Mitte | leuchtet bei bestehender Verbindung, blinkt, wenn gekoppelt werden kann |
| rechts | Feststelltaste ist aktiv |

Eine vierte LED in der Nähe der Ladebuchse zeigt an, dass der Akku lädt.

Alle LEDs sind orange. Du kannst auch andere Farben einlöten.

## Design

<p align="center">
  <img src="docs/images/glow.jpg" alt="Unterbeleuchtung vor dunklem Hintergrund" width="900">
</p>
<p align="center">
  <img src="docs/images/layers.jpg" alt="Explosionsansicht: Keycaps, Switches, Platine und Gestell" width="900">
</p>

Die Plate ist aus 1,5 mm starkem Acryl gelasert. Gestell, Keycaps und Stabilizer sind aus PLA gedruckt. Die orangen Zylinder sind Abstandshalter, die die Schrauben zu den Gewinden führen und Farbe ins Gestell bringen.

<p align="center">
  <img src="docs/images/knob.jpg" alt="Drehgeber" width="440">
  <img src="docs/images/keys.jpg" alt="Keycaps in Nahaufnahme" width="440">
</p>

## Du brauchst

### Mechanische Teile

| Anzahl | Teil |
|---|---|
| 1 | Plate, 1,5 mm Acryl, gelasert |
| 1 | Gestell, 3D-gedruckt |
| 4 | Abstandshalter, in Orange 3D-gedruckt |
| 1 Satz | Aufstellfüße, 3D-gedruckt |
| 80 | Lofree-Hades-Switches |
| 80 | Low-Profile-Keycaps deiner Wahl, passend zu den Switches |
| 3 | Stabilizer für Leertaste, Enter und Backspace (6 gedruckte Gehäuse und Stößel, Drähte aus einem gewöhnlichen Set) |
| 1 | Knopf, 3D-gedruckt (eines von vier Designs) |
| 4 | Schrauben M3 × 12 mm (Platine auf Gestell) |
| 4 | Einschmelzgewinde M3 4 × 4 (im Gestell) |
| 6 | Schrauben M2 × 4 mm (Stabilizer) |
| 6 | Einschmelzgewinde M2 3 × 3,5 (in den Stabilizern) |
| 8 | Neodym-Magnete, 6 × 2 mm |
| optional | Gummifüße zum Aufkleben, 8 mm Durchmesser, 3 mm hoch |

### Elektronik

| Anzahl | Teil | Bezeichner |
|---|---|---|
| 1 | Futura-Platine | |
| 1 | Seeed Studio XIAO nRF52840 | U1 |
| 2 | I/O-Expander MCP23017 (Adressen 0x20 und 0x21) | U2, U3 |
| 1 | LiPo-Laderegler MCP73831-2 | U4 |
| 80 | Diode, SOD-123 | D1–D80 |
| 80 | Hotswap-Sockel für Lofree Hades / Choc V2 | S… |
| 30 | LED, 0805 (26 Unterbeleuchtung, 3 Status, 1 Laden) | D81–D110 |
| 1 | TVS-Diode SMAJ5.0A | D111 |
| 1 | N-Kanal-MOSFET AO3400A | Q1 |
| 1 | EC11-Drehgeber mit Taster, SMD | SW1 |
| 1 | Schiebeschalter MSK12C02 | SW2 |
| 1 | USB-C-Buchse, nur Strom (GCT USB4135) | J3 |
| 1 | Akkustecker JST PH, 2-polig | J2 |
| 1 | LiPo-Akku, 1200 mAh | |
| 1 | doppelseitiges Klebepad für den Akku | |
| 2 + 2 | Kondensatoren 0805: 100 nF und 4,7 µF | C1–C4 |
| 30 | Widerstand 0805, 330 Ω | R1–R29, R34 |
| 2 + 2 | Widerstände 0805: 4,7 kΩ und 5,1 kΩ | R32, R33, R37, R38 |
| 1 + 1 | Widerstände 0805: 100 Ω und 100 kΩ | R30, R31 |
| 1 | Widerstand 0805, 2 kΩ (siehe unten) | R36 |

Die vollständige Liste mit allen Bezeichnern steht in [`hardware/pcb/fabrication/bom.csv`](hardware/pcb/fabrication/bom.csv).

## Dateien

| Pfad | Inhalt |
|---|---|
| [`hardware/pcb/`](hardware/pcb/) | KiCad-Projekt, Schaltplan als PDF |
| [`hardware/pcb/fabrication/`](hardware/pcb/fabrication/) | Gerber-Dateien, Stückliste, Bauteilpositionen |
| [`hardware/plate/plate.dxf`](hardware/plate/plate.dxf) | Plate zum Laserschneiden |
| [`hardware/stand/stand.stl`](hardware/stand/stand.stl) | Gestell, das die Platine trägt (2 Teile) |
| [`hardware/stand/spacers.stl`](hardware/stand/spacers.stl) | die 4 orangen Abstandshalter |
| [`hardware/stand/tilt-feet.stl`](hardware/stand/tilt-feet.stl) | 2 magnetische Aufstellfüße |
| [`hardware/stabilizer/case.stl`](hardware/stabilizer/case.stl), [`actuator.stl`](hardware/stabilizer/actuator.stl) | Stabilizer-Teile, jede Datei 3-mal drucken (je 2 Teile) |
| [`hardware/knobs/`](hardware/knobs/) | vier Knopf-Designs: `half`, `middle`, `inner_cross`, `outer_cross` |
| [`firmware/`](firmware/) | ZMK-Konfiguration, eigenes Modul, fertige Firmware |

Das KiCad-Projekt enthält die Footprints in den Projektdateien und öffnet deshalb ohne Zusatzbibliotheken. Die 3D-Modelle einiger Bauteile liegen nicht bei, sie fehlen in der 3D-Ansicht.

## Hinweise zum Bau

- Der Prototyp wurde von Hand gelötet.
- In `plate.dxf` wird nur die Ebene `Acrylic Plate` geschnitten (etwa 324 × 133 mm). Die Ebene `Dimensions` dient zur Orientierung.
- Gestell und andere Teile sind mit 0,4-mm-Düse gedruckt, feine Teile mit 0,2-mm-Düse.
- Der Akku wird mit einem doppelseitigen Klebepad unten an der Platine befestigt.
- Einschmelzgewinde machen die Schraubverbindungen im Gestell und in den Stabilizern stabiler.

## Bekannte Fehler dieser Platinenversion

Lies das, bevor du die Platine bestellst oder lötest.

- **D111 (TVS-Diode):** Das Symbol zeigt keine Richtung. Der Strich muss **zur USB-C-Buchse J3** zeigen. Andersherum funktioniert das Laden nicht.
- **R36 (Ladestrom):** In der Stückliste stehen 2 kΩ (etwa 500 mA). Der Prototyp nutzt 3,9 kΩ (etwa 256 mA), damit weniger Wärme entsteht.
- **Polung des Akkus:** Prüfe sie vor dem Anschließen. Pin 1 von J2 ist Plus.
- **Stecke den USB-Anschluss des XIAO und die Ladebuchse J3 nie gleichzeitig an,** solange der Schalter an ist. Sonst laden zwei Lader dieselbe Zelle.
- Bei ausgeschalteter Unterbeleuchtung kann ein sehr schwaches Glimmen bleiben.
- Die Tastenmatrix hat beim Testen einmal nicht mehr reagiert. Aus- und Einschalten hat geholfen.

## Firmware und Bedienung

J3 (USB-C auf der Platine) lädt nur den Akku. Zum Flashen und zum Tippen am Kabel nutzt du den USB-Anschluss des XIAO.

### Fertige Firmware flashen

1. Verbinde den XIAO per USB und drücke zweimal seinen Reset-Knopf. Er erscheint als Laufwerk.
2. Kopiere [`firmware/futura.uf2`](firmware/futura.uf2) auf das Laufwerk.
3. Wähle am Mac die Eingabequelle **Deutsch**, sonst stimmen Umlaute und Zeichen nicht.

### Selbst bauen

Du brauchst eine [ZMK-Toolchain](https://zmk.dev/docs/development/local-toolchain/setup). Die Firmware des Prototyps wurde mit ZMK-Commit `641514a9` gebaut. Diese Befehle wurden in dieser Ordnerstruktur nicht ausprobiert:

```bash
cd firmware/zmk-config
west init -l config
west update
west build -s zmk/app -b xiao_ble//zmk -- -DSHIELD=futura -DBOARD_ROOT="$PWD" -DZMK_CONFIG="$PWD/config" -DZMK_EXTRA_MODULES="$PWD/../zmk-module-futura-status"
```

### Tasten und Drehknopf

| Eingabe | Funktion |
|---|---|
| F-Tasten | Helligkeit, Mission Control, Spotlight, Medien und Lautstärke (F5 und F6 sind noch ohne Funktion) |
| Fn + F-Tasten | F1–F12 |
| Knopf drehen / drücken | Lautstärke / Stumm |
| Fn + drehen / Fn + drücken | Bildschirmhelligkeit / Mac sperren |
| Fn + 1, 2, 3 | Bluetooth-Profil wählen; gedrückt halten koppelt neu |
| Fn + B | Unterbeleuchtung an/aus |
| Fn + Einfg / Entf | Bootloader / Neustart |
| Fn + rechte Shift (halten) + drehen | Helligkeit der Unterbeleuchtung |
| Fn + Pfeiltasten | Bild auf, Bild ab, Pos1, Ende |

Nach 30 Sekunden ohne Eingabe gehen die Lichter aus, nach 3 Minuten schläft die Tastatur. Aus dem Schlaf wecken sie nur einige Tasten (zum Beispiel Esc, R, Leertaste, Pfeil rechts) und ein Druck auf den Knopf.

## Im Einsatz

<p align="center">
  <img src="docs/media/typing.webp" alt="Tippen auf der Futura" width="640">
</p>
<p align="center">
  <a href="docs/media/typing.mp4">Tippvideo mit Ton</a> · <a href="docs/media/reveal.mp4">Produktvideo</a>
</p>

## Galerie

<p align="center">
  <img src="docs/images/photo-desk.jpg" alt="Die fertige Tastatur" width="900">
</p>
<p align="center">
  <img src="docs/images/desk.jpg" alt="Render auf einem Schreibtisch" width="440">
  <img src="docs/images/room-close.jpg" alt="Render, Nahaufnahme auf einem Schreibtisch" width="440">
</p>

## Lizenz

- **Hardware-Entwürfe** (Platine, Plate, Gestell, Stabilizer, Knopf, Layout): [CC BY-NC-SA 4.0](LICENSE). Du darfst Futura mit Namensnennung nachbauen und ändern, nicht kommerziell, und musst Änderungen unter derselben Lizenz weitergeben.
- **Bilder und Videos:** alle Rechte vorbehalten.
- **Firmware:** basiert auf [ZMK](https://github.com/zmkfirmware/zmk) (MIT). Die Futura-eigenen Dateien stehen ebenfalls unter MIT.

### Fremde Bestandteile des Entwurfs

- Mehrere Footprints (Dioden, LEDs, Drehgeber und die Hotswap-Footprints, die ich für die Hades-Switches angepasst habe) stammen aus [ScottoKeebs](https://github.com/joe-scotto/scottokeebs) von Joe Scotto, CC BY-NC-SA 4.0.
- Footprint und Symbol des XIAO stammen von [Seeed Studio](https://wiki.seeedstudio.com/XIAO_BLE/) (CC BY-SA 4.0).

**Keycaps:** Ihre Form orientiert sich an den Keycaps der [KNOB](https://www.worklouder.cc/shop/keyboards/knob1) von Work Louder. Ich habe sie für meine eigene Tastatur nachmodelliert und gedruckt, die Keycap-Dateien sind deshalb nicht enthalten.

Alle übrigen Entwürfe sind meine eigene Arbeit. Das offene Gestell ist vom XYZ Work Board von Work Louder inspiriert. Dieses Projekt steht in keiner Verbindung zu den genannten Marken.

Erstellt von Robin Mayer.
