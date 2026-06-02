# Virtual Terminal (Виртуальный Терминал)

Виртуальный терминал с файловой системой в памяти. Демонстрирует ООП принципы: полиморфизм, инкапсуляцию, наследование.


## Структура проекта

```
.
├── main.cpp (исходный код)
│   ├── struct Entry (базовый класс)
│   ├── struct Directory : Entry (контейнер)
│   ├── struct SingleFile : Entry (однострочный файл)
│   ├── struct MultiFile : Entry (многострочный файл)
│   └── struct Terminal (обработка команд)
└── Makefile (сценарий автоматической сборки)
```

## Компиляция и запуск

```bash
g++ -std=c++11 main.cpp -o terminal
./terminal
```

## Команды

| Команда | Описание | Пример |
|---------|----------|--------|
| `help` | Показать справку | `help` |
| `exit` | Выйти из терминала | `exit` |
| `ls` | Список файлов и папок | `ls` |
| `ls -a` | Список включая скрытые | `ls -a` |
| `cd <dir>` | Сменить директорию | `cd docs` |
| `cat <file>` | Показать содержимое | `cat readme.txt` |
| `touch <file>` | Создать однострочный файл | `touch notes.txt` |
| `touch -m <file>` | Создать многострочный файл | `touch -m log.txt` |
| `mkdir <dir>` | Создать директорию | `mkdir projects` |
| `rm <entry>` | Скрыть файл/папку | `rm old.txt` |
| `restore <entry>` | Восстановить скрытое | `restore old.txt` |
| `mv <old> <new>` | Переименовать | `mv old.txt new.txt` |
| `edit <file>` | Редактировать файл | `edit notes.txt` |


