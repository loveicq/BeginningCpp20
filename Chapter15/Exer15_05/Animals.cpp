// Animals.cpp
module animals;

import <iostream>;

Animal::Animal(std::string_view name, unsigned weight)
    : m_name{name}, m_weight{weight} {}

std::string Animal::who() const
{
    return "My name is " + getName() + ". My weight is " + std::to_string(Animal::getWeight()) + " lbs.";
}

void Animal::setWeight(unsigned weight)
{
    m_weight = weight;
}

Sheep::Sheep(std::string_view name, unsigned weight)
    : Sheep{name, weight, static_cast<unsigned>(weight * 0.1)} {}

Sheep::Sheep(std::string_view name, unsigned weight, unsigned wool)
    : Animal{name, weight}, m_wool_weight{wool} {}

std::string_view Sheep::sound() const
{
    return "Baaaa!! [Sheep]";
}

void Sheep::shear()
{
    setWeight(getWeight());
    m_wool_weight = 0;
}

std::string Sheep::getName() const
{
    return "Wolly " + Animal::getName();
}

unsigned Sheep::getWeight() const
{
    return Animal::getWeight() - m_wool_weight;
}

std::string_view Dog::sound() const
{
    return "Woof woof!! [Dog]";
}

std::string Cow::who() const
{
    return "My name is " + getName() + ".";
}

std::string_view Cow::sound() const
{
    return "Mooooo!! [Cow]";
}
