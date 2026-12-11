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
