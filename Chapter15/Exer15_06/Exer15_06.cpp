// Exer15_06.cpp
/*************************第15章_练习_第6题********************\
以本章前面介绍抽象类时创建的Shape类和Circle类为基础。再从Shape类
派生一个Rectangle类，它有一个width成员和一个height成员。创建一个
函数perimeter()来计算图形的周长。定义一个main()函数，首先使用一定
数量的Shape填充一个多态vector<>(可以使用一个硬编码的Shape列表；
没必要随机生成这些Shape)。然后，输出这些Shape的总面积和总周长，
将所有Shape缩放1.5倍，然后再次输出这些总和。当然，读者应该没有
忘记本章前半部分介绍的内容，所以不要将所有的代码都放到main()中，
而应该定义合适的辅助函数。
提示：对于半径为r的圆形，周长(或圆周)的计算公式为2πr。
\*************************************************************/
import shapes;
import point;
import <iostream>;
import <vector>;

double calculateSumAreas(const std::vector<Shape*>& shapes);
double calculateSumPerimeters(const std::vector<Shape*>& shapes);
void printSums(const std::vector<Shape*>& shapes);

int main()
{
    Circle c1{Point{1, 1}, 1};
    Circle c2{Point{2, 2}, 2};
    Circle c3{Point{3, 3}, 3};
    Rectangle r1{{4, 5}, 4, 5};
    Rectangle r2{{6, 7}, 6, 7};
    Rectangle r3{{8, 9}, 8, 9};

    std::vector<Shape*> shapes{&c1, &r1, &r2, &c2, &c3, &r3};

    printSums(shapes);

    for (auto* shape : shapes)
        shape->scale(1.5);

    std::cout << std::endl;
    printSums(shapes);
}

double calculateSumAreas(const std::vector<Shape*>& shapes)
{
    double sum{};
    for (auto* shape : shapes)
        sum += shape->area();
    return sum;
}

double calculateSumPerimeters(const std::vector<Shape*>& shapes)
{
    double sum{};
    for (auto* shape : shapes)
        sum += shape->perimeter();
    return sum;
}

void printSums(const std::vector<Shape*>& shapes)
{
    std::cout << "Sum of areas: " << calculateSumAreas(shapes) << std::endl;
    std::cout << "Sum of perimeters: " << calculateSumPerimeters(shapes) << std::endl;
}