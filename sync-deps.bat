@echo off
:: Grab the stuff that I need

echo "[STATUS]: Creating directories..."
mkdir deps
mkdir lib

echo "[STATUS]: Pulling dependencies..."
cd deps

echo "[STATUS]: ...Imgui"
git clone https://github.com/ocornut/imgui.git
git reset --hard 149587b85b511feda41fad8393dc87906355b006

echo "[STATUS]: ...OpenUSD"
git clone https://github.com/PixarAnimationStudios/OpenUSD.git
git reset --hard 363a7c8da8d1937072a5f0989e91faf72eb1fa76

echo "[STATUS]: ...GLFW"
git clone https://github.com/glfw/glfw.git
git reset --hard 8e15281d34a8b9ee9271ccce38177a3d812456f8

echo "[STATUS]: Compiling dependencies..."

echo "[STATUS]: ...GLFW"
cmake -S glfw -B glfw\build -G "Ninja"
cmake --build glfw\build

cd ..
echo [STATUS]: Installing files
mkdir lib\glfw
copy .\deps\glfw\build\src\glfw3.lib .\lib\glfw\

echo [STATUS]: Done!!!
