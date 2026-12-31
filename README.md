# YOEngine

YOEngine is my C++/OpenGL university game-engine project, developed at Bournemouth University in 2021–2022. It demonstrates real-time lighting and shadows, skyboxes, model loading, camera movement, basic collision handling and spatial audio. The public portfolio version preserves the original development history and uses original replacement demo assets.

## Building on Windows

Open `YOEngine.vcxproj` in Visual Studio with Desktop development with C++ installed. Select Win32 (x86), install the v142 toolset and Windows SDK 10.0.19041.0, or retarget to the compatible toolset and SDK installed on your machine.

The original project expects dependency headers under `External Resources/Include` and Win32 import/static libraries under `External Resources/Lib86`. Obtain compatible versions of GLFW, GLEW, GLM, Assimp, SOIL2, OpenAL and libsndfile from their respective upstream projects. See the project file for library filenames. Dependencies and DLLs are intentionally excluded from this repository; place the required runtime DLLs alongside the built executable or on PATH. Run the program with the repository root as its working directory so it can find `res/` and the shader files.

The public demo was visually tested on Windows. The source and replacement assets are here for portfolio review; third-party dependencies remain subject to their own licenses.

## Demo assets

The public demo uses original replacement models, textures, cubemaps and sound effects; the chicken vocal recording is the author's own. The original, non-redistributable demo assets are not included. `tools/generate_demo_assets.py` documents the procedural asset generation; it may overwrite generated assets, so run it only on a separate copy if needed.
