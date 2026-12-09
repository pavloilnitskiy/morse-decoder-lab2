# Лабораторна робота №2: Оптимізація декодера азбуки Морзе (C++ / Linux)

**Дисципліна:** Архітектура комп'ютера. Апаратне забезпечення  
**Варіант 8:** Реалізація декодера послідовностей, які закодовано азбукою Морзе  
**Виконав:** студент групи КВ-31, Ільницький П. П.

## Мета роботи
Проаналізувати результати профілювання програми з Лабораторної роботи №1, виконати оптимізацію найповільніших модулів за допомогою директив компілятора (`g++`) із їх окремою компіляцією та лінкуванням, а також порівняти згенерований асемблерний код до та після оптимізації.

## Найповільніші фрагменти коду (за даними `gprof` з ЛР №1)
1. `MorseTree::decodeSymbol` (`src/MorseTree.cpp`) — **44.91%** процесорного часу (2.30 млрд викликів)
2. `MorseDecoder::processToken` (`src/MorseDecoder.cpp`) — **39.83%** процесорного часу (3.38 млрд викликів)

Сумарно на ці два модулі припадає **84.74%** профілюваного часу виконання.

## Окрема компіляція та лінкування

~~~bash
# Базова збірка без оптимізацій (-O0)
g++ -std=c++17 -O0 -Iinclude -c src/MorseTree.cpp -o MorseTree_O0.o
g++ -std=c++17 -O0 -Iinclude -c src/MorseDecoder.cpp -o MorseDecoder_O0.o
g++ -std=c++17 -O0 -Iinclude -c src/DataGenerator.cpp -o DataGenerator.o
g++ -std=c++17 -O0 -Iinclude -c src/main.cpp -o main.o
g++ MorseTree_O0.o MorseDecoder_O0.o DataGenerator.o main.o -o morse_O0

# Крок 1: Оптимізація найповільніших модулів (-O2)
g++ -std=c++17 -O2 -Iinclude -c src/MorseTree.cpp -o MorseTree_O2.o
g++ -std=c++17 -O2 -Iinclude -c src/MorseDecoder.cpp -o MorseDecoder_O2.o
g++ MorseTree_O2.o MorseDecoder_O2.o DataGenerator.o main.o -o morse_O2

# Крок 2: Агресивна оптимізація (-O3 -march=native -funroll-loops)
g++ -std=c++17 -O3 -march=native -funroll-loops -Iinclude -c src/MorseTree.cpp -o MorseTree_O3.o
g++ -std=c++17 -O3 -march=native -funroll-loops -Iinclude -c src/MorseDecoder.cpp -o MorseDecoder_O3.o
g++ MorseTree_O3.o MorseDecoder_O3.o DataGenerator.o main.o -o morse_O3
~~~

## Результати замірів (100 000 рядків × 50 повторів)

| Версія збірки | Час виконання | Зменшення часу відносно `-O0` |
| :--- | :---: | :---: |
| Базова (`-O0`) | 92.71 с | — |
| Оптимізована (`-O2`) | 39.75 с | **-57.13%** (×2.33 швидше) |
| Агресивна (`-O3 -march=native -funroll-loops`) | 39.34 с | **-57.56%** (×2.36 швидше) |

## Аналіз асемблерного коду (`objdump`)

Для отримання лістингу функції `MorseTree::decodeSymbol`:
~~~bash
objdump -d -M intel -C MorseTree_O0.o | awk '/<MorseTree::decodeSymbol/,/^$/' > asm_decodeSymbol_O0.txt
objdump -d -M intel -C MorseTree_O2.o | awk '/<MorseTree::decodeSymbol/,/^$/' > asm_decodeSymbol_O2.txt
~~~

Основні причини прискорення після `-O2`:
* **Повний інлайнінг:** усунено всі 4 інструкції `call` (зокрема виклик `MorseTree::step()` на кожній ітерації циклу).
* **Робота в регістрах:** прибрано стековий фрейм (`push rbp`, `sub rsp`) та постійні звернення до пам'яті стеку — усі змінні циклу тримаються в регістрах (`rax`, `rsi`, `rcx`, `dl`).
* **Безрозгалужувальний вибір:** умовні переходи `je`/`jmp` замінено на інструкцію `cmove`.
* **Компактність коду:** кількість інструкцій функції зменшилась із ~71 до ~29.
