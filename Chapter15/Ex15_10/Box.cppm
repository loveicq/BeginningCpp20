// Box.cppm
export module boxes:box;

export class Box
{
public:
    Box(double length, double width, double height)
        : m_length{length}, m_width{width}, m_height{height} {}

    virtual ~Box() = default;

    virtual double volume() const = 0;

protected:
    double m_length, m_width, m_height;
};

double Box::volume() const
{
    return m_length * m_width * m_height;
}