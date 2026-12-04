# D3D11Helper サンプル

D3D11Helper の使い方を示すサンプル集です。

| サンプル | 内容 | 主に使う機能 |
| --- | --- | --- |
| [`01_HelloDevice`](01_HelloDevice) | 最小の初期化。アダプタ名・feature level・基本情報を表示 | `D3D11Core` / `D3D11CoreConfig` / `D3D11DeviceContext` |
| [`02_ComputeGrayscale`](02_ComputeGrayscale) | 画像を GPU でグレースケール変換し、CPU readback で検証 | `D3D11ComputePipeline` / SRV / UAV / `D3D11StagingBuffer` |
| [`03_HelloTriangle`](03_HelloTriangle) | Win32 ウィンドウに三角形を描画 | swapchain / graphics pipeline / render target |
| [`04_BufferCompute`](04_BufferCompute) | GPU buffer compute | buffer / compute shader / staging readback |
| [`05_DynamicStreaming`](05_DynamicStreaming) | dynamic texture streaming | dynamic texture / `Map` / `Unmap` |
| [`06_SharedResource`](06_SharedResource) | shared resource 作成 | shared texture / D3D11.4 fence |
| [`07_ProcessingFusedConvertResize`](07_ProcessingFusedConvertResize) | NV12 → RGBA resize を fused dispatch で実行し、CPU readback で検証 | `D3D11ProcessingContext` / `D3D11FusedProcessor` / NV12 plane view |
| [`08_ProcessingP010Rgba16`](08_ProcessingP010Rgba16) | P010 / RGBA16F の Processing API 使用例 | P010 plane view / `R16G16B16A16_FLOAT` / `D3D11FormatConverter` |
| [`26_WebcamChromaKey`](26_WebcamChromaKey) | Webカメラのクロマキーをライブ調整 | `D3D11ChromaKeyProcessor` / Media Foundation |

## Webカメラでクロマキーを試す

リポジトリのルートで次を実行します。引数を省略すると最初のカメラを開きます。別のカメラを使う場合は実行時に `1`、`2` などの番号を渡してください。

```powershell
cmake -S . -B out/webcam -A x64 -DD3D11HELPER_BUILD_SAMPLES=ON
cmake --build out/webcam --config Release --target D3D11Sample_26_WebcamChromaKey
.\out\webcam\sample\Release\D3D11Sample_26_WebcamChromaKey.exe
```

**Open background...** から PNG、JPEG、BMP、TIFF などの背景画像を選べます。画像はカメラの解像度に合わせて伸縮し、選択前は単色のグレーを使います。実行中に別の画像へ切り替えられます。

背景をクリックして元映像からキー色を選びます。**Hue tolerance (degrees)** は BT.709 の Cb/Cr 平面で許容する色の方向差を表します。初期値は緑を中心に ±20° で、±0～60° の範囲を 1° 刻みで調整できます。明るさが違っても色の方向が同じ緑を置換できます。RGB の最大値と最小値の差が 8/255 未満、または最大値の 10% 未満の画素は前景に残します。この条件に該当する画素をクリックすると再選択を促します。

背景と判定した画素には指定画像の同じ位置の色をコピーし、前景には元のカメラ画素を使います。**Remove isolated dots** で周囲8画素と異なる孤立点を除去できます。表示は合成、元映像、二値マット（白が前景、黒が背景）から選べます。終了は Esc またはウィンドウの閉じるボタンです。

**Capture** を押すと、その時点のカメラフレームを元の解像度で保存します。保存先は起動時の作業フォルダ内の `captures/<日時>/` で、ボタンの右にフルパスを表示します。どの表示モードからでも、元画像 `original.png`、背景を上書きした画像 `composite.png`、上書き位置 `overwrite_mask.png` の3枚を同時に取得できます。保存マスクでは、孤立点除去の設定を反映した最終判定で **白（255）が上書き、黒（0）が元画像を保持** です。

カメラ入力には Windows の Media Foundation を使用します。クロマキーは GPU、プレビューは処理結果を読み戻して GDI で表示します。

## 位置づけ

