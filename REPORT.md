# Отчет по лабораторной работе №1
## Дисциплина: Объектно-ориентированное программирование
### Тема: Принципы ООП: Инкапсуляция, Наследование, Полиморфизм

---

## 1. Описание предметной области

В качестве предметной области выбрана система **«Каталог и цифровая дистрибуция видеоигр (Game Store)»**.

Система моделирует учет, классификацию и цифровую продажу видеоигр различных типов.
Иерархия состоит из:
1. **Базового абстрактного класса `Game` (Игра)** — определяет общие для любого цифрового товара характеристики: наименование (`title`), компанию-разработчика (`developer`) и базовую стоимость (`basePrice`), а также абстрактный интерфейс взаимодействия.
2. **Дочернего класса `SinglePlayerGame` (Одиночная сюжетная игра)** — расширяет базовую игру характеристиками продолжительности сюжетной кампании в часах (`storyHours`), признаком добавления к заказу сюжетного дополнения (`hasDlc`) и стоимостью этого DLC (`dlcPrice`). Предоставляет функционал добавления/снятия DLC к покупке (`addDlc`, `removeDlc`), расчета итоговой цены (`calculateTotalPrice`) и проверки на длительность прохождения (`isLongStory`).
3. **Дочернего класса `MultiplayerGame` (Сетевая онлайн-игра)** — расширяет базовую игру характеристиками максимальной вместимости сервера/лобби (`maxPlayers`), региона серверов (`serverRegion`) и флагом включения сезонного боевого пропуска (`hasBattlePass`). Предоставляет функционал переключения региона серверов (`switchRegion`), включения боевого пропуска (`toggleBattlePass`) и классификации по масштабу мультиплеера (`isMassiveOnline`).

---

## 2. Схема структуры иерархии классов (UML)

```mermaid
classDiagram
    class Game {
        <<abstract>>
        -string title
        -string developer
        -double basePrice
        +Game(title: string, developer: string, basePrice: double)
        +Game(title: string, developer: string)
        +virtual ~Game() = default
        +getTitle() string
        +setTitle(value: string) void
        +getDeveloper() string
        +setDeveloper(value: string) void
        +getBasePrice() double
        +setBasePrice(value: double) void
        +shortInfo() string
        +isSameDeveloper(other: Game) bool
        +applyDiscount(percent: double) void
        +virtual type() string*
        +virtual description() string*
        +virtual changeProperty() void*
        +virtual feature() string*
        +virtual addDlc(price: double) void
        +virtual removeDlc() void
        +virtual switchRegion() void
        +virtual toggleBattlePass() void
    }

    class SinglePlayerGame {
        -int storyHours
        -bool hasDlc
        -double dlcPrice
        +SinglePlayerGame()
        +SinglePlayerGame(title: string, developer: string)
        +SinglePlayerGame(title: string, developer: string, basePrice: double, storyHours: int, hasDlc: bool, dlcPrice: double)
        +SinglePlayerGame(other: SinglePlayerGame)
        +getStoryHours() int
        +setStoryHours(value: int) void
        +isDlcIncluded() bool
        +setHasDlc(value: bool) void
        +getDlcPrice() double
        +setDlcPrice(value: double) void
        +calculateBundlePrice(dlcDiscountPercent: double) double
        +calculateCompletionDays(hoursPerDay: double, customHours: int) int
        +calculateTotalPrice() double
        +type() string
        +description() string
        +changeProperty() void
        +feature() string
        +addDlc(price: double) void
        +removeDlc() void
    }

    class MultiplayerGame {
        -int maxPlayers
        -string serverRegion
        -bool hasBattlePass
        +MultiplayerGame()
        +MultiplayerGame(title: string, developer: string)
        +MultiplayerGame(title: string, developer: string, basePrice: double, maxPlayers: int, serverRegion: string, hasBattlePass: bool)
        +MultiplayerGame(other: MultiplayerGame)
        +getMaxPlayers() int
        +setMaxPlayers(value: int) void
        +getServerRegion() string
        +setServerRegion(value: string) void
        +isBattlePassIncluded() bool
        +setBattlePass(value: bool) void
        +calculateBulkPrice(copiesCount: int, discountPercent: double) double
        +calculateTeamsCount(teamSize: int) int
        +type() string
        +description() string
        +changeProperty() void
        +feature() string
        +switchRegion() void
        +toggleBattlePass() void
    }

    Game <|-- SinglePlayerGame : Наследование
    Game <|-- MultiplayerGame : Наследование
```

