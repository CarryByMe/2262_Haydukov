# Языки программирования
## Лабораторная работа 12

**Первые шесть заданий требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя скрытыми полями типа с плавающей
точкой:* **length**, **width**, **height**. *Добавьте в класс инициализирующий
конструктор. Найдите размер одного объекта этого класса с
использованием* **sizeof**.

```
class box{
private:
	double length;
	double width;
	double height;
public:
	box(double l, double w, double h):
		length(l), width(w), height(h) {
	}
};
```

```
#include <iostream>
#include "box.hpp"

int main(){
   box a(11, 11, 11);
   std::cout << sizeof(a) << std::endl;
   return 0;
}
```
![](IMGS/1.png)

* sizeof(a) = 24: объект хранит три поля double по 8 байт, 3 × 8 = 24.
* Объект a создается в стеке.

### Задание 2 **(2)**

*Добавьте в класс методы для вычисления объема коробки и
площади поверхности всех граней. Напишите программу, тестирующую
работу методов. Проверьте, изменился ли размер одного объекта этого
класса. Объясните результат*

```
class box{
private:
	double length;
	double width;
	double height;
public:
	box(double l, double w, double h):
		length(l), width(w), height(h) {
	}
	double volume() const {
        	return length * width * height;
    	}

    double surface() const {
       	return 2*(length * width + width * height + length * height);
    }
};
```

```
#include <iostream>
#include "box.hpp"

int main(){
   box a(10, 8, 5);
   std::cout << sizeof(a) << std::endl;
   std::cout  << a.volume() << std::endl;
   std::cout  << a.surface();
}
```
![](IMGS/2.png)

* volume() = 400 (10·8·5), surface() = 340 (2·(10·8 + 8·5 + 10·5)).
* sizeof(a) = 24  код методов хранится один раз в сегменте кода, в объекте лежат только поля, поэтому добавление методов размер не меняет.

### Задание 3 **(2)**

*Создайте два объекта* **x** *и* **y** *класса* **box** *в куче. Напишите
программу, для проверки работы методов, которая будет использовать
оба объекта. Не забывайте, что объекты созданные в куче следует
освобождать.*


```
#include <iostream>
#include "box.hpp"

int main() {
    box* x = new box(10, 8, 5);
    box* y = new box(4, 3, 2);

    std::cout << x->volume() << std::endl;
    std::cout << y->volume() << std::endl;

    std::cout << x->surface() << std::endl;
    std::cout << y->surface() << std::endl;

    delete x;
    delete y;

    return 0;
}
```
![](IMGS/3.png)

* x и y созданы через new в куче, методы вызываются через указатели оператором ->.
* Объемы 400 и 24, площади 340 и 52.
* delete x и delete y освобождают память, без них блоки остались бы утечкой.

### Задание 4 **(2)**

*Добавьте в класс одно статическое поле и метод для вывода
адресов всех четырех полей. Создайте три объекта этого класса в
куче, в статической памяти и на стеке. Выведите адреса полей.
Объясните результат.*
    
```
#include <iostream>

class box {
private:
    double length;
    double width;
    double height;
    static int count;

public:

    box(double l, double w, double h) :
	 length(l), width(w), height(h) {
        count++;
    }

    double volume();
    double surface();
	void addr();


};


int box::count = 0;


double box::volume() {
    return length * width * height;
}

double box::surface() {
    return 2 * (length * width + width * height + length * height);
}

void box::addr(){
	std::cout << this  << " " << this + 1<< std::endl;
	std::cout << &length << std::endl;
	std::cout << &width  << std::endl;
	std::cout << &height << std::endl;
	std::cout << &count << std::endl;

}
```

```
#include <iostream>
#include "box.hpp"
box b(11, 11, 11);
int main() {
    box a(11, 11, 11);
    box* c = new box(11, 11, 11);
   std::cout << sizeof(a) << std::endl;
   a.addr();
   b.addr();
   c->addr();
   delete c;



}
```
![](IMGS/4.png)

