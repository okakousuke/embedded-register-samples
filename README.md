# Embedded Register Samples

[![PayPalで開発を支援する](https://www.paypalobjects.com/en_US/i/btn/btn_donateCC_LG.gif)](https://paypal.me/okako1124)

Five small C11 programs explore register flags, byte order, signed samples, write-one-to-clear behavior and 10-bit alignment on a PC. No hardware required.

マイコンのレジスタ操作や受信データの読み方を、PCで試せる5つの例にしました。最初は、割り込み要因を一つ消したつもりで二つ消してしまう例を動かしてみてください。

## バージョン・検証情報

| 項目 | 内容 |
|---|---|
| バージョン | v0.1.0（初回ソース固定版） |
| 基準 | [公開済みコードのコミット](https://github.com/okakousuke/embedded-register-samples/tree/0c75a1fb26be3ac4e3741e57315e692893e8a6a8) |
| 動作環境 | C11コンパイラ、CMake 3.16以降、Ninja |
| 再現・使い方 | 下記「まず1本だけ試す／まとめてビルド・テストする」を参照 |
| 確認範囲 | 既存READMEに境界値・全組合せの試験対象を記載 |
| 未確認・制約 | PC上の模擬サンプル。実際のハードウェア仕様とは区別する。 |
| ライセンス | [MIT License](LICENSE) |

このタグは公開済みソースを固定するものです。版固定時は README のみ更新し、コード・試験ファイルを変更していません。既存の確認記録と未確認事項を区別し、今回の版固定時に新規試験は実施していません。

## まず1本だけ試す

GCCがあれば、リポジトリのルートで次のコマンドを実行できます。WindowsのPowerShell向けの例です。

```powershell
gcc -std=c11 -Wall -Wextra examples/w1c_register.c -o w1c.exe
./w1c.exe
```

出力

```text
pending=0x03  read-or-write=0x00  direct=0x02
```

## なぜ割り込み要因が二つ消えるのか

W1C（Write One to Clear）は、1を書いた位置のフラグを消し、0を書いた位置をそのまま残します。下の図では、二つの割り込み要因のうち右側だけを消します。

```text
                 pending    write    remaining
read, OR, write    11        11         00
direct write       11        01         10
```

上段は読み取った `11` に `01` をORするため、書き込む値は `11` です。下段では処理済みのビットだけを指定して `01` を書くので、左側の要因が残ります。

[registers.h](registers.h) の `after_w1c` は、書き込み後の機器内部を模擬する関数です。全8ビットがW1Cで、途中に新しい割り込みが発生しない前提です。実機では通常の読み書き用ビットや予約ビットが混在する場合もあるので、対象のレジスタ仕様を確認してください。

## サンプル一覧

| ファイル | 試せること |
|---|---|
| [bit_mask.c](examples/bit_mask.c) | 通信中と異常が重なると、値の完全一致では異常を見逃す |
| [endian.c](examples/endian.c) | 同じ2バイト `12 34` が `0x1234` と `0x3412` に分かれる |
| [signed_value.c](examples/signed_value.c) | 2の補数の `FF FE` を−2と読み、0.1℃単位で換算する |
| [w1c_register.c](examples/w1c_register.c) | 書き戻す値を変えて、消えるフラグを比較する |
| [bit_alignment.c](examples/bit_alignment.c) | 16ビットに上位寄せした65が、そのまま読むと4160になる |

## まとめてビルド・テストする

C11コンパイラ、CMake 3.16以降、Ninjaを使います。8ビットと16ビットの固定幅整数型がある環境を想定しています。

```sh
cmake -S . -B build -G Ninja -DCMAKE_C_COMPILER=gcc
cmake --build build
cd build
ctest --output-on-failure
```

各サンプルの終了コードに加え、[境界値テスト](tests/boundaries.c)で符号の切り替わり、10ビット全1024通り、W1Cの初期値と書き込み値の全65,536組などを確認します。

## 関連記事

- [1を書いたらフラグが消える？ W1Cレジスタの書き戻しに注意](https://qiita.com/okakousuke1124/items/e82e9ba5d3a28ddc9e28)
- [0x1234は12 34？ 34 12？ エンディアンとバイト順の確認](https://qiita.com/okakousuke1124/items/a2dbe4a5628c87b25b57)

## ライセンス

[MIT License](LICENSE)