---

## 3. Описание классов, полей, конструкторов и методов

### 3.1. Класс `Game` (Базовый абстрактный)
* **Поля (`private`):**
  * `std::string title` — название игры;
  * `std::string developer` — студия/разработчик;
  * `double basePrice` — базовая цена в каталоге магазина.
* **Конструкторы:**
  * `Game(string title, string developer, double basePrice)` — основной конструктор инициализации;
  * `Game(string title, string developer)` — перегруженный конструктор с установкой цены по умолчанию ($0.0$).
* **Деструктор:**
  * `virtual ~Game() = default;` — виртуальный деструктор для безопасного полиморфного удаления объектов через указатель на базовый класс.
* **Методы инкапсуляции (геттеры/сеттеры с валидацией):**
  * `getTitle()`, `setTitle()` — доступ к имени (проверка на непустую строку);
  * `getDeveloper()`, `setDeveloper()` — доступ к разработчику (проверка на непустую строку);
  * `getBasePrice()`, `setBasePrice()` — доступ к цене (проверка на неотрицательное значение).
* **Собственные методы:**
  * `std::string shortInfo() const` — возвращает краткую строку: название, разработчик и форматированная цена;
  * `bool isSameDeveloper(const Game& other) const` — проверяет совпадение разработчика с другим объектом;
  * `void applyDiscount(double percent)` — применяет скидку к цене (проверка $0 < percent \le 100$).
* **Чисто виртуальные функции (`= 0`):**
  * `virtual std::string type() const = 0;` — возвращает строковый идентификатор конкретного подтипа;
  * `virtual std::string description() const = 0;` — возвращает полное форматированное описание параметров;
  * `virtual void changeProperty() = 0;` — полиморфная модификация ключевого свойства;
  * `virtual std::string feature() const = 0;` — возвращает маркетинговую особенность/плашку товара.
* **Виртуальные заглушки для специфических действий:**
  * `virtual void addDlc(double) {}`, `virtual void removeDlc() {}`, `virtual void switchRegion() {}`, `virtual void toggleBattlePass() {}`.

---

### 3.2. Класс `SinglePlayerGame` (Одиночная сюжетная игра)
* **Поля (`private`):**
  * `int storyHours` — продолжительность основного сюжета в часах;
  * `bool hasDlc` — признак включения сюжетного дополнения в заказ;
  * `double dlcPrice` — стоимость сюжетного дополнения.
* **Конструкторы (4 конструктора):**
  1. `SinglePlayerGame()` — конструктор по умолчанию (делегирует вызов в полный конструктор со стандартными значениями);
  2. `SinglePlayerGame(title, developer)` — частичный конструктор с 2 параметрами;
  3. `SinglePlayerGame(title, developer, basePrice, storyHours, hasDlc, dlcPrice)` — полный конструктор с 6 параметрами;
  4. `SinglePlayerGame(const SinglePlayerGame& other)` — конструктор копирования.
* **Собственные методы (с математическими вычислениями):**
  * `double calculateBundlePrice(double dlcDiscountPercent)` — расчет итоговой стоимости комплекта (игра + DLC) с учетом процентной скидки на DLC;
  * `int calculateCompletionDays(double hoursPerDay, int customHours)` — расчет количества дней на прохождение сюжета при заданной ежедневной игровой сессии (можно передать как часы сюжета из объекта, так и произвольную длительность);
  * `double calculateTotalPrice()` — вычисляет базовую итоговую стоимость покупки с учетом DLC;
  * `void addDlc(double price) override` — включает DLC в покупку, устанавливает его цену и добавляет 10 часов к прохождению;
  * `void removeDlc() override` — исключает DLC из покупки и сбрасывает добавленное время.