* sizeof(a) = 24: статическое поле count в объект не входит, оно существует одно на весь класс.
* addr() печатает адреса length, width, height и count: поля внутри объекта идут с шагом 8 байт, this и this+1 отличаются на 24 (0x18), что совпадает с sizeof.
* Объект на стеке (a), глобальный объект (b) и объект в куче (c) лежат в разных областях памяти, адреса их полей сильно различаются.
* &count одинаков у всех трех объектов: поле общее, хранится в статической памяти рядом с глобальным объектом.
* В Java объекты всегда размещаются в куче, а в C++ область выбирается при объявлении: стек, статическая память или куча.

### Задание 5 **(2)**

*Напишите программу, которая продемонстрирует разницу между
присваиванием* ```x=y``` *и* ```*x=*y```.
```
#include <iostream>

int main() {
    int a = 10, b = 20;
    int *x = &a, *y = &b;

    *x = *y;
    std::cout << a << ", " << b << std::endl;

    a = 10;
    b = 20;

    x = y;
    std::cout << a << ", " << b << std::endl;

    return 0;
}
```
![](IMGS/5.png)

* *x = *y записывает значение по адресу, куда смотрит x: a становится 20, вывод 20, 20. Сами указатели не меняются.
* x = y переписывает сам указатель: x начинает смотреть на b, переменные a и b не тронуты, вывод 10, 20.
* Разница: *x = *y меняет данные в памяти, x = y меняет адрес, хранящийся в указателе.

### Задание 6 **(3)**

*Запишите класс* **rational** *(рациональное число, представленное в
виде дроби).*
```cpp
class rational {
private :
    long long nom;
    unsigned long long denom;
};
```
*Добавьте в класс конструкторы так, чтобы:*

* *по умолчанию дробь инициализировалась как* ```0/1```;
* *работала инициализация* ```rational r = 3;```
* *работала инициализация* ```rational r(-2, 3);```
* *работала инициализация* ```rational t = r;```


```
#include <iostream>

class rational {
private:
    long long nom;
    unsigned long long denom;
public:
    rational(): nom(0), denom(1) {
    }
    rational(long long n): nom(n), denom(1) {
    }
    rational(long long n, unsigned long long d): nom(n), denom(d) {
    }
    rational(const rational &r): nom(r.nom), denom(r.denom) {
    }
    void print() const {
        std::cout << nom << "/" << denom << std::endl;
    }
};

int main() {
    rational a;
    rational r = 3;
    rational b(-2, 3);
    rational t = r;

    a.print();
    r.print();
    b.print();
    t.print();

    return 0;
}
```
![](IMGS/6.png)

* Конструктор по умолчанию дает 0/1, конструктор из long long дает n/1 и обслуживает rational r = 3, конструктор из пары (n, d) обслуживает rational b(-2, 3), конструктор копирования обслуживает rational t = r.
* Вывод: 0/1, 3/1, -2/3, 3/1.
* Конструктор копирования написан явно, хотя компилятор сгенерировал бы такой же сам.

### Задание 7 **(2)**

*Напишите программу на Python в которой будет определяться
класс* **Point** *с двумя полями* **x** *и* **y**. *Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
точки.*

*Напишите программу для проверки работы методов.*

```
class Point:
    count = 0
    def __init__(self, x, y):
        Point.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'P'+str(self.num) + "(" + str(self.x) + "," + str(self.y) + ")"

a = Point(10, 0)
b = Point(-5, 5)
c = Point(0, 10)
print(a, b, c )
print(a.__dict__, a.__class__)
print(Point.__dict__)
print(Point.__class__)
```
![](IMGS/7.png)


* Поля экземпляра лежат в a.__dict__: num, x, y; класс экземпляра __main__.Point.
* В Point.__dict__ лежат атрибуты класса: count и методы __init__, __str__; класс класса это type.

## Задание 8 **(2)**

*Напишите программу на Python в которой будет определяться класс*
**Rectangle** *с двумя полями типа* **Point**. *Точки задают левый верхний
и правый нижний угол прямоугольника. Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
прямоугольника.*

*Напишите программу для проверки работы методов.*

