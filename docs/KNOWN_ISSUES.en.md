# Known issues — M5StickS3 port

Status for `v1.21.0-sticks3`. Fixed items are listed so a future rebase knows what was
already dealt with; open items are what you may still hit.

## Fixed: status bar showed garbage, then a second bar on top

Symptoms: the top strip had a grey background in fragments, `CH:` printed twice, a RAM
percentage appeared where the battery should be, and about once a second a second bar was
painted over the first.

Cause: the stock status bar is laid out for a 320 px wide screen (`fillRect(100, …)`,
`fillRect(186, …)`, `TFT_WIDTH/4` for the channel) and `updateStatusBar()` repainted it
periodically with the same layout. Menu banner text was drawn under the bar and left
fragments.

Fix: a minimal bar for this board (channel left, menu title centred, battery or `USB`
right), the per-second updater disabled, the banner moved into the bar and the strip
between bar and first row cleared.

## Fixed: battery percentage was wrong

Symptoms: `19%` with a full battery; later `84%` / `89%` while on USB; other firmwares
showed 100%.

Cause: the first version printed RAM usage as if it were the battery, the second used a
3.3–4.2 V curve (`/900`). While charging, the pack voltage sits around 4.0 V, so a pure
voltage curve reads like ~90% even when the cell is full.

Fix: real battery voltage from M5PM1 register `0x22` (mV, little endian) with the upstream
M5Unified curve `(mv - 3300) * 100 / 800`; when VIN register `0x24` reports USB power the
bar shows `USB` instead of a misleading percentage. The value is still a voltage estimate,
not a fuel-gauge reading — this board has no separate gauge.

## Fixed: coloured stripes around the selected menu row

Symptoms: a thin stripe in the item colour above the selected row; on some builds a purple
line stayed permanently, other colours flashed for a fraction of a second; the left edge of
the text was clipped by the highlight.

Cause: the stock mini-screen highlight painted the row in the item colour, the erase rect
was exactly `KEY_H` tall (1 px leftovers between rows), `KEY_X` was inherited from the
portrait width (135) while `KEY_W` was 240, so every row was shifted 53 px left, and the
marquee redrew the selected row several times per second.

Fix: `KEY_X`/`KEY_W` re-derived from the landscape width, flat white selection plate inset
by 1 px, labels measured with the same 2x size that is drawn (no clipping), marquee disabled.

## Open: landscape only

Marauder's whole UI assumes 240x135; the device is held sideways. A portrait layout would
need every screen re-laid out, so it is intentionally not supported.

## Open: features that need hardware the board does not have

- SD card menus: no slot, nothing to mount.
- GPS: no receiver; the GPS branch is compiled out.
- Touch: no panel.
- Battery gauge: voltage estimate only (see above).
- Audio codec (ES8311) and IR: present on the board, not wired into this port yet.

## Open: updates over USB only

The 8 MB partition table has a single factory app and no OTA slots, so firmware updates are
a full USB reflash.

## Not tested

Attack features (deauthentication, evil portal, beacon spam, handshake capture) were not
executed against any network. Passive receive paths — scan, channel monitor, BLE scan — were.

## Reporting

Reproduce on your own hardware, capture the USB-CDC log around the failure, and open an
issue with the build hash from `pio/build.ps1` output.
