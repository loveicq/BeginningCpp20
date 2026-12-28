// Box.cppm
export module box;

import <algorithm>;
import dimension_error;

export class Box
{
public:
    Box(double length, double width, double height)
        : m_length{length}, m_width{width}, m_height{height}
    {
        if (length <= 0.0 || width <= 0.0 || height <= 0.0)
            throw DimensionError{std::min({length, width, height})};
    }

    double volume() const { return m_length * m_width * m_height; }

private:
    double m_length{1.0}, m_width{1.0}, m_height{1.0};
};