```
class Point:
    count = 0
    def __init__(self, x, y):
        Point.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'P'+str(self.num) + "(" + str(self.x) + "," + str(self.y) + ")"

class Rectangle:
    count = 0
    def __init__(self, x, y):
        Rectangle.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'R'+str(self.num) + "[" + str(self.x) + "," + str(self.y) + "]"

a = Point(0, 10)
b = Point(10, 0)
r = Rectangle(a, b)
print(r)
print(r.__dict__, r.__class__)
```
![](IMGS/8.png)

* Rectangle хранит два поля типа Point: x левый верхний угол, y правый нижний.
* __str__ выводит R1[P1(0,10),P2(10,0)]: точки подставляются через их собственный __str__.
* В r.__dict__ те же точки видны через repr, с адресами: словарь печатает элементы через repr, а не через __str__.

### Задание 9 **(2)**

*Добавьте в класс функцию для вычисления площади
прямоугольника. Функцию следует добавить не в момент
определения класса, а в процессе работы программы.*

*Проверьте работоспособность функции.*

```
class Point:
    count = 0
    def __init__(self, x, y):
        Point.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'P'+str(self.num) + "(" + str(self.x) + "," + str(self.y) + ")"

class Rectangle:
    count = 0
    def __init__(self, x, y):
        Rectangle.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'R'+str(self.num) + "[" + str(self.x) + "," + str(self.y) + "]"

def area(self):
    return abs(self.y.x - self.x.x) * abs(self.x.y - self.y.y)

a = Point(0, 10)
b = Point(10, 0)
r = Rectangle(a, b)
print(r)
print(hasattr(r, 'area'))
Rectangle.area = area
print(hasattr(r, 'area'))
print(r.area())
```
![](IMGS/9.png)

* area определена как обычная функция вне класса, затем присвоена классу во время работы: Rectangle.area = area.
* До присваивания hasattr(r, 'area') = False, после True: метод появился в классе и сразу доступен уже созданному объекту r.
* Так можно, потому что класс в Python это объект с изменяемым __dict__.

### Задание 10 **(2)**

*Добавьте в программу класс* **Segment** *с двумя полями типа*
**Point**. *Точки задают концы отрезка. Класс должен содержать
конструктор, метод* **__str__** *для создания текстового представления
отрезка и метод* **length** *для нахождения длины отрезка.*

*Напишите программу для проверки работы методов.*

*Измените тип ранее созданного объекта класса* **Rectangle** *на* **Segment**.
*Объект должен создаваться с типом* **Rectangle**, *а после изменить тип
на* **Segment**.

*Проверьте работу методов до и после изменения типа.*

```pytho
class Point:
    count = 0
    def __init__(self, x, y):
        Point.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'P'+str(self.num) + "(" + str(self.x) + "," + str(self.y) + ")"

class Rectangle:
    count = 0
    def __init__(self, x, y):
        Rectangle.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'R'+str(self.num) + "[" + str(self.x) + "," + str(self.y) + "]"

class Segment:
    count = 0
    def __init__(self, x, y):
        Segment.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'S'+str(self.num) + "[" + str(self.x) + "," + str(self.y) + "]"
    def length(self):
        return ((self.y.x - self.x.x)**2 + (self.y.y - self.x.y)**2)**0.5

a = Point(0, 0)
b = Point(3, 4)
r = Rectangle(a, b)
print(r, r.__class__)
print(hasattr(r, 'length'))
r.__class__ = Segment
print(r, r.__class__)
print(r.length())
```
![](IMGS/10.png)

* Segment хранит два поля типа Point как концы отрезка, length() считает расстояние между ними: для (0,0) и (3,4) это 5.0.
* r создан как Rectangle: выводится R1[P1(0,0),P2(3,4)], hasattr(r, 'length') = False.
* r.__class__ = Segment меняет класс уже созданного объекта: поля остаются на месте, __str__теперь берется из Segment (S1[...]), length() работает.
* Конструктор при смене не вызывается: num остается 1, Segment.count не увеличивается.

## Дополнительные задания

### Задание 1 **(20)**

*Напишите на языке С++ класс* **matrix** *для работы с матрицами квадратного вида. Напишите методы для нахождения
определителя матрицы, для сложения и умножения матриц, для умножения матрицы на число.*
