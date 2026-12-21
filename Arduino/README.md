# Grove Visualizer

`main.cpp` に Arduino のスケッチを書き、実機なしで Arduino Uno と Grove Beginner Kit の入出力を試せます。
Linux x86_64 / WSL 向けです。GNU Make、Node.js 20.19 以上、curl、tar、gzip、bzip2、unzip、sha256sum、ブラウザを使います。

## 起動

```sh
make run
```

初回はネット接続が必要です。必要なツールとライブラリは SHA-256 を検証して `.tools/` 内に展開します。システムへのインストールや Python は不要です。
ブラウザが開かない場合は [127.0.0.1:8080](http://127.0.0.1:8080/) を開きます。
付属の main.cpp では約1秒ごとにカウントが増えます。Ctrl+C で止め、編集後はもう一度 `make run` を実行してください。
画面の再起動ボタンは入力値と EEPROM を保持して現在のプログラムを最初から実行します。

| コマンド | 動作 |
|---|---|
| `make install` | 実行環境を準備。run、demo、build、test からも自動で実行 |
| `make demo` | main.cpp を上書きせず [Grove デモ](examples/grove.cpp) を実行 |
| `make run SKETCH=path/to/example.ino` | 指定した単一ファイルを実行。cpp も指定可能 |
| `make run OPEN=0 PORT=8081` | 自動起動を無効にしポートを変更 |
| `make build` | コンパイルのみ。出力は .build/sketch.bin と .build/sketch-out/ |
| `make test` | 実際のスケッチをコンパイルし、Uno の入出力と Grove の応答を検証 |
| `make clean` | .build を削除。保存した EEPROM も初期化 |
| `make fclean` | .build と .tools を削除。次回は再ダウンロード |

## デモで試す

1. `make demo` の起動後、基板の OLED をクリックして拡大します。温度・湿度・気圧・つまみの数値が表示されます。
2. D6 を 1 にすると D4 の LED が点灯します。Sound on に切り替え、A0 を動かすとブザーの音程が変わります。基板上のボタンも押している間だけ D6 を 1 にします。
3. 光・音・加速度を変えるとシリアルモニターの値が変わります。Send の改行は LF、CR、CRLF、なしから選べます。受信するスケッチの例は [tests/compat.cpp](tests/compat.cpp) にあります。

| モジュール | 接続 | 画面での操作・出力 |
|---|---|---|
| LED / ブザー | D4 / D5 | 出力の可視化。ブラウザで音を有効にすると D5 の周期から音程を再現 |
| ボタン | D6 | 押下、または 0 / 1 の保持 |
| つまみ / 光 / 音 | A0 / A6 / A2 | 0〜1023 のスライダーと数値入力 |
| SSD1306 | I²C 0x3C | 128×64 の表示と拡大。U8x8 / U8g2 の HW_I2C 用 |
| DHT20 / DHT11 | I²C 0x38 / D3 | 温度と湿度。DHT11 の使用時は D3 を Auto に設定 |
| BMP280 / SPA06 系 | I²C 0x77 | 温度と気圧。教材の Seeed_BMP280 と SPL07-003 に対応 |
| LIS3DHTR | I²C 0x19 | 各軸の加速度を g 単位で指定 |

Additional pins から残りのデジタル・アナログ入力も変更できます。デジタルの Auto は INPUT_PULLUP で HIGH、それ以外は通常 LOW です。
出力ピンの 1〜254 は約40 ms の区間で HIGH だった割合を 0〜255 に換算した値です。
ログは最新500行、各行末尾2048文字まで保持します。Clear は表示だけを消去します。
EEPROM は画面の再起動時に保持し、サーバーの正常終了時に .build/eeprom.bin へ保存します。

## ビルドと対応範囲

[Seeed の教材](https://wiki.seeedstudio.com/Grove-Beginner-Kit-For-Arduino/) に合わせて Arduino Uno（ATmega328P、16 MHz）を選択しています。
Arduino CLI 1.3.1 が main.cpp のコピーを .ino として前処理し、Arduino.h の補完、関数プロトタイプの生成、ライブラリ探索を行います。
[公式 AVR コア](https://github.com/arduino/ArduinoCore-avr/tree/1.8.6) と avr-gcc 7.3.0 でコンパイルしたプログラムを [AVR8js](https://github.com/wokwi/avr8js) 0.21.1 で実行します。
コンパイルエラーに表示される .build/sketch/sketch.ino は main.cpp のコピーです。

Wire、SPI、EEPROM、SoftwareSerial はコアに付属します。Servo、U8g2、Grove 関連のライブラリは [バージョン一覧](visualize/libraries.lock) のものを取り込みます。
追加の Arduino ライブラリは `libraries/ライブラリ名/` に展開し、通常どおり include してください。依存ライブラリも必要です。
自分で追加した libraries/ と main.cpp は fclean でも削除されません。

[Arduino 言語リファレンス](https://docs.arduino.cc/language-reference/) のうち Uno の AVR コアで利用できる API が対象です。
他のボード固有の機能、実機への書き込み、任意の外付け回路、全レジスタ動作、電気特性は対象外です。
I²C 機器は教材で使う通信と表示・測定を中心に再現しています。気圧センサーは新旧両方のレジスタに応答するモデルです。
ライブラリがコンパイルできても接続先のハードウェアが存在するとは限りません。
PC の負荷によって実行速度は変わります。画面は約100 ms ごとに更新され、短いパルスや音を取りこぼすことがあります。
基板図は参考写真から生成したイラストです。配線や寸法の確認には公式資料を使用してください。

## ライセンス

Grove Visualizer のオリジナルコードは [MIT License](LICENSE) で公開しています。
依存ツールとライブラリの利用条件、基板画像・フォントの扱いは [第三者ライセンス一覧](licenses/README.md) を参照してください。
