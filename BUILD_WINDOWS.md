# Сборка lolfree.client для Windows

## 1. Установите необходимые программы

- [Visual Studio 2022 Community](https://visualstudio.microsoft.com/downloads/). При установке выберите:
  - «Разработка Классического кода для Windows (C++)» — Desktop development with C++;
  - «Инструменты CMake для Windows» — C++ CMake tools for Windows;
  - Windows 10/11 SDK.
- [Python 3](https://www.python.org/downloads/) — включите Add Python to PATH.
- [Rust](https://rustup.rs/) — установите через rustup.
- [Git](https://git-scm.com/downloads).

Проверьте в терминале:

```bat
python --version
rustc --version
cargo --version
git --version
```

## 2. Получите исходники вместе с библиотеками

```bat
git clone --recursive https://github.com/<владелец>/<репозиторий>.git
cd <репозиторий>
```

Если репозиторий уже клонирован без подпроектов, выполните:

```bat
git submodule update --init --recursive
```

## 3. Соберите клиент и portable-архив

Откройте **Developer PowerShell for Visual Studio 2022** в папке с исходниками и выполните:

```bat
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DPREFER_BUNDLED_LIBS=ON -DAUTOUPDATE=OFF -DINFORM_UPDATE=OFF -DVULKAN=OFF
cmake --build build --config Release --target package_default
```

Готовый ZIP появится в папке `build` с именем примерно `LolfreeClient-20.4-win64.zip`.

Распакуйте архив и запустите `lolfree.client.exe`. Не копируйте только EXE: рядом должны остаться папка `data` и DLL-библиотеки.

## Если нужен только EXE

```bat
cmake --build build --config Release --target game-client
```

Файл будет находится в `build/Release/lolfree.client.exe`. Для полноценного запуска используйте portable-архив из предыдущего шага, так как в нём уже собраны все ресурсы и зависимости.

Официальное автообновление DDNet в этой сборке отключено.
