// Ex15_11.cpp
import boxes;
import vessel;
import can;
import <vector>;
import <iostream>;

int main()
{
    Box box{40, 30, 20};
    Can can{10, 3};
    Carton carton{40, 30, 20, "Plastic"};
    ToughPack hardcase{40, 30, 20};

    std::vector<const Vessel*> vessels{&box, &can, &carton, &hardcase};

    for (const auto* vessel : vessels)
        std::cout << "Volume is " << vessel->volume() << std::endl;
}