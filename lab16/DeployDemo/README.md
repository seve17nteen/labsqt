# Лабораторная работа №16. CMake и развёртывание

## Цель

Собрать Qt-приложение через CMake в режиме Release и подготовить переносимый комплект с библиотеками и плагинами.

## Описание

**DeployDemo** показывает версию Qt, пути плагинов, доступные драйверы SQL и поддержку TLS. Проверка выполняет запрос SQLite в памяти и считывает значок и текст из ресурсов. Диалог «О программе» собран из `aboutdialog.ui`.

## Сборка и развёртывание на Windows

Открыть `CMakeLists.txt` в Qt Creator и выбрать комплект Qt 6.12.0 MinGW 64-bit. Для запуска из PowerShell из каталога проекта задать пути своего комплекта:

```powershell
$env:PATH = 'C:\Qt\6.12.0\mingw_64\bin;C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;' + $env:PATH
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:/Qt/6.12.0/mingw_64
cmake --build build-release
.\scripts\deploy-windows.ps1 -Executable .\build-release\DeployDemo.exe -Destination .\dist\windows
.\dist\windows\DeployDemo.exe
```

Сценарий вызывает `windeployqt` для Release и включает плагины платформы, SQLite, SVG и TLS, а также среду исполнения компилятора.

## Сборка и развёртывание на Linux

Использовать Qt 6.5 или новее в окружении Linux и добавить инструменты соответствующего комплекта в `PATH`. Для AppImage нужны `linuxdeploy` и `linuxdeploy-plugin-qt`. [Репозиторий linuxdeploy](https://github.com/linuxdeploy/linuxdeploy) · [Qt-плагин linuxdeploy](https://github.com/linuxdeploy/linuxdeploy-plugin-qt)

```sh
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
sh scripts/deploy-linux.sh build-release/DeployDemo
```

Сценарий формирует AppDir и AppImage в `dist`. Для проверки запустить AppImage в отдельной среде и открыть «Проверить окружение».

## Проверка

На Windows собрана Release-версия и проверен экземпляр из папки дистрибутива с системным `PATH` без каталогов Qt и MinGW. SQLite вернула две строки пробной таблицы, TLS определён, значок и текст найдены. Отдельная установка Windows для проверки не использовалась.

[![Проверка Windows-дистрибутива](screenshots/windows.png)](screenshots/windows.png)

*Рисунок 1. Диагностика из переносимой Windows-папки.*

На Ubuntu 24.04 с Qt 6.8.3 проверены сборка Release и запуск DeployDemo. Запрос SQLite вернул две строки, поддержка TLS определена, значок и текст прочитаны из ресурсов. В той же среде собран сквозной проект SleepTracker.

[![Диагностика DeployDemo на Ubuntu](screenshots/linux.png)](screenshots/linux.png)

*Рисунок 2. Проверка Linux-сборки в GitHub Actions.*

Из той же сборки подготовлен `DeployDemo-Linux-x86_64.AppImage`. Его успешно запустили после отключения установленного комплекта Qt со сброшенными путями библиотек и плагинов. На снимке видно, что программа нашла SQLite и ресурсы внутри распакованного AppImage.

[![Диагностика из переносимого AppImage](screenshots/linux-appimage.png)](screenshots/linux-appimage.png)

*Рисунок 3. Проверка самодостаточного пакета на Ubuntu.*

### Проверка AppImage в WSL

В Ubuntu 26.04.1 LTS под WSL первоначальный запуск остановился из-за отсутствия `libOpenGL.so.0`. Установил пакет `libopengl0` версии `1.7.0-3` и повторил запуск через WSLg с платформенным плагином XCB. [Пакет Ubuntu](https://packages.ubuntu.com/resolute/libopengl0)

```sh
sudo apt install libopengl0
cd /mnt/c/labsqt/lab16/DeployDemo/dist/linux
APPIMAGE_EXTRACT_AND_RUN=1 QT_QPA_PLATFORM=xcb \
  ./DeployDemo-Linux-x86_64.AppImage --screenshot wsl.png
```

Проверка завершилась с кодом 0. Пробный запрос SQLite вернул две строки, поддержка TLS определилась, встроенный значок и текст загрузились.

[![Диагностика AppImage в Ubuntu под WSL](screenshots/wsl.png)](screenshots/wsl.png)

*Рисунок 4. Диагностика AppImage в WSL после установки OpenGL.*

[Сборка Linux и артефакт AppImage](https://github.com/seve17nteen/labsqt/actions/runs/48663474963)

## Контрольные вопросы

1. **Как подготовить командную строку?** Добавить пути Qt, компилятора, CMake и Ninja в `PATH`, затем проверить версии команд.
2. **Почему новая консоль не видит инструменты?** Изменение `PATH` в текущем процессе наследуется его дочерними процессами, отдельное окно получает окружение заново.
3. **Как заменить qmake на CMake?** Описать цель, исходники, формы, ресурсы, модули и режимы сборки в `CMakeLists.txt`.
4. **Как подключить модуль Qt?** Указать его в `find_package(Qt6 ... COMPONENTS ...)` и добавить цель `Qt6::Имя` в `target_link_libraries()`.
5. **Как встроить файлы?** Добавить их в `.qrc` и обработать через `qt_add_resources()`.
6. **Как проверить ресурсы?** Запустить приложение из другой папки и открыть файлы по путям `:/...`.
7. **Как собрать Release?** Сконфигурировать отдельный каталог с `-DCMAKE_BUILD_TYPE=Release` для Ninja, затем вызвать `cmake --build`.
8. **Что делать при несовпадении генератора?** Сконфигурировать новый пустой каталог сборки с нужным генератором.
9. **Как подготовить Windows-пакет?** Запустить `windeployqt` для Release-файла и проверить наличие платформенного и профильных плагинов.
10. **Почему копирования EXE и нескольких DLL мало?** Qt загружает платформенные, SQL и TLS-плагины во время выполнения, а приложение зависит от runtime компилятора.
11. **Как найти отсутствующий компонент?** Проверить отчёт и при необходимости запустить с `QT_DEBUG_PLUGINS=1`.
12. **Как сделать пакет для Linux?** Собрать Release в совместимой среде и использовать `linuxdeploy` с Qt-плагином для AppDir или AppImage.
13. **Чем отличается линковка?** При статической линковке часть кода библиотек входит в исполняемый файл. При динамической загрузчик открывает отдельные библиотеки во время запуска.
14. **Как проверить пакет?** Запустить его в отдельном окружении и проверить виджеты, ресурсы, SQLite и TLS. Путь поиска плагинов должен указывать на пакет.

## Вывод

CMake собирает учебное окно и ресурсы. Проверка Windows-пакета прошла с библиотеками из его каталога.
