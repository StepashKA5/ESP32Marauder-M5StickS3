# Legal notice

This repository distributes a port of [ESP32 Marauder](https://github.com/justcallmekoko/ESP32Marauder),
a dual-use wireless testing toolkit. Read this page before you flash, use or redistribute it.

## Licence

Upstream ESP32 Marauder is licensed under **AGPL-3.0**. This fork keeps the same licence:
if you distribute binaries or a modified version, you must publish the corresponding source
under AGPL-3.0 as well.

Bundled third-party libraries keep their own licences and copyright:

| Component | Licence |
|---|---|
| TFT_eSPI (Bodmer) | FreeBSD / MIT-style, see `pio/lib/TFT_eSPI/license.txt` |
| NimBLE-Arduino | Apache-2.0 |
| ArduinoJson | MIT |
| LinkedList | MIT |
| AsyncTCP, ESPAsyncWebServer (ESP32Async) | LGPL-3.0 / MIT as declared upstream |
| ESP32Ping | MIT |
| MicroNMEA | LGPL-2.1 |
| EspSoftwareSerial | LGPL-2.1 |
| Adafruit BusIO | MIT |
| Arduino core / ESP-IDF | LGPL-2.1 / Apache-2.0 |

## Acceptable use

The firmware can transmit Wi-Fi and Bluetooth frames. Transmitting to networks you do not
own or administer, or without written permission from the owner, is illegal in most
jurisdictions — including Russia (Articles 272, 273 of the Criminal Code), the EU (Directive
2013/40/EU), the UK (Computer Misuse Act) and the US (CFAA, FCC rules on radio jamming).

Allowed without asking anyone:

- scanning and receiving: access point lists, channel monitor, BLE scan, packet capture of
  your own traffic;
- testing your own devices and your own networks;
- lab and classroom setups where the network owner explicitly agreed;
- working through a device you were hired to test, with a signed scope.

Not allowed:

- deauthentication, beacon spam, evil portal, handshake capture or jamming against any
  network you do not own or are not authorised to test;
- interfering with radio communications (jamming is a separate offence in most countries);
- collecting other people's traffic, credentials or personal data.

## What this project does and does not include

The repository contains a firmware port and no attack material: no captured handshakes, no
wordlists, no target lists, no step-by-step instructions for attacking third-party networks.
Upstream features that are illegal to use offensively remain in the binary because they are
part of the upstream project; their presence is not an invitation to use them.

## Publishing notes

If you fork this further: keep the AGPL notice, keep the description factual, do not attach
captures or dumps of networks you do not own, and do not present the project as a tool for
breaking into other people's equipment. In Russia the wording of Articles 272/273 is broad
and the outcome depends on context and use, so treat publication as a deliberate risk
decision, not a formality.

## No warranty

The firmware is provided "as is", without warranty of any kind. Flashing replaces the
factory firmware; keep a copy of the original image if you may want to restore it. The
authors are not liable for damage to hardware, data loss, legal consequences or any other
outcome of using this software.

This page is not legal advice. If the stakes are real, consult a lawyer in your jurisdiction.
