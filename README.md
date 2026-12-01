# LCD White DS

Nintendo DSシリーズの上下画面を白一色（RGB555 `0x7FFF`）にするHomebrewです。

## 起動方法と機種ごとの動作

`lcd-white-ds.nds` を、使用するローダーが読み込めるSDカードにコピーしてください。

| 機種 | 起動方法 | バックライト |
| --- | --- | --- |
| 初代DS | Homebrew対応フラッシュカードからDSモードで起動 | 上下を点灯。通常の初代DSでは輝度は固定 |
| DS Lite | Homebrew対応フラッシュカードからDSモードで起動 | 4段階の最大輝度を指定 |
| DSi / DSi LL | TWiLight Menu++などから起動。5段階の輝度制御を使う場合はDSiモード（TWLモード）を選択 | DSiモードでは5段階の最大輝度を指定 |
| 3DS / 2DS系 | TWiLight Menu++などから起動。上下のDS互換表示領域が白になる想定 | 本体の最大輝度に切り替わるかは未確認 |

DSi / DSi LLでは、設定した輝度が再起動後も残る場合があります。

## 表示とスリープ

表示は白一色で、文字やUIはありません。アプリ側で自動スリープを無効にするため、初代DS・DS Lite・DSi系では蓋を閉じても点灯を維持する想定です。3DS / 2DS系での蓋閉じやスリープスイッチによる動作は未確認です。

毎フレームVBlankを待ち、終了キーだけを確認します。Wi-Fi通信・音声再生・SDへの書き込みは行いません。

## 終了・ソフトリセット

`L + R + START + SELECT` の同時押しで終了します。対応する終了用コード（bootstub）をローダーが用意している場合は、そのコードに制御を渡します。戻り先は起動方法に依存し、bootstubがなければBlocksDSの標準終了処理により本体メニューへ再起動、または電源オフになります。TWiLight Menu++ / nds-bootstrap固有のゲーム内メニューとは別の終了経路です。

## ビルドと確認

[BlocksDS 1.25.0](https://blocksds.skylyrac.net/docs/setup/) とWonderful Toolchainを用意し、このフォルダで `make` を実行します。SDKを標準外の場所に置いた場合は、環境変数 `BLOCKSDS` にSDKの `core` ディレクトリを指定してください。

Apple SiliconのmacOSでARM GCC 16.2.0とBlocksDS 1.25.0を使ってビルドし、ndstoolでDS/DSi両対応ヘッダー（ユニットコード `0x02`）、CRC、NitroFSにファイルがないことを確認しました。実機での起動、表示、蓋閉じ、輝度、終了動作は未検証です。

- [BlocksDSのバックライト制御](https://blocksds.skylyrac.net/tutorial/intermediate/peripherals/)
- [BlocksDSのローダー復帰処理](https://blocksds.skylyrac.net/docs/internal/exit_to_loader/)

同梱バイナリのランタイムとARM7最小コアには [BlocksDS / libnds](https://codeberg.org/blocksds/libnds) を使用しています。
