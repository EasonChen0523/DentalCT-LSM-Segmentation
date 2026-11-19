# Dental CT level-set segmentation (2011 historical source)

Visual Studio 2005 MFC/OpenGL program that reads a directory of CT DICOM slices with VTK 5.6, segments tooth-root contours on those slices with a level-set method, and writes the contour points to a text `.pts` file. The sources are kept so they can be read. They are not a current build, and they are not a clinical product.

No patient data, DICOM files, scans, or photographs are included.

Related journal paper, cited by DOI only: https://doi.org/10.1016/j.compbiomed.2014.02.001

## 繁體中文摘要

這是 2011 年碩士研究中，用來讀取 CT（DICOM）切層、以 level set 擷取牙根輪廓，並把輪廓點寫成 `.pts` 文字檔的歷史原始碼（Visual Studio 2005、MFC、OpenGL、VTK 5.6）。研究流程裡的其他步驟不在這個程式：DICOM 顱骨模型擷取使用商用軟體 Mimics；顱骨模型與口內掃描模型的對位，以及點雲網格化，使用實驗室內部軟體（此儲存庫不描述該軟體的內容）；牙根網格平滑使用商用軟體 Geomagic。本儲存庫沒有病患資料，也不做成臨床使用的主張。原始碼已從 Big5（cp950）轉成 UTF-8 供閱讀，不預期能在現代工具鏈上原樣編譯。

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

## Licence

No licence file is included. Third-party dependencies are not redistributed. The copyright holder has to choose a licence before this repository is made public.
