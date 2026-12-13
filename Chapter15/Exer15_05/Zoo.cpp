// Zoo.cpp
module zoo;

import <iostream>;

void Zoo::addAnimal(AnimalPtr animal)
{
    m_animals.push_back(animal);
}

void Zoo::showAnimals() const
{
    for (const auto& animal : m_animals)
        std::cout << animal->who() << ' ' << animal->sound() << std::endl;
}

std::vector<SheepPtr> Zoo::herd() const
{
    std::vector<SheepPtr> sheep;
    for (auto animal : m_animals)
    {
        auto casted{std::dynamic_pointer_cast<Sheep>(animal)};
        if (casted)
            sheep.push_back(casted);
    }

    return sheep;
}