- **01 → 02** で、初期化、compute dispatch、CPU readback の基本を確認できます。
- **03** はウィンドウ付きの graphics pipeline サンプルです。
- **04** は texture ではなく buffer compute の使い方を示します。
- **05** は毎フレーム CPU から GPU へ更新する dynamic texture の使い方を示します。
- **06** は D3D11/D3D12 interop で必要になる shared resource の入口です。
- **07** は Processing Layer の fused convert+resize を 1 dispatch で実行する例です。
- **08** は P010 と RGBA16F の format 拡張を使う例です。

API の詳細は [`../doc`](../doc) を、Processing Layer は [`../doc/D3D11Processing.md`](../doc/D3D11Processing.md) を参照してください。

---

## 必要環境

- Windows 10 / 11
- Direct3D 11 対応 GPU（サンプル側では基本的に `allowWarpAdapter = true`）
- Visual Studio 2019 以降（MSVC）
- CMake 3.20 以降
- DXC を使うサンプルは実行時に `dxcompiler.dll`（必要に応じて `dxil.dll`）が必要

---

## ビルド

リポジトリルートからビルドします。

```bat
cmake -S . -B out/build/default -G "Visual Studio 17 2022" -A x64 ^
  -DD3D11HELPER_BUILD_SAMPLES=ON ^
  -DD3D11HELPER_BUILD_TESTS=ON

cmake --build out/build/default --config Release
```

Visual Studio generator の場合、生成物は次のような場所に出ます。

```text
out/build/default/sample/Release/D3D11Sample_01_HelloDevice.exe
out/build/default/sample/Release/D3D11Sample_02_ComputeGrayscale.exe
out/build/default/sample/Release/D3D11Sample_03_HelloTriangle.exe
out/build/default/sample/Release/D3D11Sample_04_BufferCompute.exe
out/build/default/sample/Release/D3D11Sample_05_DynamicStreaming.exe
out/build/default/sample/Release/D3D11Sample_06_SharedResource.exe
out/build/default/sample/Release/D3D11Sample_07_ProcessingFusedConvertResize.exe
out/build/default/sample/Release/D3D11Sample_08_ProcessingP010Rgba16.exe
```

構成や generator によって出力パスは変わります。Visual Studio generator の場合は `Debug` / `Release` などの構成別ディレクトリが作られます。

---

## 実行

```bat
out\build\default\sample\Release\D3D11Sample_01_HelloDevice.exe
out\build\default\sample\Release\D3D11Sample_02_ComputeGrayscale.exe
out\build\default\sample\Release\D3D11Sample_07_ProcessingFusedConvertResize.exe
out\build\default\sample\Release\D3D11Sample_08_ProcessingP010Rgba16.exe
```

`RESULT: OK` が出るサンプルは、GPU 実行・読み戻し・検証まで完了しています。

その他のサンプル:

- `D3D11Sample_03_HelloTriangle.exe` — ウィンドウが開き、三角形が表示されます。GUI 環境が必要です。
- `D3D11Sample_04_BufferCompute.exe` — GPU で buffer compute を実行し、CPU 参照と一致するか検証します。
- `D3D11Sample_05_DynamicStreaming.exe` — dynamic texture streaming を実行します。
- `D3D11Sample_06_SharedResource.exe` — shared resource と fence 関連の基本処理を検証します。
- `D3D11Sample_07_ProcessingFusedConvertResize.exe` — NV12 → RGBA resize を 1 dispatch で実行します。
- `D3D11Sample_08_ProcessingP010Rgba16.exe` — P010 / RGBA16F の Processing API 使用例を検証します。

---

## 自分のプロジェクトへの組み込み

CMake を使わない場合も、基本は同じです。

1. インクルードパスに `include/` と `include/D3D11Helper/` を追加する。
2. `src/*.cpp` を自分のビルドに含める。
3. Processing Layer を使う場合は `shaders/D3D11Processing/` を実行時に参照できる場所へ置く。
4. 次のようにインクルードする。

```cpp
#include "D3D11Core/D3D11Core.hpp"
#include "D3D11Gpu/D3D11Gpu.hpp"
#include "D3D11Processing/D3D11Processing.hpp"
```

リンクするシステムライブラリ（`d3d11` / `dxgi` / `dxguid` / `d3dcompiler` / `dxcompiler`）は `D3D11Common.hpp` の `#pragma comment(lib, ...)` で MSVC 向けに自動指定されます。
