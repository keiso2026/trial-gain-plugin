# TrialGain ― 試作用VSTプラグイン

JUCE 8 で作った、シンプルなステレオ・ゲイン（音量）ユーティリティです。
GitHub Actions の macOS ランナーでビルドして、Mac 用の VST3 / AU を受け取るための試作用プロジェクトです。

## このプラグインについて

- **名前**: TrialGain（メーカー名: keiso）
- **パラメーターは1つだけ**: Gain（ゲイン）
  - 範囲: **-60 dB ～ +12 dB**、初期値 **0 dB**
  - DAW からオートメーションできます
  - 音量が滑らかに変化するようスムージング処理が入っているので、つまみを動かしても「ジッパーノイズ」（プチプチというノイズ）は出ません
- **画面**: ロータリーつまみ1個と、現在の dB 値の表示だけのシンプルなものです
- **形式**: VST3 と AU（Audio Unit）の両方をビルドします
- **動作環境**: macOS 10.13（High Sierra）以降（Intel Mac）／ macOS 11（Big Sur）以降（Apple Silicon Mac）。ユニバーサルバイナリです。したがって macOS 10.15 Catalina でも動作します。最低バージョンはビルド設定で 10.13 に固定しています（`CMAKE_OSX_DEPLOYMENT_TARGET=10.13`）

## ビルドの仕組み

このプロジェクトを GitHub に置くと、`.github/workflows/build.yml` の設定により、
GitHub の Mac（macos-15 ランナー）が自動でビルドします。
Apple Silicon / Intel 両対応のユニバーサルバイナリです。
JUCE 本体はビルド時に自動でダウンロードされるので、リポジトリにはこのプロジェクトのファイルだけを置けば大丈夫です。

## 手順

### 1. GitHub に新しいリポジトリを作る

1. GitHub にログインし、右上の「+」→「New repository」を開きます
2. Repository name に好きな名前（例: `trial-gain`）を入れます
3. **Public** を選びます（Public だとビルド時間の無料枠を気にせず使えます）
4. 「Create repository」を押します

### 2. プロジェクトのファイルをアップロードする

1. 作成したリポジトリのページで「uploading an existing file」を開きます
   （または「Add file」→「Upload files」）
2. このプロジェクトのファイル・フォルダを**中身ごと全部**ドラッグ＆ドロップします
   - `CMakeLists.txt`
   - `README.md`
   - `.gitignore`
   - `Source` フォルダ
   - `.github` フォルダ（隠しフォルダなので見落としに注意してください）
3. 「Commit changes」を押します

> ⚠ `.github` フォルダが入っていないと自動ビルドが動きません。
> Mac の Finder で隠しフォルダを表示するには `Command + Shift + .` です。

### 3. Actions でビルドを実行する

- ファイルをアップロード（main ブランチへの push）すると自動でビルドが始まります
- 手動で実行したい場合は、リポジトリの **Actions** タブ →「Build macOS plugin」→「Run workflow」を押します
- ビルドには数分〜十数分かかります。緑色のチェックマークが付けば成功です

### 4. 成果物をダウンロードする

1. Actions タブで完了した実行（run）を開きます
2. ページ下部の **Artifacts** から `TrialGain-macOS` をダウンロードします
3. zip を展開すると、中に次の2つが入っています
   - `TrialGain.vst3`
   - `TrialGain.component`

### 5. Mac にインストールする

展開した2つを、それぞれ決まったフォルダにコピーします。

| ファイル | コピー先 |
|---|---|
| `TrialGain.vst3` | `~/Library/Audio/Plug-Ins/VST3/` |
| `TrialGain.component` | `~/Library/Audio/Plug-Ins/Components/` |

### 6. 隔離属性を外す（未署名ビルドのため必要）

このビルドには Apple の署名が付いていないため、ダウンロードしたままでは macOS にブロックされることがあります。
ターミナルで次の2行を実行してください。

```sh
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/TrialGain.vst3
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/Components/TrialGain.component
```

（自分で使う分にはこれで十分です。人に配布する場合は Apple Developer 登録と署名・公証が別途必要になります。）

### 7. Studio One で確認する

1. Studio One を起動します（起動時に新しいプラグインがスキャンされます）
2. エフェクト一覧に **TrialGain**（keiso 製）が表示されれば成功です
3. トラックに挿して、つまみを回すと音量が変わり、dB 表示も追従します

## ローカルでビルドする場合（参考）

Mac に Xcode と CMake があれば、手元でもビルドできます。

```sh
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_DEPLOYMENT_TARGET=10.13 -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build --config Release
```

成果物は `build/TrialGain_artefacts/Release/` 以下に出力されます。

## プロジェクト構成

```
.
├── CMakeLists.txt            ビルド設定（JUCE 8.0.10 を自動取得）
├── Source/
│   ├── PluginProcessor.h/.cpp  音処理（ゲイン＋スムージング）とパラメーター
│   └── PluginEditor.h/.cpp     画面（ロータリーつまみ＋dB表示）
└── .github/workflows/
    └── build.yml             GitHub Actions の自動ビルド設定
```

## ライセンス

Copyright (C) 2026 keiso

このプロジェクトはフリーソフトウェアです。GNU Affero General Public License v3.0（AGPL-3.0）の条件のもとで利用できます。全文は同梱の LICENSE ファイルをご覧ください。

フレームワークには JUCE 8 を使用しており、JUCE の AGPLv3 オープンソースライセンスのもとで利用しています。
