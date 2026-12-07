
## Files "*.bin" are designed only for a hardware programmer!

## For BLE-OTA in [TelinkMiFlasher](https://pvvx.github.io/ATC_MiThermometer/TelinkMiFlasher.html) use only "*.zigbee" files!


** [ZigbeeTLc Index Configurator for Zigbee OTA](https://pvvx.github.io/ATC_MiThermometer/ZigbeeTlcIdxOTA.html)


* 1141-02tt-nnnn3001-xxxxz_vNN.zigbee - ZigbeeTlc firmware
* 1141-d3a3-01993001-xxxxz_vNN.zigbee - firmware for transferring Tuya to ZigbeeTlc
* 1286-0202-10993607-TH03Zz_xxxx.zigbee - firmware for transferring TH03 Tuya/Sonoff to ZigbeeTlc
* 1286-0203-10983001-ZG227Zz_xxxx.zigbee - firmware for transferring ZG227Z Tuya/Sonoff to ZigbeeTlc
* 1002-0203-57013001-ZYZTH02z_xxxx.zigbee - firmware for transferring ZYZTH02 Tuya to ZigbeeTlc
* 1002-d3a3-66993001-ZYZTH03pz_xxxx.zigbee  - firmware for transferring ZYZTH02/03-pro Tuya to ZigbeeTlc
* 1286-0202-10933607-ZBTH01z_xxxx.zigbee - firmware for transferring ZBTH01 Tuya/Sonoff to ZigbeeTlc
* 1286-0203-20973001-ZG303Zz_xxxx.zigbee  - firmware for transferring ZG-303Z Tuya/Sonoff to ZigbeeTlc
* 1286-0202-10933607-ZB2TH01z_xxxx.zigbee - firmware for transferring ZBTH01(v2) Tuya/Sonoff to ZigbeeTlc
* 1141-0203-10923001-ZTY0201z_xxxx.zigbee - firmware for transferring ZTY0201 Tuya to ZigbeeTlc

* xxxxx_vNN.bin - firmware files for the hardware programmer

* devbis - firmware files for the option https://github.com/devbis

* index_vNNNN.json - index file for ZigbeeTlc firmware

---

* 1141-02tt-nnnn3001-xxxxz_vNN.zigbee - прошивки ZigbeeTlc
* 1141-d3a3-01993001-xxxxz_vNN.zigbee - прошивки для перехода из Tuya в ZigbeeTlc
* 1286-0202-10993607-TH03Zz_xxxx.zigbee - прошивка для перехода TH03 из Tuya (Sonoff) в ZigbeeTlc
* 1286-0203-10983001-ZG227Zz_xxxx.zigbee - прошивки для перехода ZG227Z Tuya (Sonoff) в ZigbeeTlc
* 1002-0203-57013001-ZYZTH02z_xxxxx.zigbee - прошивки для перехода ZYZTH02 из Tuya в ZigbeeTlc
* 1002-d3a3-66993001-ZYZTH03pz_xxxx.zigbee  - прошивки для перехода ZYZTH02/03-pro Tuya в ZigbeeTlc
* 1286-0202-10933607-ZBTH01z_xxxx.zigbee  - прошивки для перехода ZBTH01 из Tuya (Sonoff) в ZigbeeTlc
* 1286-0203-20973001-ZG303Zz_xxxx.zigbee  - прошивки для перехода ZG-303Z из Tuya (Sonoff) в ZigbeeTlc
* 1286-0202-10933607-ZB2TH01z_xxxx.zigbee  - прошивки для перехода ZBTH01(v2) из Tuya (Sonoff) в ZigbeeTlc
* 1141-0203-10923001-ZTY0201z_xxxx.zigbee - прошивки для перехода ZTY0201 из Tuya в ZigbeeTlc

* xxxxx_vNN.bin - файлы прошивки для программатора или BLE OTA

* devbis - файлы прошивок для варианта https://github.com/devbis

* indexNNNN.json - файл индексов для прошивок ZigbeeTlc

---

| HW ID | Zigbee Image Type | Device | Note
|--|--|--|--|
|  0 | =0x020A | LYWSD03MMC_B14    | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
|  1 | 0x0201 | [MHO-C401(old)](https://pvvx.github.io/MHO_C401) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
|  2 | 0x0202 | [CGG1-M(2020,2021)](https://pvvx.github.io/CGG1) | [BLE](https://github.com/pvvx/ATC_MiThermometer)  & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
|    | 0x0203 | [LYWSD03MMC_DEVBIS](https://github.com/devbis/z03mmc) | Default Telink Zigbee SDK and [old version from devbis](https://github.com/devbis/z03mmc) |
|  3 | =0x020A | LYWSD03MMC_B19	  | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
|  4 | =0x020A  | LYWSD03MMC_B16    | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) | 
|  5 | =0x020A | LYWSD03MMC_B17    | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
|  6 | 0x0206 | [CGDK2](https://pvvx.github.io/CGDK2) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
|  7 | 0x0207  | [CGG1-M(2022)](https://pvvx.github.io/CGG1_2022) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
|  8 | 0x0208 | [MHO-C401(2022)](https://pvvx.github.io/MHO_C401N) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
|  9 | 0x0209 | [MJWSD05MMC(ch)](https://pvvx.github.io/MJWSD05MMC) | [BLE](https://github.com/pvvx/ATC_MiThermometer) |
| 10 | 0x020A | LYWSD03MMC_B15    | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 11 | 0x020B | [MHO-C122](https://pvvx.github.io/MHO_C122) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 12 | 0x020C | [MJWSD05MMC(en)](https://pvvx.github.io/MJWSD05MMC) | [BLE](https://github.com/pvvx/ATC_MiThermometer) |
| 13 | 0x020D | [MJWSD06MMC](https://pvvx.github.io/MJWSD06MMC) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 14 | =0x020A | LYWSD03MMC_B16(2025) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 17 | 0x0211 | TS0201 [TS0201_TZ3000](https://pvvx.github.io/TS0201_TZ3000)  | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 22 | 0x0216 | [TH03Z](https://pvvx.github.io/TH03Z) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 27 | 0x021B | [ZTH01(TS0601_TZE200)](https://pvvx.github.io/TS0601_TZE200_zth01) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 28 | 0x021C | [ZTH02(TS0601_TZE200)](https://pvvx.github.io/TS0601_TZE200_zth02) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 30 | 0x021E | [TH03(TS0201_TZ3000)](https://pvvx.github.io/TS0201_TZ3000_TH03) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 31 | 0x021F | [LKTMZL02(TS0201_TZ3210)](https://pvvx.github.io/LKTMZL02) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 33 | 0x0221 | [ZTH05(TS0601_TZE204)](https://pvvx.github.io/TS0601_TZE204) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 37 | 0x0225 | [ZY-ZTH02](https://pvvx.github.io/ZY-ZTH02) TS0201_TZ3000_v1w2k9dd without LCD | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 38 | 0x0226 | [ZY-ZTH02Pro](https://pvvx.github.io/ZY-ZTH02Pro), [ZY-ZTH03Pro](https://pvvx.github.io/TS0201_TZ3000_v1w2k9dd) TS0201_TZ3000_v1w2k9dd LCD | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 39 | 0x0227 | [ZG-227Z](https://pvvx.github.io/ZG-227Z) TS0601_TZE200_a8sdabtg | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |	
| 40 | 0x0228 | [TS0202_PIR1](https://pvvx.github.io/TS0202_TZ3000) TS0202_TZ3000_lf56vpxj | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 44 | 0x022C | [ZG-303Z](https://pvvx.github.io/ZG-303Z) - HOBEIAN ZG-303Z Sonoff/Tuya ZigBee Soil moisture sensor | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 45 | 0x022D | [ZBEACON-TH01](https://pvvx.github.io/Zbeacon-TH01) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 46 | 0x022E | [ZBEACON-MC](https://pvvx.github.io/Zbeacon-MC) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 47 | 0x022F | [ZBEACON2-TH01](https://pvvx.github.io/Zbeacon-TH01-v2.0) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 48 | 0x0230 | [ZTY0201](https://pvvx.github.io/TY0201_TZ3000_bjawzodf)_TZ3000_bjawzodf | [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc) |
| 50 | 0x0232 | [ZG-204ZL](https://pvvx.github.io/ZG-204ZL-3.0) | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 51 | 0x0233 | [ZG-204ZV](https://pvvx.github.io/ZG-204ZV) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 52 | 0x0234 | [TS0201_TZ3000_dnpd6ayp](https://pvvx.github.io/TS0201_TZ3000_dnpd6ayp) | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 53 | 0x0235 | [ZG-223Z](https://pvvx.github.io/ZG-223Z) | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 55 | 0x0237 | [ZG-204ZV1](https://pvvx.github.io/ZG-204ZV) | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 56 | 0x0238 | [ZG-204ZV2-TH](https://pvvx.github.io/ZG-204ZV) | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 57 | 0x0239 | [ZG-204ZV2](https://pvvx.github.io/ZG-204ZV) | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 58 | 0x023A | [ZBEACON2-TH01-SHTC3](https://github.com/pvvx/ZigbeeTLc/issues/211) ZBEACON-TH01 v2.0 variant (SHTC3, SDA/SCL swapped, no TX pad), also sold as TS0201_TZ3000_rdhukkmi | [BLE](https://github.com/pvvx/ATC_MiThermometer) & [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 60 | 0x023C | [ZG-204ZS](https://pvvx.github.io/ZG-204ZS) Tuya / HOBEIAN Dual PIR + Skyrelay RC2417 mmWave Radar Presence Sensor | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 61 | 0x023D | [KCTW1Z](https://github.com/pvvx/ZigbeeTLc/pull/310) Moes ZSS-KB-TH | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 63 | 0x023F | [TS0202_TZ3000_6ygjfyll](https://pvvx.github.io/TS0202_TZ3000_6ygjfyll) | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 64 | 0x0240 | [ZG-204Z](https://pvvx.github.io/ZG-204ZL-3.0) HOBEIAN PIR Motion Sensor (ZG-204ZL-3.0 PCB without lux sensor) | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |
| 71 | 0x0247 | [ZG-204ZS / ZG-204ZM](https://github.com/pvvx/pvvx.github.io/issues/50) PCB variant (radar UART PD7/PA0, LED PB4, button PD3) | [ZigBee](https://github.com/pvvx/ZigbeeTLc) |

* [Identification numbers of all firmwares](https://github.com/pvvx/pvvx.github.io?tab=readme-ov-file#id-numbers-of-alternative-firmware)

### All [ZigBeeTLc](https://github.com/pvvx/ZigbeeTLc):

| Manufacturer Code | Image Type | File Version | Stack Version |
| -- | -- | -- | -- |
| 0x1141 - Telink | 0x02nn - 02: TLSR825x, nn: HW | 0xrrbb - rr: App release, bb: App build | 0x3001 - Zigbee v3.0, Release 0.1 |
