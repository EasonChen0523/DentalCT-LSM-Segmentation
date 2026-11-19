# Archive

`LevelSetSegmentation.c.txt` is an earlier, shorter draft of `src/OpenGL/LevelSetSegmentation.cpp`. It is not listed in `OpenGL.vcproj` and is not a build input.

The draft defines `Delta`, `G_function`, `ImageGradientMagnitude` (two overloads), `InitializeLevelSetFunc`, `InitializeLevelSetFunc_test`, and `LevelSetMethod`. Those names all exist in the later `.cpp`. A text comparison of the bodies shows `G_function` identical and `LevelSetMethod` nearly identical; `InitializeLevelSetFunc` differs more. The later file adds the central-difference, intensity-prior, coupled, shape-prior, and moving-front variants.

It is kept so that difference stays visible. It is not the version the Visual Studio project compiles.
