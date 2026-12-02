#include "Polygon.h"

std::size_t count = 0;
std::size_t Polygon<double, 4>::totalPolygonsDefined = 0;

int main() {
    Polygon<int, 3>::Point corners[3] = {
        {0, 0},
        {4, 0},
        {0, 3}
    };
    Polygon<int, 3> triangle(corners);

    std::cout << "Вершины треугольника:\n";
    printPolygon(triangle);

    translate(triangle, 2, 1);
    std::cout << "Вершины треугольника после смещения:\n";
    printPolygon(triangle);

    Centroid center = calculateCentroid(triangle);
    std::cout << "Центроид вершин: (" << center.x << ", " << center.y << ")\n";

    Polygon<double, 4>::Point squareCorners[4] = {
        {0.0, 0.0},
        {2.0, 0.0},
        {2.0, 2.0},
        {0.0, 2.0}
    };
    Polygon<double, 4> square(squareCorners);

    //std::cout << "Вершины четырехугольника:\n";
    printPolygon(square);
    //std::cout << "Четырехугольник выпуклый? " << (square.isConvex() ? "да" : "нет") << '\n';

    Polygon<double, 4>::Point squareCornerstwo[4] = {
        {0.0, 0.0},
        {4.0, 0.0},
        {1.0, 1.0},
        {0.0, 4.0}
    };
    Polygon<double, 4> squaretwo(squareCornerstwo);

   // std::cout << "Вершины четырехугольника:\n";
    printPolygon(squaretwo);

    std::cout << "Всего фигур: " << count << "\n" << "Из них:" << "\n";
    std::cout << "Треугольников: " << Polygon<int, 3>::getTotalPolygonsDefined() << "\n";
    std::cout << "Четырехугольников: " << Polygon<double, 4>::getTotalPolygonsDefined() << "\n";

    //std::cout << "Четырехугольник выпуклый? " << (squaretwo.isConvex() ? "да" : "нет") << '\n';

    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\n";
    std::cout << "\n";

    std::cout << triangle;
    std::cout << square;

    Polygon<double, 4> inputPolygon({{0, 0}, {0, 0}, {0, 0}, {0, 0}});
    std::cin >> inputPolygon;
    std::cout << inputPolygon;
}