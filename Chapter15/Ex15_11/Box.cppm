// Box.cppm
export module boxes:box;

import vessel;

export class Box : public Vessel
{
public:
    Box(double length, double width, double height)
        : m_length{length}, m_width{width}, m_height{height} {}

    double volume() const override
    {
        return m_length * m_width * m_height;
    }

protected:
    double m_length, m_width, m_height;
};