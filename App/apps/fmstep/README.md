# FM Step

Broadcast FM receiver with a selectable tuning step. It is based on the official
**Broadcast FM** app and keeps all of its functions (VFO, 48 memories, manual
and auto scan, bands).

Source and firmware: https://github.com/skyview555/uv-k1-k5v3-fmstep-firmware

## Steps

| Firmware | Steps | Frequency entry |
|---|---|---|
| Official F4HWN Fusion | 100 kHz, 200 kHz | 4 digits: `1012` = 101.2 MHz |
| fmstep firmware (this fork) | 50 kHz, 100 kHz, 200 kHz | 5 digits: `10125` = 101.25 MHz |

The app detects the firmware by itself. The 50 kHz step needs the fmstep
firmware, because the official firmware tunes the BK1080 FM chip in 100 kHz
steps only. The BK1080 supports 50, 100 and 200 kHz spacing, so 25 kHz is not
possible.

## Signal readout (fmstep firmware)

The status line (the battery row) shows what the BK1080 FM chip measures:

- **ST / MN** at the far left: the station transmits stereo or mono (the radio
  itself plays mono).
- **12:38** before the battery icon: SNR reported by the chip (0-15, higher is
  better, a chip scale, not dB), then the signal strength (RSSI) in dBuV, 1 dB
  steps, up to about 75. The battery % / voltage text is hidden to make room.
- The chip can flag stereo on noise, so ST is shown only from 25 dBuV and SNR 4.
- On a firmware without the signal probe the line is not shown and the
  battery text stays.

The BK1080 has no setting for the IF filter bandwidth, so there is no
bandwidth option. The official firmware does not provide these readings, so
the line is shown only on the fmstep firmware.

Typical use: 200 kHz in the Americas, 100 kHz in most other countries,
50 kHz where stations sit on .25 / .75 (for example 101.25 MHz).

## Keys

| Key | Action |
|---|---|
| `F` + `2` or long `2` | Change step (shown bottom right), remembered |
| `UP` / `DOWN` | Tune by the step (VFO) or next memory (MR) |
| `0`-`9` | Type a frequency (VFO) or a memory number `01`-`48` (MR) |
| `MENU` | Save to a memory (VFO) / delete a memory (MR), press again to confirm |
| `F` + `3` or long `3` | VFO / memory mode |
| `*` | Manual scan · `F` + `*` or long `*`: auto scan (overwrites the 48 memories) |
| `F` + `1` or long `1` | Band |
| `EXIT` or `F` + `0` | Quit (memories are saved on exit) |

### ปุ่มควบคุม (ภาษาไทย)

| ปุ่ม | หน้าที่ |
|---|---|
| `F` + `2` หรือกด `2` ค้าง | เปลี่ยน step 50k / 100k / 200k (แสดงมุมขวาล่าง, จำค่าไว้) |
| `ขึ้น` / `ลง` | จูนความถี่ตาม step (VFO) หรือเลื่อนช่องที่บันทึกไว้ (MR) |
| `0`-`9` | พิมพ์ความถี่ (VFO) เช่น `10125` = 101.25 หรือเลขช่อง `01`-`48` (MR) |
| `MENU` | บันทึกช่อง (VFO) / ลบช่อง (MR) กด `MENU` อีกครั้งเพื่อยืนยัน |
| `F` + `3` หรือกด `3` ค้าง | สลับโหมด VFO / ช่องความจำ (MR) |
| `*` | สแกนหาสถานีถัดไป กดอีกครั้งเพื่อหยุด |
| `F` + `*` หรือกด `*` ค้าง | สแกนอัตโนมัติ บันทึกลง 48 ช่อง (ทับช่องเดิมทั้งหมด) |
| `F` + `1` หรือกด `1` ค้าง | เปลี่ยนย่านความถี่ |
| `EXIT` | ลบตัวเลขที่พิมพ์ / ยกเลิก / ออกจากแอป |
| `F` + `0` หรือกด `0` ค้าง | ออกจากแอป |

แถวแบตเตอรี่ (เฉพาะเฟิร์มแวร์ fmstep): ซ้ายสุด `ST` = สถานีส่งสเตอริโอ / `MN` = โมโน,
หน้าก้อนแบต `12:38` = SNR (0-15 ยิ่งสูงยิ่งชัด) : ความแรงสัญญาณ (dBuV สูงสุดประมาณ 75), ไม่แสดง % แบต
(ชิปอาจบอกว่าเป็นสเตอริโอทั้งที่เป็นสัญญาณรบกวน จึงแสดง `ST` เฉพาะเมื่อสัญญาณ 25 dBuV ขึ้นไปและ SNR 4 ขึ้นไป)
ชิป BK1080 ไม่มีการตั้งค่า bandwidth จึงไม่มีเมนูนี้

ช่องที่บันทึกจะถูกเขียนลงเครื่องตอนออกจากแอป ให้ออกด้วย `EXIT` หรือ `F` + `0` ทุกครั้ง

## fmstep firmware

The fork changes only the FM part of F4HWN Fusion:

- FM frequencies are stored in 10 kHz units and the BK1080 runs at 50 kHz spacing.
- Use **FM Step** instead of the official **Broadcast FM** app on this firmware.
  Broadcast FM expects 100 kHz units and shows wrong frequencies there; delete it
  or install FM Step in its slot.
- FM memories saved by the official firmware or by CHIRP are not valid on this
  firmware and must be saved again. Other memories, settings and calibration are
  not changed.

Back up your calibration before flashing. Going back is a normal flash of the
official firmware.

## Build

```
./compile-app.sh fmstep          # Docker
cd App/apps/fmstep && ./build.sh # arm-none-eabi-gcc on PATH
```

License: Apache 2.0, as the F4HWN firmware.
