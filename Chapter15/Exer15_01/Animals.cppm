// Animals.cppm
export module animals;

import <string>;
import <string_view>;

export class Animal
{
public:
    Animal(std::string_view name, unsigned weight);
    virtual ~Animal() = default;
    virtual std::string who() const;
    virtual std::string_view sound() const = 0;

private:
    std::string m_name;
    unsigned m_weight;
};

export class Sheep : public Animal
{
public:
    using Animal::Animal;
    std::string_view sound() const override;
};

export class Dog : public Animal
{
public:
    using Animal::Animal;
    std::string_view sound() const override;
};

export class Cow : public Animal
{
public:
    using Animal::Animal;
    std::string_view sound() const override;
};