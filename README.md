# LCD White DS

`lcd-white-ds.nds` をSDカードにコピーし、TWiLight Menu++などのDSi対応Homebrewローダーから **DSiモード（TWLモード）** で起動してください。

アプリ開始時に上下画面の背景色をRGB555の `0x7FFF` に設定します。表示は白一色で、文字やUIはありません。BlocksDSの `disableSleep()` で蓋による自動スリープを無効にし、`systemSetBacklightLevel(PM_BACKLIGHT_MAX)` で上下のバックライトを点灯して、DSiの輝度を5段階の最大に設定します。DS互換モードで起動した場合、DSi固有の輝度制御は利用できません。DSiでは設定した輝度が再起動後も残る場合があります。

毎フレームVBlankを待ち、終了キーだけを確認します。Wi-Fi通信・音声再生・SDへの書き込みは行いません。

## 対応機種

- 初代DS・DS Liteでは、Homebrew対応のフラッシュカードからDSモードで起動します。初代DSのバックライトは通常オン・オフのみで、DS Liteは4段階の最大輝度になります。
- DSi・DSi LLでは、DSiモードで5段階の最大輝度を指定します。
- 3DS・2DS系では、TWiLight Menu++などから起動すればDS互換表示領域が白になる想定です。本体の最大輝度への切り替えやスリープ時の点灯維持は未確認です。

## 終了・ソフトリセット

`L + R + START + SELECT` の同時押しで終了します。対応する終了用コード（bootstub）をローダーが用意している場合は、そのコードに制御を渡します。戻り先は起動方法に依存し、bootstubがなければBlocksDSの標準終了処理により本体メニューへ再起動、または電源オフになります。TWiLight Menu++ / nds-bootstrap固有のゲーム内メニューとは別の終了経路です。

## ビルドと確認

[BlocksDS 1.25.0](https://blocksds.skylyrac.net/docs/setup/) とWonderful Toolchainを用意し、このフォルダで `make` を実行します。SDKを標準外の場所に置いた場合は、環境変数 `BLOCKSDS` にSDKの `core` ディレクトリを指定してください。

Apple SiliconのmacOSでARM GCC 16.2.0とBlocksDS 1.25.0を使ってビルドし、ndstoolでDS/DSi両対応ヘッダー（ユニットコード `0x02`）、CRC、NitroFSにファイルがないことを確認しました。実機での起動、表示、蓋閉じ、輝度、終了動作は未検証です。

- [BlocksDSのバックライト制御](https://blocksds.skylyrac.net/tutorial/intermediate/peripherals/)
- [BlocksDSのローダー復帰処理](https://blocksds.skylyrac.net/docs/internal/exit_to_loader/)

同梱バイナリのランタイムとARM7最小コアには [BlocksDS / libnds](https://codeberg.org/blocksds/libnds) を使用しています。
