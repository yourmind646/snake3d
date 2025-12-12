# Snake 3D (OpenGL, C++)

Классическая «змейка», но в 3D-сцене: змейка и еда — это кубики на плоскости, камера смотрит под углом.

## Управление

- Движение: `WASD` или стрелки
- Пауза: `P`
- Рестарт: `R`
- Поворот камеры вокруг поля: `J` / `L`
- Выход: `Esc`

## Сборка и запуск (CMake)

Проект использует **OpenGL + FreeGLUT** (совместимый «старый» OpenGL, чтобы код был максимально простым).

### Manjaro / Arch-based

Зависимости:
```bash
sudo pacman -S --needed cmake gcc make freeglut mesa
```

Сборка:
```bash
cmake -S . -B build
cmake --build build -j
./build/Snake3D
```

### Debian / Ubuntu (Debian-based)

Зависимости:
```bash
sudo apt update
sudo apt install -y build-essential cmake freeglut3-dev mesa-utils
```

Сборка:
```bash
cmake -S . -B build
cmake --build build -j
./build/Snake3D
```

### Windows (MSVC) — вариант с vcpkg

1) Установите **Visual Studio 2022** (Workload: *Desktop development with C++*) и **CMake**.  
2) Установите vcpkg:
```powershell
git clone https://github.com/microsoft/vcpkg
cd vcpkg
.\bootstrap-vcpkg.bat
```
3) Поставьте freeglut:
```powershell
.\vcpkg install freeglut:x64-windows
```
4) Сборка проекта:
```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="C:\path\to\vcpkg\scripts\buildsystems\vcpkg.cmake" -A x64
cmake --build build --config Release
.\build\Release\Snake3D.exe
```

## Структура проекта

- `src/main.cpp` — вся логика игры + отрисовка
- `docs/Implementation.md` — пошаговое объяснение реализации
