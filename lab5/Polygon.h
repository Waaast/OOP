#include <cstddef>
#include <type_traits>

template <typename T, std::size_t Vertices>
class Polygon {
    static_assert(Vertices >= 3, "Нужно хотя бы три вершины");
    static_assert(std::is_arithmetic<T>::value,
                  "Координаты должны иметь числовой тип");

    struct Point {
        T x;
        T y;
    };

    Point points[Vertices]{};
};