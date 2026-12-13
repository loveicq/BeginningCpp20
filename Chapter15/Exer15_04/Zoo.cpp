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

std::vector<Sheep*> Zoo::herd() const
{
    std::vector<Sheep*> sheep;
    for (auto animal : m_animals)
    {
        auto* casted{dynamic_cast<Sheep*>(animal.get())};
        if (casted)
            sheep.push_back(casted);
    }
    return sheep;
}