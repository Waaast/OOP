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

        static std::size_t getTotalPolygonsDefined() {
            return totalPolygonsDefined;
        }

        template <typename U, std::size_t N>
        friend void translate(Polygon<U, N>& polygon, U dx, U dy);
        
        template <typename U, std::size_t N>
        friend std::istream& operator>>(std::istream& in, Polygon<U, N>& polygon);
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

template <>
class Polygon<double, 4> {
    public:
        struct Point {
            double x;
            double y;
        };

    private:
        Point points[4]{};
        static std::size_t totalPolygonsDefined;

    public:
        Polygon(const Point (&vertices)[4]) {
            for (std::size_t i = 0; i < 4; ++i) {
                points[i] = vertices[i];
            }

            ++totalPolygonsDefined;
            ++count;
        }

        Point getPoint(std::size_t index) const {
            return points[index];
        }

        static std::size_t getTotalPolygonsDefined() {
            return totalPolygonsDefined;
        }

        template <typename U, std::size_t N>
        friend void translate(Polygon<U, N>& polygon, U dx, U dy);

        template <typename U, std::size_t N>
        friend std::istream& operator>>(std::istream& in, Polygon<U, N>& polygon);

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
std::ostream& operator<<(std::ostream& out, const Polygon<T, Vertices>& polygon) {
    out << "Вершины многоугольника:\n";
    for (std::size_t i = 0; i < Vertices; ++i) {
        auto point = polygon.getPoint(i);
        out << '(' << point.x << ", " << point.y << ")\n";
    }

    return out;
}

template <typename T, std::size_t Vertices>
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