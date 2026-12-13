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

protected:
    virtual std::string getName() const { return m_name; }
    virtual unsigned getWeight() const { return m_weight; }
    void setWeight(unsigned weight);

private:
    std::string m_name;
    unsigned m_weight;
};

export class Sheep : public Animal
{
public:
    Sheep(std::string_view name, unsigned weight);
    Sheep(std::string_view name, unsigned weight, unsigned wool);

    std::string_view sound() const override;
    std::string who() const override; // 教材少了这个函数，得出错误的结果
    unsigned shear();

protected:
    std::string getName() const override;
    unsigned getWeight() const override;

private:
    unsigned m_wool_weight;
};

export class Dog : public Animal
{
    using Animal::Animal;
    std::string_view sound() const override;
};

export class Cow : public Animal
{
    using Animal::Animal;

    std::string who() const override;
    std::string_view sound() const override;
};