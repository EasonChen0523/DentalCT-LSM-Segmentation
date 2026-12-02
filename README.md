# Dental CT level-set segmentation (2011 historical source)

Visual Studio 2005 MFC/OpenGL program that reads a directory of CT DICOM slices with VTK 5.6, segments tooth-root contours on those slices with a level-set method, and writes the contour points to a text `.pts` file. The sources are kept so they can be read. They are not a current build, and they are not a clinical product.

No patient data, DICOM files, scans, or photographs are included.

The level-set step the original menu handler ran is also available as a C++17 library and a command-line tool under `modern/`. The Visual Studio tree is unchanged. See Modern C++ port.

Related journal paper, cited by DOI only: https://doi.org/10.1016/j.compbiomed.2014.02.001

## 繁體中文摘要

這是 2011 年碩士研究中，用來讀取 CT（DICOM）切層、以 level set 擷取牙根輪廓，並把輪廓點寫成 `.pts` 文字檔的歷史原始碼（Visual Studio 2005、MFC、OpenGL、VTK 5.6）。研究流程裡的其他步驟不在這個程式：DICOM 顱骨模型擷取使用商用軟體 Mimics；顱骨模型與口內掃描模型的對位，以及點雲網格化，使用實驗室內部軟體（此儲存庫不描述該軟體的內容）；牙根網格平滑使用商用軟體 Geomagic。本儲存庫沒有病患資料，也不做成臨床使用的主張。原始碼已從 Big5（cp950）轉成 UTF-8 供閱讀，不預期能在現代工具鏈上原樣編譯。可編譯、可執行的 C++17 版本在 `modern/`，說明見「Modern C++ port」。

## Research workflow

The tooth-model research used several programs. This repository is only one of them.

| Stage | Where it was done | In this repository? |
| --- | --- | --- |
| Tooth-root contours on CT slices, exported as a `.pts` point file | This program | Yes. Level-set code in `src/OpenGL/LevelSetSegmentation.cpp`, export in `COpenGLView::On32898` |
| Skull model extraction from DICOM | Mimics (commercial) | No |
| Registration of the skull model and an intraoral-scan model, and meshing of point clouds | In-house lab software | No. That software is not included, and its internals are not described here |
| Smoothing of the tooth-root mesh | Geomagic (commercial) | No |

This tree does not extract a skull surface, register models, build a mesh, or smooth a mesh. A comment on `On32898` mentions meshing unordered points; the function only writes coordinates.

## What the program implements

The solution is one MFC application. Behaviour below is what the sources do, including author comments that mark an attempt as failed.

### DICOM read and slice display

`COpenGLDoc::OnReadDicom` (`src/OpenGL/OpenGLDoc.cpp`) opens a file dialog filtered to `*.DCM` and passes that file's directory to `COpenGLDoc::ReadDICOM`. `ReadDICOM` uses VTK 5.6 `vtkDICOMImageReader`: `SetDirectoryName`, `GlobalWarningDisplayOff`, `UpdateWholeExtent`, `GetPixelSpacing`, and `GetOutput()` as a `vtkImageData` (`Update`, `GetScalarRange`, `GetDimensions`). No DICOM path is hard-coded.

`COpenGLView::RenderDICOMimage` and `COpenGLView::LoadDICOMTexture` (`src/OpenGL/OpenGLView.cpp`) display the current slice with OpenGL.

### Level set

Declarations are in `src/OpenGL/LevelSetSegmentation.h`. Definitions are in `src/OpenGL/LevelSetSegmentation.cpp`. Menu handlers in `OpenGLView.cpp` call them.

Shared pieces: `Delta`, `Heaviside`, `G_function`, `EdgeIndicator`, `EdgeIndicator_dx`, `EdgeIndicator_dy`, `ImageGradientMagnitude`, `InitializeLevelSetFunc`.

Evolution routines:

