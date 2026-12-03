/**
 * @file Polygon.h
 * @brief Классы многоугольников и функции для работы с ними.
 */
#include <cstddef>
#include <iostream>
#include <type_traits>

extern std::size_t count; ///< Общий счётчик многоугольников.

/**
 * @class Polygon
 * @brief Многоугольник с фиксированным числом вершин.
 * @tparam T Арифметический тип координат.
 * @tparam Vertices Число вершин, не меньше трёх.
 */
template <typename T, std::size_t Vertices>
class Polygon {
    static_assert(Vertices >= 3, "Нужно хотя бы три вершины");
    static_assert(std::is_arithmetic<T>::value, "Координаты должны иметь числовой тип");

    public:
        /**
         * @brief Координаты одной вершины.
         */
        struct Point {
            T x; ///< Координата X.
            T y; ///< Координата Y.
        };

    private:
        Point points[Vertices]{}; ///< Вершины многоугольника.
        static std::size_t totalPolygonsDefined; ///< Число фигур этого типа.

    public:
        /**
         * @brief Создаёт многоугольник из заданных вершин.
         * @param vertices Массив из Vertices точек в порядке обхода.
         */
        Polygon(const Point (&vertices)[Vertices]) {
            ++totalPolygonsDefined;
            ++count;
            for (std::size_t i = 0; i < Vertices; ++i) {
                points[i] = vertices[i];
            }
        }

        /**
         * @brief Возвращает вершину по индексу.
         * @param index Индекс вершины, начиная с нуля.
         * @return Копия вершины с указанным индексом.
         */
        Point getPoint(std::size_t index) const {
            return points[index];
        }

        /**
         * @brief Возвращает значение счётчика для этого типа.
         * @return Число фигур, учтённых счётчиком.
         */
        static std::size_t getTotalPolygonsDefined() {
            return totalPolygonsDefined;
        }

        template <typename U, std::size_t N>
        friend void translate(Polygon<U, N>& polygon, U dx, U dy);
        
        template <typename U, std::size_t N>
        friend std::istream& operator>>(std::istream& in, Polygon<U, N>& polygon);

        /**
         * @brief Создаёт фигуру с нулевыми координатами.
         */
        Polygon() {
            ++totalPolygonsDefined;
            ++count;
        }
};

template <typename T, std::size_t Vertices>
std::size_t Polygon<T, Vertices>::totalPolygonsDefined = 0;

template <typename T, std::size_t Vertices>
/**
 * @brief Выводит координаты вершин в консоль.
 * @tparam T Тип координат.
 * @tparam Vertices Число вершин.
 * @param polygon Многоугольник для вывода.
 */
void printPolygon(const Polygon<T, Vertices>& polygon) {
    for (std::size_t i = 0; i < Vertices; ++i) {
        auto point = polygon.getPoint(i);
        std::cout << '(' << point.x << ", " << point.y << ")\n";
    }
}

template <typename T, std::size_t Vertices>
/**
 * @brief Сдвигает все вершины многоугольника.
 * @tparam T Тип координат.
 * @tparam Vertices Число вершин.
 * @param polygon Многоугольник, который нужно сдвинуть.
 * @param dx Сдвиг вдоль оси X.
 * @param dy Сдвиг вдоль оси Y.
 */
void translate(Polygon<T, Vertices>& polygon, T dx, T dy) {
    for (std::size_t i = 0; i < Vertices; ++i) {
        polygon.points[i].x += dx;
        polygon.points[i].y += dy;
    }

}

/**
 * @brief Координаты центроида вершин.
 */
struct Centroid {
    double x; ///< Координата X.
    double y; ///< Координата Y.
};
template <typename T, std::size_t Vertices>
/**
 * @brief Вычисляет центроид вершин многоугольника.
 * @details Отдельно усредняет координаты X и Y всех вершин.
 * @tparam T Тип координат.
 * @tparam Vertices Число вершин.
 * @param polygon Многоугольник для расчёта.
 * @return Средние координаты вершин.
 */
Centroid calculateCentroid(const Polygon<T, Vertices>& polygon) {
    double sumX = 0;
    double sumY = 0;

    for (std::size_t i = 0; i < Vertices; ++i) {
        auto point = polygon.getPoint(i);
        sumX += point.x;
        sumY += point.y;
    }

    return {sumX / Vertices, sumY / Vertices};
}

template <>
/**
 * @class Polygon<double, 4>
 * @brief Полная специализация для четырёхугольника с координатами double.
 * @details Вычисляет площадь и проверяет строгую выпуклость.
 */
class Polygon<double, 4> {
    public:
        /**
         * @brief Координаты одной вершины.
         */
        struct Point {
            double x; ///< Координата X.
            double y; ///< Координата Y.
        };

