# 初めに

Pinstreamは、Arduino向けに開発したiostreamのような感覚でpinの制御をするためのライブラリです。

2026/12/15(JST)時点では、ATMega328P向けに調整されています。

# 基本機能

## 入力系

[-] input::pin>>xx;

指定したpinの読み取り値を変数xxに格納

（ADConlyにも対応）

[-] pullup::pin>>xx;

pullupとして読み取り

[-] dinput::pin>>xx;

A0~A5をdigitalとして扱う。

## 出力系

[-] output::pin<<xx;

普通の出力です。

[-] doutput::pin<<xx;

A0~A5をdigitalとして扱うときに使います。

[-] pwm::pin<<xx;

pwm機能があるピンに限ります。

[-] servo::pin<<xx;

servoはServo.hがincludeされているとき使用可能です。


## そのほか

[-] 一括操作機能

| 機能 | 構文 | 動作 | 
|---|---|---|
| 配列入力 | `any >> array` | ピン番号順に読み取り、配列に格納 | 
| 配列出力 | `any << array` | 配列の値をピン番号順に出力 |
| 一括同値出力 | `any << value` | 複数のピンに同じ値を出力 |

[-] ピンの状態管理機能

状態の種類
| 状態 | 値 | 意味 |
|---|---:|---|
| `good` | `00` | 正常 |
| `eof` | `01` | 終端 |
| `fail` | `10` | 失敗 |
| `bad` | `11` | 破壊 |

[-] バージョン取得

PINSTREAM_VERSION

MAJOR_VERSION

MINOR_VERSION

PATCH_VERSION