- `LevelSetMethod`
- `LevelSetMethod_CenDiffer` — one overload is commented `實用版本`; another is commented `經證實沒有幫助`
- `LevelSetMethod_Iprior`, `LevelSetMethod_Iprior_2`, `LevelSetMethod_Iprior_Rcompetition`
- `CoupledLevelSetMethod_Iprior`
- `LevelSetMethod_Coupled` — comment: version without shape prior and intensity prior
- `LevelSetMethod_IandSprior` — the header comment is `2011/06/22 Shape prior 失敗`. `COpenGLView::OnSnakeLevelsetsandiprior` is commented `Shape prior , coding 失敗`. The function body is present; the author's comments mark the shape-prior attempt as failed
- `ImprovedLevelSetMethod_Singled` — comment: `For CT tooth root segmentation`. The header calls this the improved level-set method used in the literature to extract a tooth contour
- `ImprovedLevelSetMethod_Coupled` — empty function body
- `MovingFronts_Curvature`, `MovingFronts_Curvature2`, `MovingFronts_Curvature2_2` (comment: weaker result), `MovingFronts_Curvature2_3` (comment names it GAC and says the extra terms did not help), `MovingFronts_Curvature3`
- `ShapePrior_PartialX`, `ShapePrior_PartialY`

Snake-menu handlers in `OpenGLView.cpp`: `OnSnakeLevelset`, `OnSnakeLevelSetIprior`, `OnSnakeLevelsetsandiprior`, `OnSnakeCoupledlevelset`, `OnSnakeImprovedlevelset`. `OnSnakeSavezerocurve` appends the current zero-level contour to `ToothVertices`, setting Z from the slice index and VTK pixel spacing.

### `.pts` export

`COpenGLView::On32898` is the menu item `另存新檔(.pts)` (`ID_32898` in `src/OpenGL/OpenGL.rc`). It writes `../ToothVertices.pts` as text, one point per line: `x y z`. It does not create triangles or a mesh.

### Greedy snake

`src/OpenGL/Snake.cpp` and `Snake.h`. `COpenGLView::OnSnakeGreedy` is commented as a test of the snake algorithm. The implementation is a greedy active contour on a 3×3 window:

- `SnakeInital`, `SnakeAvgeDistance`, `SnakeCurvature`
- `SnakeEnergyOne`, `SnakeEnergyTwo`, `SnakeEnergyThree`, `SnakeEnergyFour`
- `SnakeDistAdjust`, `SnakeMotionAlgorithm`

`SnakeMotionAlgorithm` steps each contour point to the minimum of a weighted sum of those energies. This is separate from the level-set path. Some comments in these two files could not be recovered; see Encoding.

### 2D region growing

`src/OpenGL/imagefilter.cpp` and `imagefilter.h`, class `ImageFilter`:

- `RegionGrowing`, `RegionGrowing_8`
- `CorrectRegionGrowing` (one overload is commented `實用版`)
- `CorrectRegionGrowing_withoutFlowing`
- `RegionGrowingWithDev`, `AdaptiveRegionGrowing`

`OpenGLView.cpp` calls them from the `Dental Funcion` menu (`OnDentalfuncionRegiongrowing` and the related handlers). This is 2D pixel region growing on a slice. It is not a point-cloud meshing algorithm.

The same class also contains slice filters used by the other menus: mean, geometric mean, harmonic mean, median, adaptive median, Laplacian, binary morphology, histogram equalisation, gradient, and 2D DFT / band-reject / high-pass / low-pass / notch filters.

### Ellipse fitting helper

`COpenGLView::ToothEllipseFit` uses the OpenCV 1.0 C API (`IplImage`, `cvFindContours`, `cvFitEllipse`). The resource script has a `Dental Funcion` item `EllipseFitting` (`ID_DENTALFUNCION_ELLIPSEFITTING`). No `ON_COMMAND` entry for that id is present in the message maps, so the menu item is not wired to `ToothEllipseFit` in this tree.

### Other files

`OpenGL.cpp`, `MainFrm.cpp`, `MyDlg2.cpp`, `ThresholdDlg.cpp`, `stdafx.cpp`, and their headers are the MFC application shell, frame, and small dialogs. `src/OpenGL/ReadMe.txt` is the Visual Studio 2005 MFC wizard overview, not a description of the segmentation method.

## What this repository does not contain

- Skull extraction, model registration, point-cloud meshing, or mesh smoothing
- Third-party headers or binaries (VTK, OpenCV, GLUT, GLEW, GLAUX, OpenGL import libraries)
- The icon and toolbar bitmap the resource script names (see Resources)
- Sample CT data
- A licence. Nothing in this repository is granted for reuse until the copyright holder adds one

