# Grove Visualizer の第三者ライセンス

本プロジェクトのオリジナルコードには [MIT License](../LICENSE) を適用します。以下は `make install` で取得するツールとライブラリの一覧です。同一のライセンス本文は1ファイルにまとめています。各配布物にある個別の著作権表示と条件も参照してください。

## ツールと実行環境

配布ファイルの URL と SHA-256 は [install.sh](../visualize/install.sh) に記録しています。

| 名称・バージョン | ライセンス本文・備考 |
|---|---|
| [Arduino AVR Boards 1.8.6](https://github.com/arduino/ArduinoCore-avr/tree/1.8.6) | Arduino Team ほか。コアの主要部分、Wire、EEPROM、SoftwareSerial は [LGPL 2.1 以降](LGPL-2.1.txt)。[SPI.h](https://github.com/arduino/ArduinoCore-avr/blob/1.8.6/libraries/SPI/src/SPI.h) は [GPL 2](GPL-2.0.txt) または [LGPL 2.1](LGPL-2.1.txt)。ブートローダーなどは個別の条件を参照 |
| [Arduino CLI 1.3.1](https://github.com/arduino/arduino-cli/tree/v1.3.1) | [GPL 3](GPL-3.0.txt) |
| [AVR8js 0.21.1](https://github.com/wokwi/avr8js) | Uri Shaked · [MIT](avr8js.txt) |
| [Exuberant Ctags 5.8-arduino12](https://github.com/arduino/ctags) | Darren Hiebert · [GPL 2 以降](GPL-2.0.txt)。表示元は `.tools/ctags/ctags --license` |
| [serial-discovery 1.5.2](https://github.com/arduino/serial-discovery) | [GPL 3](GPL-3.0.txt) |
| [mdns-discovery 1.1.0](https://github.com/arduino/mdns-discovery) | [GPL 3](GPL-3.0.txt) |
| [AVR GCC 7.3.0-atmel3.6.1-arduino7](https://github.com/arduino/toolchain-avr) | GCC と GNU Binutils は [GPL 3 以降](GPL-3.0.txt)。対象ランタイムには [GCC Runtime Library Exception 3.1](GCC-exception-3.1.txt) が付く場合があります。例外の対象は各ファイルの表示で確認してください |
| [AVR Libc 2.0.0](https://github.com/avrdudes/avr-libc) | AVR GCC 配布物に同梱。ファイルごとに著作権表示があります。[avr/io.h の BSD 3 条項の表示](avr-libc-io.txt) はその一例です |

## Arduino ライブラリ

配布ファイルの URL と SHA-256 は [libraries.lock](../visualize/libraries.lock) に記録しています。

| 名称・バージョン | ライセンス本文・備考 |
|---|---|
| [Servo 1.3.0](https://github.com/arduino-libraries/Servo) | Michael Margolis ほか · [LGPL 2.1 以降](LGPL-2.1.txt) |
| [U8g2 2.36.19](https://github.com/olikraus/u8g2) | olikraus · [BSD 2 条項と同梱の注記](U8g2.txt)。フォントについては下記参照 |
| [Grove Temperature And Humidity Sensor 2.0.2](https://github.com/Seeed-Studio/Grove_Temperature_And_Humidity_Sensor) | Seeed Studio · [MIT](Grove-DHT.txt)。DHT.cpp には Adafruit Industries の記載があります |
| [Grove Barometer Sensor BMP280 1.0.1](https://github.com/Seeed-Studio/Grove_BMP280) | Seeed Technology Inc. · [MIT](Grove-BMP280.txt) |
| [Grove LIS3DHTR 1.2.4](https://github.com/Seeed-Studio/Seeed_Arduino_LIS3DHTR) | Seeed Studio · [MIT](LIS3DHTR.txt)。LIS3DHTR.h に Hongtai Liu と Copyright (C) 2019 Seeed Technology Co.,Ltd. の記載があります |
| [SPL07-003 1.1.0](https://github.com/Kenneract/SPL07-003-Arduino-Library) | Kennan / Kenneract · [GPL 3](GPL-3.0.txt) |

## 画像・フォント・配布範囲

- `visualize/board.png` は提供された基板写真を参考に生成したイラストです。コードの MIT License の対象から除外しています。画像中の名称・ロゴについて、このプロジェクトから利用許諾を付与するものではありません。
- U8g2 のフォントには [フォントごとの条件](https://github.com/olikraus/u8g2/wiki/fntgrp) があります。デモとテストが参照する `u8x8_font_chroma48medium8_r` は、取得した `src/clib/u8x8_fonts.c` の表示が `Copyright: (null)` で、個別の許諾条件は未確認です。フォントデータはライブラリからビルド時に取り込みます。
- この一覧はインストーラーが直接取得する配布物を対象とします。`.tools/` の全ファイルや `.build/` のバイナリを再配布する際は、同梱物、リンクしたライブラリ、フォントについて各配布元の条件を確認してください。ユーザーが独自に追加した素材やライブラリは一覧に含みません。
