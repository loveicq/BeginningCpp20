//Toughpack.cppm
export module boxes:tough_pack;

import :box;

export class ToughPack:public Box
{
    using Box::Box;

    double volume()const override
    {
        return 0.85 * Box::volume();
    }
};