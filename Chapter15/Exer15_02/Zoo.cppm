// Zoo.cppm
export module zoo;

import animals;
import <vector>;
import <memory>;

export using AnimalPtr = std::shared_ptr<Animal>;

export class Zoo
{
public:
    Zoo() = default;
    virtual ~Zoo() = default;

    void addAnimal(AnimalPtr animal);
    void showAnimals() const;

private:
    std::vector<AnimalPtr> m_animals;
};