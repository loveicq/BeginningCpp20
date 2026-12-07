// ToughPack.cppm
export module boxes:tough_pack;

import :box;
import <iostream>;

export class ToughPack : public Box
{
public:
    ToughPack(double length, double width, double height)
        : Box{length, width, height}
    {
        std::cout << "ToughPack constructor called for a Box of volume "
                  << volume() << std::endl;
    }

    virtual ~ToughPack()
    {
        std::cout << "TouthPack destructor called for a Box of volume "
                  << volume() << std::endl;
    }

    double volume() const override { return 0.85 * Box::volume(); }
};