## Layout

```text
src/OpenGL.sln                  Visual Studio 2005 solution
src/OpenGL/OpenGL.vcproj        VC++ 8.0 project
src/OpenGL/*.cpp, *.h           application and algorithm sources
src/OpenGL/OpenGL.rc            menus, dialogs, resource script
src/OpenGL/resource.h
src/OpenGL/ReadMe.txt           MFC wizard text
src/OpenGL/res/OpenGL.rc2       hand-edited resources (text only)
archive/LevelSetSegmentation.c.txt
archive/README.md
modern/                         C++17 library, command-line tool, and tests
```

The solution still points at `OpenGL\OpenGL.vcproj`, which matches this layout. `archive/LevelSetSegmentation.c.txt` is not in the project file. See `archive/README.md` for why it was kept.

## Encoding

Author sources were Big5 / code page 950, with CRLF. `OpenGL.vcproj` declared `encoding="big5"`. The project uses MBCS (`CharacterSet="2"`) and resource culture `1028` (zh-TW). `OpenGL.sln` was already UTF-8 with a BOM. `resource.h` was ASCII.

Text in this repository is UTF-8. `.gitattributes` checks the Visual Studio sources out as CRLF. Chinese comments were not translated.

`Snake.cpp` (72 comment lines) and `Snake.h` (7 comment lines) contain byte sequences that are not valid cp950. Decoding those pairs as Big5-HKSCS or GBK/GB18030 does not recover a reliable sentence: GB18030 accepts many of them as unrelated rare characters. Each garbled comment was replaced with:

```text
// (original comment unreadable after encoding conversion)
```

Comments on the same lines that were valid cp950, and all of the code, were left as they were. Missing characters were not guessed. The replaced lines are Snake.cpp 8–13, 47, 53–54, 75–76, 103–107, 123, 154, 160–163, 202, 212–217, 228, 258, 267–270, 318, 327–330, 336, 349, 366, 380, 382, 400, 402, 409, 416–425, 431, 441, 444, 446–448, 452–453, 456, 464, 470, 479, 490, 495, and Snake.h 13, 16–17, 19, 28, 32, 35.

Because the project is MBCS, a Visual Studio 2005 build expected cp950 source. These UTF-8 files are for reading. They are not a drop-in replacement for the original code page.

`OpenGL.vcproj` now says `encoding="utf-8"`. Its filter name `Resource.h` was changed to `resource.h` so it matches the file name in this tree. On Windows those two names were the same file. Includes such as `"ImageFilter.h"` still use the original casing; the file on disk is `imagefilter.h`.

## Historical build

The C++17 port under `modern/` is a separate CMake build. This section is only about the Visual Studio 2005 tree.

Recorded toolchain, from the project files and the headers they include:

- Visual Studio 2005 (solution format 9.00, `.vcproj` version 8.00), Win32, MFC in a shared DLL (`UseOfMFC="2"`)
- VTK 5.6, used only through `vtkDICOMImageReader` and `vtkImageData`
- OpenCV 1.0 era import libraries `cv.lib`, `cxcore.lib`, `highgui.lib`, and headers included as `cv/cv.h` and `cv/highgui.h`
- GLUT (`glut32.lib`, `gl/glut.h`), GLEW (`glew32.lib`, `gl/glew.h`), GLAUX (`glaux.lib`, `gl/glaux.h`), plus `gl/gl.h` and `gl/glu.h`

None of those third-party headers or libraries are in this repository, and they are not redistributed here. The original project also had a sibling `lib` directory for the non-VTK import libraries. That directory is not included. The linker setting still ends with `../lib`, which is the project-relative path from `src/OpenGL/`.

Set these macros to the VTK 5.6 trees you supply yourself, before opening the solution. Visual Studio expands environment variables of the same names.

| Macro | Role |
| --- | --- |
| `VTK_DIR` | VTK 5.6 build tree. The compiler include list starts here. The linker uses `$(VTK_DIR)\bin\Debug` for Debug and `$(VTK_DIR)\bin\release` for Release. The lowercase `release` segment is the original project setting |
| `VTK_SOURCE_DIR` | VTK 5.6 source tree. The include list appends `\Filtering`, `\IO`, `\Common`, `\Graphics`, `\Hybrid`, `\Imaging`, `\Parallel`, `\Rendering`, `\Utilities`, `\Views`, `\VolumeRendering`, `\Widgets`, and `\Wrapping` |

