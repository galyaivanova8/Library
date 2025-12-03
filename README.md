Описание:
Този проект представлява малка библиотечна система, реализирана на C++,
която демонстрира използването на обектно-ориентирано програмиране,
валидации, константни методи, статични членове, Rule of 5 и работа с
векторни колекции.




Компилация:
g++ -std=gnu++17 -Wall -Wextra -O2 -o library main.cpp




Описание на класовете:

Author:
Съдържа име и година на раждане.
Валидация: 1850–2025.

Book:
Съдържа заглавие, автор, година, цена, ISBN.
Статичен член totalBooks.
Rule of 5 (= default).

Member:
Информация за читател: име, ID, година на регистрация

Checkout:
Представя "взимане на книга".
Съдържа: ISBN, memberId, начална и крайна дата, статус (returned).
Валидация: dueDate >= startDate.

Library:
Управлява книги, читатели и checkout-и.




Методи:
- addBook
- addMember
- checkoutBook
- returnBook
- findByAuthor
- isBookAvailable


Примерен изход:

```
Library: books=2, members=1, active checkouts=0
Checkout created.
Available ISBN-001? false
Available ISBN-001? true
"Pod igoto" by Ivan Vazov (1850), 1894, 25.500000 лв., ISBN=ISBN-001
"Nema zemya" by Ivan Vazov (1850), 1900, 18.900000 лв., ISBN=ISBN-002
Total books created: 2
```



Автор:
Име:Галя Иванова Курсов номер:22408 Дата:03.12.25г.