    private:
        Point points[4]{}; ///< Вершины четырёхугольника.
        static std::size_t totalPolygonsDefined; ///< Число фигур этого типа.

    public:
        /**
         * @brief Создаёт четырёхугольник из заданных вершин.
         * @param vertices Массив из четырёх точек в порядке обхода.
         */
        Polygon(const Point (&vertices)[4]) {
            for (std::size_t i = 0; i < 4; ++i) {
                points[i] = vertices[i];
            }

            ++totalPolygonsDefined;
            ++count;
        }

        /**
         * @brief Возвращает вершину по индексу.
         * @param index Индекс вершины, начиная с нуля.
         * @return Копия вершины с указанным индексом.
         */
        Point getPoint(std::size_t index) const {
            return points[index];
        }

        /**
         * @brief Возвращает значение счётчика для этого типа.
         * @return Число фигур, учтённых счётчиком.
         */
        static std::size_t getTotalPolygonsDefined() {
            return totalPolygonsDefined;
        }

        template <typename U, std::size_t N>
        friend void translate(Polygon<U, N>& polygon, U dx, U dy);

        template <typename U, std::size_t N>
        friend std::istream& operator>>(std::istream& in, Polygon<U, N>& polygon);

        /**
         * @brief Создаёт фигуру с нулевыми координатами.
         */
        Polygon() {
            ++totalPolygonsDefined;
            ++count;
        }

        /**
         * @brief Вычисляет площадь по развёрнутой формуле Гаусса.
         * @return Площадь четырёхугольника.
         */
        double area() const {
            double sum =
                (points[0].x * points[1].y - points[1].x * points[0].y) +
                (points[1].x * points[2].y - points[2].x * points[1].y) +
                (points[2].x * points[3].y - points[3].x * points[2].y) +
                (points[3].x * points[0].y - points[0].x * points[3].y);

            if (sum < 0) {
                sum = -sum;
            }

            return sum / 2;
        }

        /**
         * @brief Проверяет одинаковый знак четырёх поворотов при обходе вершин.
         * @return true, если четырёхугольник строго выпуклый, иначе false.
         */
        bool isConvex() const {
        int positive = 0;
        int negative = 0;

        for (std::size_t i = 0; i < 4; ++i) {
            Point a = points[i];
            Point b = points[(i + 1) % 4];
            Point c = points[(i + 2) % 4];

            double turn = (b.x - a.x) * (c.y - b.y)
                        - (b.y - a.y) * (c.x - b.x);

            if (turn > 0) {
                ++positive;
            } else if (turn < 0) {
                ++negative;
            }
        }

        return positive == 4 || negative == 4;
    }
};
template <>
/**
 * @brief Выводит вершины, площадь и результат проверки выпуклости.
 * @param polygon Четырёхугольник для вывода.
 */
inline void printPolygon<double, 4>(const Polygon<double, 4>& polygon) {
    std::cout << "Вершины четырёхугольника:\n";

    for (std::size_t i = 0; i < 4; ++i) {
        auto point = polygon.getPoint(i);
        std::cout << '(' << point.x << ", " << point.y << ")\n";
    }

    std::cout << "Площадь: " << polygon.area() << '\n';
    std::cout << "Четырехугольник выпуклый? " << (polygon.isConvex() ? "да" : "нет") << '\n';
}

template <typename T, std::size_t Vertices>
/**
 * @brief Выводит подпись и координаты вершин в заданный поток.
 * @tparam T Тип координат.
 * @tparam Vertices Число вершин.
 * @param out Поток вывода.
 * @param polygon Многоугольник для вывода.
 * @return Тот же поток вывода.
 */
std::ostream& operator<<(std::ostream& out, const Polygon<T, Vertices>& polygon) {
    out << "Вершины многоугольника:\n";
    for (std::size_t i = 0; i < Vertices; ++i) {
        auto point = polygon.getPoint(i);
        out << '(' << point.x << ", " << point.y << ")\n";
    }
    out << "\n";
    return out;
}

template <typename T, std::size_t Vertices>
/**
 * @brief Считывает пары координат из заданного потока.
 * @details Заменяет вершины после успешного чтения всех пар.
 * @tparam T Тип координат.
 * @tparam Vertices Число вершин.
 * @param in Поток ввода.
 * @param polygon Многоугольник, который нужно заполнить.
 * @return Тот же поток ввода.
 */
std::istream& operator>>(std::istream& in, Polygon<T, Vertices>& polygon) {
    typename Polygon<T, Vertices>::Point newPoints[Vertices]{};

    for (std::size_t i = 0; i < Vertices; ++i) {
        if (!(in >> newPoints[i].x >> newPoints[i].y)) {
            return in;
        }
    }

    for (std::size_t i = 0; i < Vertices; ++i) {
        polygon.points[i] = newPoints[i];
    }

    return in;
}