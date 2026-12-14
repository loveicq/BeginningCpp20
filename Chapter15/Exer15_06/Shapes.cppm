// Shapes.cppm
export module shapes;

import point;
import <numbers>;

export class Shape
{
public:
    Shape(const Point& position) : m_position{position} {}
    virtual ~Shape() = default;

    virtual double area() const       = 0;
    virtual double perimeter() const  = 0;
    virtual void scale(double factor) = 0;

    virtual void move(const Point& position)
    {
        m_position = position;
    }

private:
    Point m_position;
};

export class Circle : public Shape
{
public:
    Circle(const Point& center, double radius)
        : Shape{center}, m_radius{radius} {}

    double area() const override
    {
        return m_radius * m_radius * std::numbers::pi;
    }
    double perimeter() const override
    {
        return 2 * std::numbers::pi * m_radius;
    }
    void scale(double factor) override
    {
        m_radius *= factor;
    }

private:
    double m_radius;
};

export class Rectangle : public Shape
{
public:
    Rectangle(const Point& center, double rectWidth, double rectHeight)
        : Shape{center}, m_width{rectWidth}, m_height{rectHeight} {}

    double area() const override
    {
        return m_width * m_height;
    }

    double perimeter() const override
    {
        return 2 * (m_width + m_height);length
    }

    void scale(double factor) override
    {
        m_width *= factor;
        m_height *= factor;
    }

private:
    double m_width, m_height;
};