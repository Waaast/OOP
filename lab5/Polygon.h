#include <cstddef>
#include <iostream>
#include <type_traits>

extern std::size_t count;

template <typename T, std::size_t Vertices>
class Polygon {
    static_assert(Vertices >= 3, "Нужно хотя бы три вершины");
    static_assert(std::is_arithmetic<T>::value, "Координаты должны иметь числовой тип");

    public:
        struct Point {
            T x;
            T y;
        };

    private:
        Point points[Vertices]{};
        static std::size_t totalPolygonsDefined;

    public:
        Polygon(const Point (&vertices)[Vertices]) {
            ++totalPolygonsDefined;
            ++count;
            for (std::size_t i = 0; i < Vertices; ++i) {
                points[i] = vertices[i];
            }
        }

        Point getPoint(std::size_t index) const {
            return points[index];
        }
        template <typename U, std::size_t N>
        friend void translate(Polygon<U, N>& polygon, U dx, U dy);
        static std::size_t getTotalPolygonsDefined() {
            return totalPolygonsDefined;
        }
};

template <typename T, std::size_t Vertices>
std::size_t Polygon<T, Vertices>::totalPolygonsDefined = 0;

template <typename T, std::size_t Vertices>
void printPolygon(const Polygon<T, Vertices>& polygon) {
    for (std::size_t i = 0; i < Vertices; ++i) {
        auto point = polygon.getPoint(i);
        std::cout << '(' << point.x << ", " << point.y << ")\n";
    }
}

template <typename T, std::size_t Vertices>
void translate(Polygon<T, Vertices>& polygon, T dx, T dy) {
    for (std::size_t i = 0; i < Vertices; ++i) {
        polygon.points[i].x += dx;
        polygon.points[i].y += dy;
    }

}

struct Centroid {
    double x;
    double y;
};
template <typename T, std::size_t Vertices>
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