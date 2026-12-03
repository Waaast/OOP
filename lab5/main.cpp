/**
 * @file main.cpp
 * @brief Чтение фигур из файла и проверка операций над многоугольниками.
 */
#include "Polygon.h"
#include <fstream>

std::size_t count = 0; ///< Общий счётчик фигур всех типов.
std::size_t Polygon<double, 4>::totalPolygonsDefined = 0;

template <std::size_t Vertices, std::size_t mnogougINmas>
/**
 * @brief Заполняет массив многоугольников данными из файла.
 * @details Читает группу фигур одного типа. В каждой записи сначала идёт число вершин, затем координаты.
 * @tparam Vertices Число вершин одной фигуры.
 * @tparam mnogougINmas Число фигур в массиве.
 * @param file Открытый поток с данными.
 * @param polygons Массив многоугольников для заполнения.
 */
void readPolygons(std::istream& file, Polygon<double, Vertices> (&polygons)[mnogougINmas]) {
    int vertices = 0;

    for (std::size_t i = 0; i < mnogougINmas; ++i) {
        file >> vertices;
        file >> polygons[i];
    }
}

/**
 * @brief Читает десять фигур из файла и демонстрирует операции над ними.
 * @return 0 при завершении демонстрации, 1 если файл не открылся.
 */
int main() {

    std::ifstream file("polygons.txt");

    if (!file) {
        std::cerr << "Не удалось открыть polygons.txt\n";
        return 1;
    }

    Polygon<double, 3> triangles[3];
    Polygon<double, 4> quadrilaterals[3];
    Polygon<double, 6> hexagons[2];
    Polygon<double, 7> heptagons[2];

    readPolygons(file, triangles);
    readPolygons(file, quadrilaterals);
    readPolygons(file, hexagons);
    readPolygons(file, heptagons);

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

    std::size_t index = 0;
    for (const auto& polygon : triangles) {
        std::cout << "triangles[" << index << "]\n";
        std::cout << polygon;
        ++index;
    }

    index = 0;
    for (const auto& polygon : quadrilaterals) {
        std::cout << "quadrilaterals[" << index << "]\n";
        std::cout << polygon;
        ++index;
    }

    index = 0;
    for (const auto& polygon : hexagons) {
        std::cout << "hexagons[" << index << "]\n";
        std::cout << polygon;
        ++index;
    }

    index = 0;
    for (const auto& polygon : heptagons) {
        std::cout << "heptagons[" << index << "]\n";
        std::cout << polygon;
        ++index;
    }

    std::cout << "Всего фигур: " << count << "\n" << "Из них:" << "\n";
    std::cout << "Треугольников: " << (Polygon<int, 3>::getTotalPolygonsDefined() + Polygon<double, 3>::getTotalPolygonsDefined()) << '\n';
    std::cout << "Четырехугольников: " << Polygon<double, 4>::getTotalPolygonsDefined() << "\n";
    std::cout << "Шестиугольников: " << Polygon<double, 6>::getTotalPolygonsDefined() << "\n";
    std::cout << "Семиугольников: " << Polygon<double, 7>::getTotalPolygonsDefined() << "\n";
    return 0;
}