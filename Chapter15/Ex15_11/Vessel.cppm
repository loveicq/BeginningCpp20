// Vessel.cppm
export module vessel;

//容器类
export class Vessel
{
public:
    virtual ~Vessel()             = default;
    virtual double volume() const = 0;
};