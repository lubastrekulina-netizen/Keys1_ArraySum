#include <iostream>
#include <string>
#include <vector>
#include <memory>

// ============================================================
// Базовый класс
// ============================================================
class Shape {
protected:
    std::string name;

public:
    Shape(const std::string& n) : name(n) {
        std::cout << "[Shape] Конструктор: " << name << "\n";
    }

    // Обычный (не виртуальный) метод — демонстрация статического связывания
    void showType() const {
        std::cout << "[Shape::showType] Это геометрическая фигура: " << name << "\n";
    }

    // Виртуальный метод — демонстрация динамического полиморфизма
    virtual double area() const {
        std::cout << "[Shape::area] Площадь не определена для базовой фигуры\n";
        return 0.0;
    }

    // Чисто виртуальный метод (делает класс абстрактным)
    virtual void describe() const = 0;

    // Виртуальный деструктор — обязателен при полиморфном удалении
    virtual ~Shape() {
        std::cout << "[Shape] Деструктор: " << name << "\n";
    }
};

// ============================================================
// Производный класс: Круг
// ============================================================
class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r) : Shape("Circle"), radius(r) {
        std::cout << "[Circle] Конструктор, r = " << radius << "\n";
    }

    // Переопределение (override) виртуального метода
    double area() const override {
        std::cout << "[Circle::area] ";
        return 3.14159265358979 * radius * radius;
    }

    // Реализация чисто виртуального метода
    void describe() const override {
        std::cout << "[Circle::describe] Круг с радиусом " << radius << "\n";
    }

    // Собственный метод производного класса
    void scale(double factor) {
        radius *= factor;
        std::cout << "[Circle::scale] Радиус увеличен до " << radius << "\n";
    }

    // Перекрытие невиртуального метода (демонстрация hiding)
    void showType() const {
        std::cout << "[Circle::showType] Это круг (перекрыт метод базового класса)\n";
    }

    ~Circle() override {
        std::cout << "[Circle] Деструктор\n";
    }
};

// ============================================================
// Производный класс: Прямоугольник
// ============================================================
class Rectangle : public Shape {
private:
    double w, h;

public:
    Rectangle(double width, double height) : Shape("Rectangle"), w(width), h(height) {
        std::cout << "[Rectangle] Конструктор " << w << "x" << h << "\n";
    }

    double area() const override {
        std::cout << "[Rectangle::area] ";
        return w * h;
    }

    void describe() const override {
        std::cout << "[Rectangle::describe] Прямоугольник " << w << " x " << h << "\n";
    }

    ~Rectangle() override {
        std::cout << "[Rectangle] Деструктор\n";
    }
};

// ============================================================
// main
// ============================================================
int main() {
    setlocale(LC_ALL, "Russian");


    std::cout << "========== 1. Прямые объекты ==========\n";
    {
        Circle c(2.0);
        Rectangle r(3.0, 4.0);

        c.describe();
        std::cout << "Площадь круга: " << c.area() << "\n";

        r.describe();
        std::cout << "Площадь прямоугольника: " << r.area() << "\n";

        std::cout << "\n--- Статическое связывание (невиртуальный метод) ---\n";
        c.showType();          // вызовется Circle::showType (hiding)
        r.showType();          // вызовется Shape::showType (у Rectangle нет своего)
    }

    std::cout << "\n========== 2. Полиморфизм через указатель базового класса ==========\n";
    {
        std::vector<std::unique_ptr<Shape>> shapes;
        shapes.push_back(std::make_unique<Circle>(1.5));
        shapes.push_back(std::make_unique<Rectangle>(2.0, 5.0));

        for (const auto& s : shapes) {
            s->describe();                                // динамическое связывание
            std::cout << "Площадь: " << s->area() << "\n";
            s->showType();                                // невиртуальный — вызов Shape::showType
            std::cout << "---\n";
        }
    }

    std::cout << "\n========== 3. Вызов методов базового класса из производного ==========\n";
    {
        Circle c(1.0);
        // Явный вызов метода базового класса
        const Shape& base = c;
        base.showType();   // Shape::showType (невиртуальный)
        base.area();       // Circle::area (виртуальный, динамическое связывание)
    }

    std::cout << "\n========== Программа завершена ==========\n";
    return 0;
}
