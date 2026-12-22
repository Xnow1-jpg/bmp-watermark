# BMP Watermark

![C++ CI](https://github.com/Xnow1-jpg/bmp-watermark/actions/workflows/ci.yml/badge.svg?branch=main)

Командный проект по ИСРПО. Консольная программа на C++ для наложения водяного знака на BMP-изображение.

## Возможности

- Чтение и сохранение 24-битных BMP без сжатия.
- Наложение водяного знака в правом нижнем углу.
- Смешивание цветов с прозрачностью 50%.
- Обработка ошибок формата файла и размеров изображений.

## Требования

- Компилятор с поддержкой C++17.
- CMake 3.16 или новее.
- Git.

## Сборка

```bash
git clone https://github.com/Xnow1-jpg/bmp-watermark.git
cd bmp-watermark
cmake -S . -B build
cmake --build build
```

## Использование

```bash
./build/watermark original.bmp watermark.bmp result.bmp
```

Аргументы программы:

- `original.bmp` — исходное изображение;
- `watermark.bmp` — изображение водяного знака;
- `result.bmp` — выходное изображение.

Водяной знак не должен быть больше исходного изображения.

## Принцип работы

Класс BMPImage считывает заголовки BMP-файла и сохраняет пиксели в векторе. При чтении и записи учитываются порядок цветов BGR, обратный порядок строк и padding.

Функция applyWatermark размещает водяной знак в правом нижнем углу. Значения цветовых компонентов соответствующих пикселей усредняются.

## Структура проекта

- `src/` — исходный код программы.
- `tests/` — автоматические тесты.
- `examples/` — тестовые BMP-изображения.
- `.github/workflows/` — конфигурация GitHub Actions.
- `CMakeLists.txt` — конфигурация сборки.

## Тестирование

Для запуска автоматических тестов:

```bash
cmake --build build
cd build
ctest --output-on-failure
```

Реализованы три теста:

| Тест | Назначение |
|---|---|
| BMPTest | Проверка загрузки и сохранения BMP |
| WatermarkTest | Проверка наложения и допустимых размеров |
| MissingArgumentsTest | Проверка запуска без аргументов |

Тесты автоматически запускаются через GitHub Actions.

## Пример запуска

```bash
./build/watermark examples/original.bmp examples/watermark.bmp result.bmp
```

Тестовые изображения:

- [Исходное изображение](examples/original.bmp)
- [Водяной знак](examples/watermark.bmp)
- [Ожидаемый результат](examples/expected.bmp)

## Демонстрация работы

Пример наложения водяного знака на изображение размером 801×451 пиксель.

- [Исходное изображение](examples/demo/demo-original.bmp)
- [Водяной знак](examples/demo/demo-watermark.bmp)
- [Результат наложения](examples/demo/result.bmp)

## Участники

- Артём Дедков
- Максим Еланский