## Toucan2

Konfiguration für die beekeeb Toucan2. Die Shields `toucan` und `nice_view_gem` stammen aus [beekeeb/zmk-keyboard-toucan2](https://github.com/beekeeb/zmk-keyboard-toucan2) (MIT, siehe `boards/shields/toucan/LICENSE-beekeeb`).

- **Keymap:** `config/toucan.keymap`, abgeleitet von `config/piantor_pro_bt.keymap`.
- **Ebenen-Nummern:** `boards/shields/toucan/toucan_layers.h`.
- **Trackpad-Gesten:** `boards/shields/toucan/toucan.dtsi`.
- **Mac-Modus:** `boards/shields/toucan/toucan_mac_mode.c`.
- **Bluetooth-Einstellungen:** `config/toucan_left.conf` und `config/toucan_right.conf`.

### Tastenbelegung

Jede Hälfte hat 3 × 6 Tasten und 3 Daumentasten. In den Tabellen steht die linke Hälfte links von `‖`, die rechte rechts davon. Die Daumentasten sind von außen nach innen (links) bzw. von innen nach außen (rechts) aufgeführt.

- `A / Alt`: tippen = A, halten = Alt (Home-Row-Mod).
- `Entf / EXTRA 1`: tippen = Entf, halten = Ebene EXTRA 1.
- Leeres Feld: Die Taste macht dasselbe wie auf der Ebene darunter.
- `–`: Taste ohne Funktion.

#### Ebenen wechseln

| Ebene | So kommst du hin |
|---|---|
| QWERTZ | Grundebene |
| NUMBER | linke äußere Daumentaste (Rücktaste) oder rechte äußere Daumentaste halten |
| SYMBOL | linke mittlere Daumentaste (Leertaste) oder rechte mittlere Daumentaste (Enter) halten |
| EXTRA 1 | linke innere Daumentaste (Entf) halten |
| SYSTEM | NUMBER und SYMBOL gleichzeitig halten, z. B. Rücktaste + Enter |
| MAUS | automatisch, solange das Trackpad berührt wird |
| MAC (+ MAC NUM, MAC SYM, MAC EX1) | automatisch auf Bluetooth-Profil 2, siehe [Mac-Modus](#mac-modus) |

Hältst du NUMBER oder SYMBOL, scrollt das Trackpad statt den Zeiger zu bewegen.

#### QWERTZ

| | | | | | | ‖ | | | | | | |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Tab | Q | W | E | R | T | ‖ | Z | U | I | O | P | Ü |
| Esc | A / Alt | S / Strg | D | F | G | ‖ | H | J | K | L / Strg | Ö / Alt | Ä |
| Shift | Y | X | C | V | B | ‖ | N | M | , | . | - | Shift |
| | | | Rücktaste / NUMBER | Leertaste / SYMBOL | Entf / EXTRA 1 | ‖ | Win | Enter / SYMBOL | NUMBER | | | |

#### NUMBER

`1 (F1)`: tippen = 1, mit Strg = F1 (das Strg wird dabei nicht mitgeschickt). Shift + Ziffer gibt weiter das Zeichen (z. B. `$`).

| | | | | | | ‖ | | | | | | |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Nächster Titel | 1 (F1) | 2 (F2) | 3 (F3) | 4 (F4) | 5 (F5) | ‖ | 6 (F6) | 7 (F7) | 8 (F8) | 9 (F9) | 0 (F10) | ß |
| Play/Pause | – | – | Strg+Shift+← | Strg+Shift+→ | – | ‖ | ← | ↓ | ↑ | → | – | Lauter |
| Voriger Titel | – | Pos1 | Bild ↑ | Bild ↓ | Ende | ‖ | – | – | , | . | - | Leiser |
| | | | | | | ‖ | | | | | | |

#### SYMBOL

| | | | | | | ‖ | | | | | | |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| – | ! | " | § | $ | % | ‖ | & | / | ( | ) | = | ? |
| – | – | `\|` | `` ` `` | ~ | – | ‖ | [ | { | } | ] | `\` | Stumm |
| – | – | @ | ^ | ' | – | ‖ | # | + | < | > | M | Feststell |
| | | | | | | ‖ | | | | | | |

#### EXTRA 1

| | | | | | | ‖ | | | | | | |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| – | – | 7 | 8 | 9 | – | ‖ | – | 7 | 8 | 9 | – | Strg+Shift+Esc (Task-Manager) |
| – | – | 4 | 5 | 6 | – | ‖ | – | 4 | 5 | 6 | – | – |
| – | – | 1 | 2 | 3 | 0 | ‖ | 0 | 1 | 2 | 3 | – | – |
| | | | | | | ‖ | | | | | | |

#### MAUS

| | | | | | | ‖ | | | | | | |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| | | | | | | ‖ | | | | | | |
| | | | | | | ‖ | | | | | | |
| | | | | | | ‖ | | | | | | |
| | | | Rechtsklick | Linksklick | Mittelklick | ‖ | Linksklick | Mittelklick | Rechtsklick | | | |

#### SYSTEM

| | | | | | | ‖ | | | | | | |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Bootloader links | BT 0 | BT 1 | BT 2 = Mac | BT 3 | BT 4 | ‖ | | | | | | Bootloader rechts |
| BT-Profil löschen | USB | BLE | | | | ‖ | | | | | | Neustart |
| Studio entsperren | | | | | | ‖ | | | | | | Alle BT-Profile löschen |
| | | | | | | ‖ | | | | | | |

- **Bluetooth-Profile:** Q, W, E, R, T wählen Profil 0 bis 4. **E (Profil 2) ist der Mac** und schaltet den Mac-Modus ein. Alle anderen Profile schalten ihn aus.
- **USB / BLE:** legt fest, ob über USB-Kabel oder Bluetooth gesendet wird.
- **BT-Profil löschen** (Esc-Position) löscht die Kopplung des aktiven Profils. **Alle BT-Profile löschen** (rechts unten) löscht alle Kopplungen.
- **Bootloader:** Die linke Taste startet den Bootloader der linken Hälfte, die rechte den der rechten Hälfte.

### Mac-Modus

Auf **Bluetooth-Profil 2** (SYSTEM → E) schaltet die Firmware die Ebene MAC ein, auf allen anderen Profilen aus. Das passiert bei jedem Profilwechsel und nach jedem Neustart. Die Belegung bleibt fingergleich zu Windows. Die Mac-Ebenen liegen über den Windows-Ebenen und ändern nur die folgenden Tasten:

- **MAC (Grundebene):** Strg und Cmd sind getauscht. `S` und `L` sind beim Halten Cmd statt Strg, die Win-Daumentaste ist Strg. Strg+C wird also Cmd+C.
- **MAC NUM:** Cmd + Ziffer gibt die F-Taste. Cmd + Shift + Ziffer bleibt Cmd + Shift + Ziffer (Bildschirmfotos mit 3, 4, 5). Wort markieren mit Option+Shift+Pfeil, Pos1/Ende als Cmd+←/→.
- **MAC SYM:** sendet die Tasten des deutschen Mac-Layouts, damit dieselben Zeichen erscheinen wie unter Windows.
- **MAC EX1:** Cmd+Option+Esc (Sofort beenden) statt Strg+Shift+Esc.

#### MAC

| | | | | | | ‖ | | | | | | |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| | | | | | | ‖ | | | | | | |
| | | S / Cmd | | | | ‖ | | | | L / Cmd | | |
| | | | | | | ‖ | | | | | | |
| | | | | | | ‖ | Strg | | | | | |

#### MAC NUM

| | | | | | | ‖ | | | | | | |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| | 1 (Cmd: F1) | 2 (Cmd: F2) | 3 (Cmd: F3) | 4 (Cmd: F4) | 5 (Cmd: F5) | ‖ | 6 (Cmd: F6) | 7 (Cmd: F7) | 8 (Cmd: F8) | 9 (Cmd: F9) | 0 (Cmd: F10) | |
| | | | Option+Shift+← | Option+Shift+→ | | ‖ | | | | | | |
| | | Cmd+← | | | Cmd+→ | ‖ | | | | | | |
| | | | | | | ‖ | | | | | | |

#### MAC SYM

Gezeigt ist das Zeichen, das auf dem Mac erscheint, in Klammern die gesendete Tastenkombination.

| | | | | | | ‖ | | | | | | |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| | | | | | | ‖ | | | | | | |
| | | `\|` (Option+7) | | ~ (Option+N, Leertaste) | | ‖ | [ (Option+5) | { (Option+8) | } (Option+9) | ] (Option+6) | `\` (Option+Shift+7) | Stumm (Medientaste) |
| | | @ (Option+L) | ^ (Taste `<`) | | | ‖ | | | < (Taste `^`) | > (Shift+Taste `^`) | | |
| | | | | | | ‖ | | | | | | |

`^` und `<` sind vertauscht, weil macOS diese beiden Tasten bei ISO-Tastaturen vertauscht. Voraussetzung: Im Tastatur-Assistenten von macOS ist die Toucan als **ISO (Europa)** eingestellt.

#### MAC EX1

| | | | | | | ‖ | | | | | | |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| | | | | | | ‖ | | | | | | Cmd+Option+Esc (Sofort beenden) |
| | | | | | | ‖ | | | | | | |
| | | | | | | ‖ | | | | | | |
| | | | | | | ‖ | | | | | | |

### Trackpad

| Geste | Windows | Mac-Modus |
|---|---|---|
| Berühren | Ebene MAUS (Daumentasten = Klicks) | wie Windows |
| Zwei Finger wischen | scrollen | scrollen |
| NUMBER oder SYMBOL halten + wischen | scrollen | scrollen |
| Zoomen (zwei Finger auseinander/zusammen) | Strg + `+` / Strg + `-` | Cmd + `+` / Cmd + `-` |
| Drei Finger hoch | Win+Tab (Aufgabenansicht) | Ctrl+↑ (Mission Control) |
| Drei Finger runter | Win+D (Desktop) | F11 (Schreibtisch anzeigen) |
| Drei Finger rechts | Win+→ (Fenster rechts) | Ctrl+→ (nächster Space) |
| Drei Finger links | Win+← (Fenster links) | Ctrl+← (vorheriger Space) |

### Firmware bauen und flashen

GitHub → Actions → **Build Toucan2 firmware** → **Run workflow** (für die Piantor entsprechend **Build Piantor Pro BT firmware**). Gebaut wird nur manuell, nicht bei jedem Push. Dateien im Artefakt `toucan2-firmware`:

- `toucan_left rgbled_adapter nice_view_gem-seeeduino_xiao_ble-zmk.uf2` → linke Hälfte
- `toucan_right rgbled_adapter-seeeduino_xiao_ble-zmk.uf2` → rechte Hälfte
- `settings_reset-seeeduino_xiao_ble-zmk.uf2` → setzt gespeicherte Einstellungen zurück

Flashen: Hälfte per USB anschließen, auf der SYSTEM-Ebene die Bootloader-Taste dieser Hälfte drücken und die passende `.uf2`-Datei auf das erscheinende Laufwerk kopieren. Immer beide Hälften flashen.

Änderungen aus ZMK Studio überschreiben die Keymap aus der Firmware. Nach dem Flashen einer neuen Keymap deshalb in ZMK Studio „Restore Stock Settings“ ausführen.
