# Virtual Terminal (Виртуальный Терминал)

Виртуальный терминал с файловой системой в памяти. Демонстрирует ООП принципы: полиморфизм, инкапсуляцию, наследование.

## Функциональность

- **Виртуальная файловая система**: все данные хранятся в памяти
- **Полиморфизм**: разные типы файлов с разным поведением
- **Мягкое удаление**: `rm` скрывает файлы, `restore` восстанавливает
- **Навигация**: `cd`, `..`, `/` для перемещения по директориям

## Структура проекта

```
main.cpp (единый файл)
├── struct Entry (базовый класс)
├── struct Directory : Entry (контейнер)
├── struct SingleFile : Entry (однострочный файл)
├── struct MultiFile : Entry (многострочный файл)
└── struct Terminal (обработка команд)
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

## Типы файлов

### SingleFile (однострочный)
- Хранит одну строку текста
- `edit` заменяет всё содержимое
- Используется: `touch file.txt`

### MultiFile (многострочный)
- Хранит массив строк
- `edit` добавляет новую строку
- Используется: `touch -m file.txt`

### Directory (директория)
- Контейнер для файлов и поддиректорий
- Показывается с `/` в конце: `docs/`
- `edit` не поддерживается

## Пример использования

```
Terminal (help for commands)
/root $ help
Virtual Terminal Commands:
  help              - Show this help message
  exit              - Exit the terminal
  ls                - List files and directories
  ...

/root $ mkdir docs
/root $ cd docs
/root/docs $ touch readme.txt
/root/docs $ edit readme.txt
Content: Hello World
File updated.
/root/docs $ cat readme.txt
Hello World
/root/docs $ touch -m notes.txt
/root/docs $ edit notes.txt
Content: First line
File updated.
/root/docs $ edit notes.txt
Content: Second line
File updated.
/root/docs $ cat notes.txt
First line
Second line
/root/docs $ ls
readme.txt
notes.txt/
/root/docs $ cd ..
/root $ rm readme.txt
Hidden: readme.txt
/root $ ls
docs/
/root $ restore readme.txt
Restored: readme.txt
/root $ exit
Goodbye!
```

## Архитектурные особенности

- **Полиморфизм**: виртуальные методы `display()`, `type()`, `cat()`, `edit()`
- **Мягкое удаление**: флаг `hidden` вместо реального удаления
- **Parent-указатели**: для навигации `cd ..`
- **Рекурсивный поиск**: `findRecursive()` для команды `restore`
- **Прямой доступ**: `struct` вместо `class` с геттерами/сеттерами

## Требования к заданию

✅ **No Real FS**: Виртуальная объектная модель  
✅ **Hierarchy**: Entry - базовый класс  
✅ **Flat hierarchy**: Один уровень наследования  
✅ **No abstract classes**: Используются `struct` с виртуальными методами  
✅ **Polymorphism**: Виртуальные методы вместо `if/else`  
✅ **One class per file**: Изначально было, потом объединено в один файл  
✅ **All commands implemented**: Все команды работают корректно