This is not expected to build on a modern toolchain as it stands. The UI is MFC. The DICOM calls are the VTK 5.6 API (`UpdateWholeExtent`, `GetOutput()`). The OpenCV calls are the 1.0 C API (`IplImage`, `cvFindContours`, `cvFitEllipse`). GLAUX is obsolete. The UTF-8 conversion and the missing resource files (below) are further reasons a VS2005 build of this tree will not match the 2011 binary. The sources are here for reading and reference.

The program still writes these relative paths when the corresponding commands run. They were left as written. They are not personal paths, and no sample output is included.

- `Contour.txt` (`OpenGLView.cpp`)
- `../ToothVertices.pts`
- `../Background Hist.txt`, `../Flipped Object Hist.txt`
- `../ROI Phi.txt`, `../ROI Shape prior.txt`
- `../Volume Hist.txt`
- `../2Dglobal Hist.txt` (`OpenGLDoc.cpp`)

## Resources not included

`src/OpenGL/OpenGL.rc` and `OpenGL.vcproj` reference these files, which were not part of the source upload and are not in the repository:

- `src/OpenGL/res/OpenGL.ico`
- `src/OpenGL/res/OpenGLDoc.ico`
- `src/OpenGL/res/Toolbar.bmp`

`src/OpenGL/res/OpenGL.rc2` is included. It is the short text file the resource script says Visual C++ does not edit directly. The resource compiler cannot finish without the icon and bitmap files. Those files were not recreated.

## Data and use

The DICOM directory is chosen at run time. This repository includes no scans and no identifiers. It makes no clinical-use claim and is not a medical device or a treatment tool.

## Modern C++ port

`modern/` builds the level-set step the 2011 menu handler actually ran. It is a C++17 static library and the command-line tool `lsm-segment`. There is no GUI. CMake does not compile `src/` or `archive/`.

The ported evolution is `LevelSetMethod_CenDiffer` with the extra `int` argument, the overload marked `實用版本` in `src/OpenGL/LevelSetSegmentation.h`. `COpenGLView::OnSnakeLevelset` calls it 30 times with `mu = 0.04`, `lambda = 5`, `nu = 1`, `tau = 5` (`lambda` is `lamda` in the original source). The edge map is `EdgeIndicator` applied to `ImageGradientMagnitude` for 16-bit pixels, using central differences. The initial `phi` follows `OnSelectiontestSetlevelmap`: a closed seed is rasterized to `phi = 0`, `DefineInnerRegionofPhi` fills the interior with `-rho`, and the exterior is `+rho`, with `rho = 6`. The tool writes the zero-level crossings from `InterpolateFloatingContour`, which are the points `On32898` saved.

`Delta`, `Heaviside`, and `G_function` are included. `G_function` and `EdgeIndicator` are the same per-pixel formula. The seed is drawn as a 4-connected pixel chain before the flood fill. `CalContinuousPts2D` can leave diagonal gaps, and the 4-connected fill would leak through them. The finite-difference stencil is unchanged.

`--method improved` runs `ImprovedLevelSetMethod_Singled`. `OnSnakeImprovedlevelset` calls that routine 30 times with `mu = 0.04`, `lambda = 5`, `nu = 0.5`, `tau = 5`, and `beta = 0.5`. The length term is the expanded divergence of `(g + beta * prior^2) * N`, using central differences of the edge map and of a shape-prior phi. `--shape-prior` is a text file: optional `#` comments, then `width height`, then one value per pixel in row-major order (x fastest, y downward). `SetShapePrior` (`OnMenu32886`) filled that field by copying the previous slice's final phi. `--method central` remains the default. `default_nu()` is the balloon weight the matching menu used: 1 for central and 0.5 for improved. The CLI and `segment()` both use it when `nu` is left unset, so an improved run does not keep the central weight. An explicit `--nu` or `Parameters::nu` overrides that.

The original evolution assigned the prior's x derivative to the y term, and the bitmap loader called `EdgeIndicator_dx` for both edge-derivative maps. Both y derivatives are used here. The normalized-gradient divergence was left uninitialized on the border; those samples are 0.

