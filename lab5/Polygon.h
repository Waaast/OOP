#include <cstddef>
#include <iostream>
#include <type_traits>

template <typename T, std::size_t Vertices>
class Polygon {
    static_assert(Vertices >= 3, "Нужно хотя бы три вершины");
    static_assert(std::is_arithmetic<T>::value,
                  "Координаты должны иметь числовой тип");

public:
    struct Point {
        T x;
        T y;
    };

private:
    Point points[Vertices]{};

public:
    Polygon(const Point (&vertices)[Vertices]) {
        for (std::size_t i = 0; i < Vertices; ++i) {
            points[i] = vertices[i];
        }
    }

    Point getPoint(std::size_t index) const {
        return points[index];
    }
};

template <typename T, std::size_t Vertices>
void printPolygon(const Polygon<T, Vertices>& polygon) {
    for (std::size_t i = 0; i < Vertices; ++i) {
        auto point = polygon.getPoint(i);
        std::cout << '(' << point.x << ", " << point.y << ")\n";
    }
}