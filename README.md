# DC_vid_set_mode

KallistiOS の `vid_set_mode()` を使って、ドリームキャストの画面モード（解像度・ピクセルモード）を切り替えるサンプルプログラムです。

## 動作内容

`vid_set_mode(解像度, ピクセルモード)` で以下の組み合わせを切り替え、各モードで画面を描画します。

| 解像度 | ピクセルモード |
| --- | --- |
| `DM_320x240` | `PM_RGB555`（15bit） |
| `DM_640x480` | `PM_RGB565`（16bit） |
| `DM_768x480` | `PM_RGB0888`（32bit） |

- 汎用モード `DM_*` を指定しているため、VGA / NTSC / PAL の実際のモードはケーブル種別に応じて KallistiOS が選択します。
- モード変更後は `vid_mode->width` / `height` / `pm` を参照し、`vram_s`（16bit）または `vram_l`（32bit）に直接描画します。
- 画面には次の内容を表示します。
  - 上半分：8色のカラーバー
  - 下半分：R / G / B / 白のグラデーション（ビット深度による階調の違いを確認できます）
  - 画面端の枠線（解像度の範囲確認用）
  - BIOS フォントによる現在のモード名
- `PM_RGB888P`（24bit パック）は BIOS フォント描画が非対応のため対象外にしています。

## 操作方法

| ボタン | 動作 |
| --- | --- |
| A | 解像度を切り替え |
| X | ピクセルモードを切り替え |
| Y | 自動切り替えの ON / OFF（初期値 ON、約4秒ごとに全9通りを巡回） |
| START | 終了 |

## 必要な環境

- [DreamSDK](https://dreamsdk.org/)（`C:\DreamSDK` にインストール）
- [Flycast](https://github.com/flyinghead/flycast)（`C:\flycast\flycast.exe`）

## ビルド

PowerShell またはコマンドプロンプトから：

```powershell
.\build.bat
```

DreamSDK Shell を使う場合は、このフォルダで次を実行します。

```sh
make
```

ビルドに成功すると `vid_set_mode.elf` が生成されます。`build.bat clean` または `make clean` で生成物を削除できます。

## 実行（Flycast）

```powershell
.\run.bat
```

`vid_set_mode.elf` が無い場合は先にビルドしてから、Flycast で ELF を直接起動します。

実機で dcload を使う場合は、DreamSDK Shell から `make run` で `dc-tool` 経由の転送ができます。

## ファイル構成

| ファイル | 内容 |
| --- | --- |
| `main.c` | サンプル本体 |
| `Makefile` | KallistiOS 用 Makefile |
| `build.bat` | DreamSDK 環境で `make` を実行するスクリプト |
| `run.bat` | Flycast でサンプルを起動するスクリプト |