* **Перекрытые методы:**
  * `type() const override` — возвращает `"Одиночная сюжетная игра"`;
  * `description() const override` — формирует подробную строку со временем сюжета, статусом DLC и итоговой стоимостью;
  * `changeProperty() override` — переключает наличие DLC в заказе;
  * `feature() const override` — возвращает `"Эпическая сюжетная сага"` или `"Компактная сюжетная игра"`.

---

### 3.3. Класс `MultiplayerGame` (Сетевая онлайн-игра)
* **Поля (`private`):**
  * `int maxPlayers` — максимальное количество игроков на сервере;
  * `std::string serverRegion` — серверный регион игры ("Европа", "Сев. Америка");
  * `bool hasBattlePass` — признак включения сезонного пропуска в покупку.
* **Конструкторы (4 конструктора):**
  1. `MultiplayerGame()` — конструктор по умолчанию (делегирующий);
  2. `MultiplayerGame(title, developer)` — частичный конструктор с 2 параметрами;
  3. `MultiplayerGame(title, developer, basePrice, maxPlayers, serverRegion, hasBattlePass)` — полный конструктор;
  4. `MultiplayerGame(const MultiplayerGame& other)` — конструктор копирования.
* **Собственные методы (с математическими вычислениями):**
  * `double calculateBulkPrice(int copiesCount, double discountPercent)` — расчет стоимости групповой покупки нескольких копий игры (на компанию друзей) с индивидуальной скидкой;
  * `int calculateTeamsCount(int teamSize)` — расчет количества полных сквадов/команд, которые помещаются на сервере при заданном размере команды;
  * `void switchRegion() override` — производит смену региона серверов ("Европа" $\leftrightarrow$ "Сев. Америка");
  * `void toggleBattlePass() override` — инвертирует статус боевого пропуска.
* **Перекрытые методы:**
  * `type() const override` — возвращает `"Сетевая онлайн-игра"`;
  * `description() const override` — формирует строку с числом игроков, сервером и статусом пропуска;
  * `changeProperty() override` — производит смену серверного региона;
  * `feature() const override` — возвращает `"Масштабные онлайн-баталии"` или `"Сессионный кооператив"`.

---

## 4. Особенности реализации и соблюдение требований

1. **Абстрактный класс**: В классе `Game` объявлены чисто виртуальные методы со спецификатором `= 0`, что делает создание прямых экземпляров `Game` невозможным на этапе компиляции.
2. **Инкапсуляция**: Все поля данных классов объявлены в секции `private`. Доступ и модификация производятся исключительно через геттеры и сеттеры с валидацией входных аргументов.
3. **Наследование и конструкторы**: Классы-потомки используют механизм открытого наследования (`public Game`), а также делегирующие конструкторы для удобства инициализации. Реализовано не менее трёх конструкторов для каждого класса.
4. **Полиморфизм и хранение**:
   * В функции `main()` объекты инкапсулируются в `std::unique_ptr<Game>` и помещаются в коллекцию `std::vector<std::unique_ptr<Game>>`.
   * Вызовы виртуальных методов (`type()`, `description()`, `changeProperty()`) осуществляются динамически через указатель на базовый тип.
5. **Использование RTTI (`dynamic_cast`)**:
   * Для вызова специфичных методов наследников (`isLongStory()`, `isDlcIncluded()`), отсутствующих в общем интерфейсе базы, используется безопасное приведение типов времени выполнения `dynamic_cast<const Derived&>(*ptr)`.
   * Конструктор копирования продемонстрирован с использованием ссылки, полученной через `dynamic_cast`.

---

## 5. Выводы о проделанной работе

В ходе выполнения лабораторной работы:
* Были закреплены фундаментальные принципы объектно-ориентированного программирования: инкапсуляция, наследование и полиморфизм.
* Спроектирована масштабируемая иерархия классов для предметной области цифровой дистрибуции видеоигр, которая послужит основой для графического приложения на C# (ЛР 2) и веб-приложения на Java/Spring Boot (ЛР 3).
* Освоена работа с умными указателями `std::unique_ptr` и полиморфными коллекциями в C++, изучены механизмы динамической диспетчеризации (таблицы виртуальных методов `vtable`) и динамического приведения типов `dynamic_cast`.
