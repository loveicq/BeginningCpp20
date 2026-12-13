// Animals.cpp
module animals;

Animal::Animal(std::string_view name, unsigned weight)
    : m_name{name}, m_weight{weight} {}

std::string Animal::who() const
{
    return "My name is " + getName() + ". My weight is " + std::to_string(getWeight()) + " lbs.";
}

void Animal::setWeight(unsigned weight)
{
    m_weight = weight;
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

unsigned Sheep::shear()
{
    setWeight(getWeight());

    const unsigned wool_weight{m_wool_weight};
    m_wool_weight = 0;
    return wool_weight;
}

std::string_view Sheep::sound() const
{
    return "Baaaa!! [sheep]";
}

// 教材少了这个函数
std::string Sheep::who() const
{
    return "My name is " + getName() + ". My weight is " + std::to_string(Animal::getWeight()) + " lbs.";
}

std::string_view Dog::sound() const
{
    return "Woof woff!! [dog]";
}

std::string Cow::who() const
{
    return "My name is " + getName() + ".";
}

std::string_view Cow::sound() const
{
    return "Mooooo!! [cow]";
}