### Differences from the 2011 flow

The step itself follows `ImprovedLevelSetMethod_Singled` and the practical `LevelSetMethod_CenDiffer` overload, with the y-derivative and border fixes above. The surrounding flow still differs:

- The edge map and the shape-prior derivatives are computed after the ROI crop, so those central differences are 0 on the ROI border. `OnFileOpen` built the edge map and both edge derivatives on the full bitmap, and `OnMenu32886` built the prior derivatives on the full `ShapePrior` grid. `OnSnakeImprovedlevelset` then stepped that full grid.
- The initial phi is the seed polygon, rasterized and flood-filled as in `OnSelectiontestSetlevelmap`. The first tooth-root slice (`OnSelectiontestSetinitiallevel`) filled the interior from a region-growing result (`FullRegion` and `CurrentContour`), not from that polygon.
- Zero-level crossings are searched only on the ROI grid, then shifted back by the ROI origin. `OnSnakeContour` copied the ROI phi into a full-slice buffer that had been filled with +6 and ran `InterpolateFloatingContour` on that padded image.
- The interior flood starts at the centroid of the de-duplicated 4-connected raster of the seed. `OnSelectiontestSetlevelmap` averaged every point returned by `CalContinuousPts2D`, repeats included, and that raster was not forced to stay 4-connected.
- The ROI is clamped to the image. `OnSelectiontestSetlevelmap` expanded the bounding box by the margin and did not clamp, so the ROI copy could read past the slice.

Not in this build: the forward-difference `LevelSetMethod`, the central-difference overload marked `經證實沒有幫助`, the intensity-prior and coupled routines, `LevelSetMethod_IandSprior` (marked as a failed shape prior), the empty `ImprovedLevelSetMethod_Coupled`, the moving-front experiments, the greedy snake, region growing, and DICOM reading.

Image input is PGM (`P2` or `P5`, 8-bit or 16-bit grayscale). Samples are kept as stored in the file unless `--window lo:hi` is set. The 2011 program did not evolve 16-bit pixels. `ReadDICOM` stored the volume in `PixelData_Z` as `unsigned char`, and `GetGrayValue` mapped the scalar range onto 0-255 before that buffer was copied into the slice. A 16-bit PGM should be windowed onto 0-255 first if the goal is to reproduce that input. `--window lo:hi` maps `lo` to 0 and `hi` to 255, rounds to the nearest integer, and clamps. PGM needs no third-party library, which keeps this build free of VTK and of a DICOM reader. A seed file is a closed polygon in pixel coordinates, one `x y` pair per line. `#` starts a comment.

