// Ex15_10.cpp
import boxes;
import <iostream>;

int main()
{
    ToughPack hardcase{20.0, 30.0, 40.0};
    Carton carton{20.0, 30.0, 40.0, "plastic"};

    Box* pBox{&hardcase};
    std::cout << "hardcase volume is " << pBox->volume() << std::endl;

    pBox = &carton;
    std::cout << "carton volume is " << pBox->volume() << std::endl;
}