<div align="center">

# ZiMatLib

**Header-only библиотека на C++17 для создания и обработки матриц.**

[![C++](https://img.shields.io/badge/C%2B%2B-17-2563EB.svg)](https://en.cppreference.com/w/cpp/17)
[![Stars](https://img.shields.io/github/stars/zeroqxq/ZiMatLib?style=flat&color=2563EB)](https://github.com/zeroqxq/ZiMatLib/stargazers)
[![License](https://img.shields.io/github/license/zeroqxq/ZiMatLib?color=2E8B57)](LICENSE)
[![Version](https://img.shields.io/github/v/release/zeroqxq/ZiMatLib?label=version&color=2563EB)](https://github.com/zeroqxq/ZiMatLib/releases/latest)
[![Release Date](https://img.shields.io/github/release-date/zeroqxq/ZiMatLib?label=release%20date&display_date=published_at&color=2563EB)](https://github.com/zeroqxq/ZiMatLib/releases/latest)
[![Contributors](https://img.shields.io/github/contributors/zeroqxq/ZiMatLib?label=Contributors&color=2563EB)](https://github.com/zeroqxq/ZiMatLib/graphs/contributors)
<br>
[![Repo size](https://img.shields.io/github/repo-size/zeroqxq/ZiMatLib?color=2563EB)](https://github.com/zeroqxq/ZiMatLib)
[![Issues](https://img.shields.io/github/issues/zeroqxq/ZiMatLib?color=2563EB)](https://github.com/zeroqxq/ZiMatLib/issues)
[![Latest commit · main](https://img.shields.io/github/last-commit/zeroqxq/ZiMatLib?label=Latest%20commit%20%C2%B7%20main&color=2E8B57)](https://github.com/zeroqxq/ZiMatLib/commits/main)
[![Latest commit · development](https://img.shields.io/github/last-commit/zeroqxq/ZiMatLib/development?label=Latest%20commit%20%C2%B7%20development&color=2E8B57)](https://github.com/zeroqxq/ZiMatLib/commits/development)


</div>


Шаблон `zimat::matrix<T>` хранит элементы по строкам в `std::vector<T>`. Матрицу можно создать по размерам, из списка строк или с помощью `zeros`, `ones`, `identity` и `diagonal`.

## Возможности версии 0.4.0

- Индексация с заданной базы, проверка размеров и границ, изменение размера с сохранением общей части матрицы.
- Сложение, вычитание, унарный минус, матричное умножение и операции на месте (`+=`, `-=`, `*=`, `/=`).
- Умножение на скаляр с обеих сторон и деление на скаляр. Например, `matrix<int> / double` даёт `matrix<double>`.
- Транспонирование, перестановка строк и столбцов, проверка симметричности и других свойств.
- Сумма, минимум, максимум, подсчёт совпадений, след матрицы и определитель до третьего порядка.

При переполнении знаковых целых арифметические операторы, `sum()` и `trace()` выбрасывают `std::overflow_error`. В [`det()`](docs/documentation.md#определитель) переполнение знаковых целых может привести к неопределённому поведению.

## Требования и подключение

Нужен компилятор с поддержкой C++17. Добавьте каталог `include` в пути поиска заголовков и подключите библиотеку.

```cpp
#include <zimat/zimat.hpp>
```

При использовании CMake подключите репозиторий как поддиректорию:

```cmake
add_subdirectory(path/to/ZiMatLib)
target_compile_features(my_app PRIVATE cxx_std_17)
target_link_libraries(my_app PRIVATE zimat)
```

Цель `zimat` типа `INTERFACE` передаёт путь к заголовкам. Отдельная сборка библиотеки не требуется.

## Быстрый пример

```cpp
#include <zimat/zimat.hpp>
#include <iostream>

int main() {
    zimat::matrix<int> a{{1, 2}, {3, 4}};
    auto half = a / 2.0;
    auto doubled = 2 * a;

    std::cout << half(2, 1) << '\n';    // 1.5
    std::cout << doubled(2, 2) << '\n'; // 8
    std::cout << a.trace() << '\n';     // 5
    std::cout << a.count(3) << '\n';    // 1
}
```

По умолчанию индексация начинается с `1`. Чтобы начать с `0`, передайте `0` третьим аргументом конструктора: `zimat::matrix<int> a(2, 2, 0);`.

## Сборка примера

```bash
cmake -S . -B build
cmake --build build
```

## Документация

[Справочник API](docs/documentation.md) описывает методы, исключения, ограничения и замену устаревших вызовов.

## Лицензия

Проект распространяется по лицензии, указанной в файле [LICENSE](LICENSE).