```text
cmake -S modern -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

With the Makefile or Ninja generator the tool is `build/lsm-segment`. With the Visual Studio generator it is `build\Release\lsm-segment.exe`.

```text
build/lsm-segment --image slice.pgm --seed seed.txt --output contour.pts
build/lsm-segment --image slice.pgm --seed-circle 40 40 24 --output contour.pts
build/lsm-segment --image slice.pgm --seed-circle 40 40 24 --method improved --shape-prior previous-phi.txt --output contour.pts
```

Defaults for `--method central` match that menu handler: `--iterations 30 --mu 0.04 --lambda 5 --nu 1 --tau 5 --rho 6 --margin 10`. `--method improved` uses `--nu 0.5` and `--beta 0.5` unless those flags are set. Contour coordinates are written with 10 significant digits. `--z` is the third coordinate of every point (default `0`). The seed has to be a simple closed curve around the object. Its pixel centroid is the interior flood seed, as in the menu handler. A positive `--nu` shrinks that interior, so the seed needs to start outside the boundary. A shape prior of all zeros leaves the prior term inactive. `--window 0:4095` is one way to put a 16-bit slice into the 0-255 range the 2011 volume used.

### `.pts` format

Text, one point per line, separated by spaces: `x y z`. `x` and `y` are zero-level crossings on the input slice, origin at the top-left, `x` to the right, `y` downward, shifted back out of the ROI. `z` is `--z`. Points are not ordered into a polygon. Each adjacent sign change is recorded once. The original `ToothVertices.pts` is the same kind of list: coordinates only, no triangles.

### Tests

`modern/tests` builds disks and ellipses in memory and checks that the contour moves from the seed onto the synthetic edge. The same 30 steps on a flat image, which has no edge to stop the balloon, shrink further. The improved method is checked on disks, ellipses, and a synthetic tapered root, with a zero prior and with a prior copied from the seed. Two iterations of that step are locked against an independent evaluation of the same difference scheme. `modern/tests/reference` copies the practical `LevelSetMethod_CenDiffer` overload and `ImprovedLevelSetMethod_Singled` from the 2011 file for regression comparison. Over 3 steps on seeded random inputs the central step matches that copy with maximum absolute difference 0. The improved step matches on interior pixels when the reference is given the prior's x derivative as its y derivative, which is what the 2011 assignment does, and it differs when the corrected y derivative is used. The copied improved function clears the divergence border the 2011 source left uninitialized, so a later step's interior does not read that border. The comparison itself is the interior. No scan, photograph, or DICOM file is used. GitHub Actions builds this tree and runs those tests on Linux and Windows.

### 繁體中文

`modern/` 把 2011 年選單實際執行的 level set 步驟做成 C++17 靜態函式庫與命令列工具 `lsm-segment`，沒有圖形介面。CMake 不會編譯 `src/` 或 `archive/`。

移植的演化式是 `LevelSetMethod_CenDiffer` 多一個 `int` 參數的那個多載，也就是 `LevelSetSegmentation.h` 裡標成「實用版本」的函式。`OnSnakeLevelset` 以 `mu = 0.04`、`lambda = 5`、`nu = 1`、`tau = 5` 呼叫它 30 次（原始碼把 `lambda` 拼成 `lamda`）。邊緣圖是 16 位元像素的中央差分梯度再經 `EdgeIndicator`。初始 `phi` 沿用 `OnSelectiontestSetlevelmap`：封閉種子光柵化成 `phi = 0`，`DefineInnerRegionofPhi` 把內部填成 `-rho`，外部為 `+rho`，`rho = 6`。輸出點是 `InterpolateFloatingContour` 的零水平交點，也就是 `On32898` 寫進 `.pts` 的那些點。

`Delta`、`Heaviside`、`G_function` 有一併移植。`G_function` 與 `EdgeIndicator` 是同一個逐像素公式。種子在洪水填充前會畫成 4 連通的像素鏈。原來的 `CalContinuousPts2D` 可能留下對角縫，4 連通填充會從縫漏出去。有限差分的模板沒有改。

`--method improved` 執行 `ImprovedLevelSetMethod_Singled`。`OnSnakeImprovedlevelset` 以 `mu = 0.04`、`lambda = 5`、`nu = 0.5`、`tau = 5`、`beta = 0.5` 呼叫它 30 次。長度項是 `(g + beta * prior^2) * N` 的展開散度，用的是邊緣圖與 shape prior phi 的中央差分。`--shape-prior` 是文字檔：`#` 之後是註解，接著 `width height`，然後每個像素一個值，列優先（x 較快，y 向下）。`SetShapePrior`（`OnMenu32886`）是把前一張切層的最終 phi 複製成這個欄位。`--method central` 仍是預設。`default_nu()` 是對應選單的氣球項係數：central 為 1，improved 為 0.5。命令列與 `segment()` 在沒有指定 `nu` 時都用這個函式，所以 improved 不會沿用 central 的 1。另外指定 `--nu` 或 `Parameters::nu` 則以指定值為準。

原文的演化式把 shape prior 的 x 導數寫進 y 項，載入點陣圖時也對兩張邊緣導數圖都呼叫 `EdgeIndicator_dx`。這裡兩處都使用真正的 y 導數。正規化梯度的散度在邊界上原本沒有初始化，這些樣本設為 0。

和 2011 年流程仍有這些差別：邊緣圖與 shape prior 導數是在 ROI 裁切之後計算，所以 ROI 邊界上的導數是 0；原來的點陣圖路徑是在整張影像上計算。初始 phi 來自種子多邊形，而牙根第一張切層（`OnSelectiontestSetinitiallevel`）是用區域成長結果填內部。零水平交點只在 ROI 內搜尋；`OnSnakeContour` 是把 ROI 的 phi 貼回整張切層，切層其餘部分先填 +6，再在那張圖上搜尋。內部洪水填充的起點是去重後的 4 連通光柵像素的重心；原文對 `CalContinuousPts2D` 的每個點（含重複）取平均，而且沒有強制 4 連通。ROI 會夾在影像範圍內；原文減去邊界後沒有夾取，可能讀到切層外面。

