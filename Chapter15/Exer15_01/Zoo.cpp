// Zoo.cpp
module zoo;

import animals;
import <iostream>;
import <string>;
import <string_view>;

Zoo::Zoo(const std::vector<AnimalPtr>& animals)
    : m_animals{animals} {}

void Zoo::addAnimal(AnimalPtr animal)
{
    m_animals.push_back(animal);
}

void Zoo::showAnimals() const
{
    for (const auto& animal : m_animals)
        std::cout << animal->who() << ' ' << animal->sound() << std::endl;
}