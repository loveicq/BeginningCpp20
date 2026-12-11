// Animals.cpp
module animals;

Animal::Animal(std::string_view name, unsigned weight)
    : m_name(name), m_weight{weight} {}

std::string Animal::who() const
{
    return "My name is " + m_name + ". My weight is " + std::to_string(m_weight) + " lbs.";
}

Sheep::Sheep(std::string_view name, unsigned weight)
    : Sheep{name, weight, static_cast<unsigned>(0.1 * weight)} {}

Sheep::Sheep(std::string_view name, unsigned weight, unsigned wool)
    : Animal{name, weight}, m_wool_weight{wool} {}

std::string Sheep::getName() const
{
    return "Woolly " + Animal::getName();
}

unsigned Sheep::getWeight() const
{
    return Animal::getWeight() - m_wool_weight;
}

std::string_view Sheep::sound() const
{
    return "Baaaa!!";
}

std::string_view Dog::sound() const
{
    return "Woof woof!!";
}

std::string Cow::who() const
{
    return "My name is " + getName() + ".";
}

std::string_view Cow::sound() const
{
    return "Mooooo!!";
}