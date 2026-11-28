# Known issues — M5StickS3 port

State of things for `v1.21.0-sticks3`. Fixed entries are here so a future rebase knows what
was already handled; the open ones are what you can still run into.

## Fixed: status bar showed garbage, then a second bar on top

The top strip came out with a grey background in fragments, `CH:` printed twice, a RAM
percentage appeared where the battery belongs, and about once a second another bar was
painted on top of the first.

The stock bar is laid out for a 320 px screen — `fillRect(100, …)`, `fillRect(186, …)`,
`TFT_WIDTH/4` for the channel — and `updateStatusBar()` repainted it on a timer with the same
layout. Menu banner text was drawn under the bar as well and left fragments behind.

I replaced it with a minimal bar for this board: channel left, menu title centred, battery or
`USB` right. The per-second updater is off, the banner moved into the bar, and the strip
between bar and first row gets cleared.

## Fixed: battery percentage was wrong

With a full battery it read `19%`. Later, `84%` / `89%` while sitting on USB, while other
firmwares showed 100%.

Two mistakes in a row. The first version printed RAM usage as if it were the battery; the
second used a 3.3–4.2 V curve (`/900`). Charging keeps the pack around 4.0 V, so a pure
voltage curve reads like ~90% even when the cell is full.

The real pack voltage now comes from M5PM1 register `0x22` (mV, little endian), through the
upstream M5Unified curve `(mv - 3300) * 100 / 800`. When VIN register `0x24` reports USB
power, the bar shows `USB` instead of a misleading number. It is still a voltage estimate, not
a fuel-gauge reading — the board has no separate gauge.

## Fixed: coloured stripes around the selected menu row

Above the selected row was a thin stripe in the item colour. On some builds a purple line
stayed there permanently, and other colours flashed for a fraction of a second. The highlight
also clipped the left edge of the text.

Three things stacked up. The stock mini-screen highlight painted the row in the item colour,
the erase rect was exactly `KEY_H` tall (1 px leftovers between rows), and `KEY_X` was
inherited from the portrait width (135) while `KEY_W` was 240 — every row sat 53 px left of
where it should. On top of that the marquee redrew the selected row several times a second.

`KEY_X`/`KEY_W` are now derived from the landscape width, the selection plate is flat white
and inset by 1 px, labels are measured with the same 2x size that gets drawn, and the marquee
is disabled.

## Open: landscape only

The whole UI assumes 240x135 and the device is held sideways. A portrait layout would mean
re-laying out every screen, so it is not supported on purpose.

## Open: features that need hardware the board does not have

SD card menus have no slot to mount. There is no GPS receiver, and the GPS branch is compiled
out. No touch panel either. Battery is the voltage estimate described above. The ES8311
audio codec and the IR pair exist on the board but are not wired into this port yet.

## Open: updates over USB only

The 8 MB partition table has a single factory app and no OTA slots, so a firmware update is a
full USB reflash.

## Not tested

Attack features — deauthentication, evil portal, beacon spam, handshake capture — never ran
against any network. The passive receive paths (scan, channel monitor, BLE scan) did.

## Reporting

Reproduce it on your own hardware, grab the USB-CDC log around the failure, and open an issue
with the build hash from `pio/build.ps1` output.

## Fixed after the first public build

A code audit of the port turned up a handful of problems that only show on a 240x135
screen, plus two that could actually hurt. All of them are patched in the current main:

- The Channel Summary / analyzer graphs were drawn with a 240 px tall baseline, so most of
  the plot sat below the visible area. Worse, `graphScaleCheck` walked 240 entries of a
  135-entry buffer. The buffers now match `SCREEN_WIDTH` and the graphs are drawn from
  `SCREEN_HEIGHT`.
- The Recon dashboard laid itself out in portrait coordinates (135x240), which pushed the
  counters and the channel strip off the bottom. It now uses the landscape size.
- Fox Hunt drew its RSSI bar around y=180, invisible on this panel; now it sits at three
  quarters of the screen height.
- Scan lines were cut at 22 characters even though 40 fit. The limit follows the landscape
  width now.
- The scroll log reserved nine 12 px rows from y=22 and clipped the last one; the buffer is
  eight lines.
- `channel -s` accepted any number and could index `channel_activity` out of bounds
  while the channel summary was running. It validates 1-14 and refuses the rest.
- `stickcLED` blinked GPIO10 on every boot. On this board GPIO10 is the Grove SDA line,
  so the LED code is a no-op here.
- `stopscan` complained "STA disconnect failed" each time because it tore down a station
  link that was never up.
- Menu entries that cannot work without SD, GPS, a keyboard or a renderer (Save/Load Files,
  Geofences, Add SSIDs, Packet Monitor) are hidden on this board instead of opening empty
  screens.

