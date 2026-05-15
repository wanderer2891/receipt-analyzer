```A```

From main repo:

cmake -S . -B build ^
More?   -DCMAKE_TOOLCHAIN_FILE=C:/dev/vcpkg/scripts/buildsystems/vcpkg.cmake

cmake --build build --config Release

cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:/dev/vcpkg/scripts/buildsystems/vcpkg.cmake


if exist "C:\dev\vcpkg\installed\x64-windows\share\tessdata\eng.traineddata" (echo EXISTS) else (echo MISSING)

mkdir C:\dev\vcpkg\installed\x64-windows\share\tessdata

curl -L -o C:\dev\vcpkg\installed\x64-windows\share\tessdata\eng.traineddata https://github.com/tesseract-ocr/tessdata_fast/raw/main/eng.traineddata