這次沒有移植：前向差分的 `LevelSetMethod`、註記「經證實沒有幫助」的中央差分多載、intensity prior 與 coupled 系列、作者註記失敗的 `LevelSetMethod_IandSprior`、空的 `ImprovedLevelSetMethod_Coupled`、moving fronts、greedy snake、區域成長，以及 DICOM 讀取。

輸入影像是 PGM（`P2` 或 `P5`，8 或 16 位元灰階）。沒有加 `--window` 時，像素值照檔案儲存，不另外縮放。2011 年的程式把 CT 體積存成 `unsigned char`，`GetGrayValue` 先把灰階映到 0-255，level set 看到的是這段 8 位元資料。若要重現那個輸入，16 位元 PGM 應先窗化到 0-255。`--window lo:hi` 把 `lo` 映成 0、`hi` 映成 255，四捨五入成整數，超出範圍則夾住。用 PGM 就不需要第三方影像函式庫，這次也就不必帶 VTK 或 DICOM 讀取器。種子檔是像素座標上的封閉多邊形，一行一個 `x y`，`#` 之後是註解。

```text
cmake -S modern -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Makefile 或 Ninja 產生的執行檔是 `build/lsm-segment`。Visual Studio 產生的是 `build\Release\lsm-segment.exe`。

```text
build/lsm-segment --image slice.pgm --seed seed.txt --output contour.pts
build/lsm-segment --image slice.pgm --seed-circle 40 40 24 --output contour.pts
build/lsm-segment --image slice.pgm --seed-circle 40 40 24 --method improved --shape-prior previous-phi.txt --output contour.pts
```

`--method central` 的預設與該選單相同：`--iterations 30 --mu 0.04 --lambda 5 --nu 1 --tau 5 --rho 6 --margin 10`。`--method improved` 在沒有另外指定時使用 `--nu 0.5` 與 `--beta 0.5`。輪廓座標以 10 位有效數字寫出。`--z` 是每個點的第三個座標，預設 `0`。種子必須是繞著物體的簡單封閉曲線，像素重心就是內部洪水填充的起點，和原來的選單一樣。`--nu` 為正會讓內部收縮，所以種子要從邊界外側開始。shape prior 全部為 0 時，prior 項不會作用。`--window 0:4095` 可以把 16 位元切層收進 2011 年體積使用的 0-255。

`.pts` 是純文字，一行一點，空白分隔：`x y z`。`x`、`y` 是輸入切層上的零水平交點，原點在左上角，`x` 向右，`y` 向下，並已加回 ROI 偏移。`z` 是 `--z`。點沒有排成多邊形，每個相鄰的正負號變化記一次。原來的 `ToothVertices.pts` 也是這種座標清單，沒有三角形。

`modern/tests` 在記憶體裡產生圓盤和橢圓，確認輪廓會從種子收斂到合成邊緣。同一組 30 步用在沒有邊緣的平坦影像時，輪廓會繼續縮小。improved 方法另外在圓盤、橢圓，以及合成的上窄下寬牙根剪影上測試，prior 分別為全 0 與從種子複製的 phi。該步驟的兩次迭代會對上同一套差分格式的獨立計算結果。`modern/tests/reference` 從 2011 年原始碼複製實用版 `LevelSetMethod_CenDiffer` 與 `ImprovedLevelSetMethod_Singled`，只供回歸比較。在固定種子的隨機輸入上走 3 步，central 與這份副本的最大絕對差是 0。improved 在內部像素上，當 y 導數改餵 x 導數（原文那一行的行為）時與副本一致；使用修正後的 y 導數時則不同。副本會把原文沒有初始化的散度邊界清成 0，之後的內部像素才不會讀到那圈邊界。比較的範圍仍是內部像素。測試不使用任何掃描、照片或 DICOM。GitHub Actions 會在 Linux 與 Windows 上編譯並執行這些測試。

## Licence

No licence file is included. Third-party dependencies are not redistributed. The copyright holder has to choose a licence before this repository is made public.
