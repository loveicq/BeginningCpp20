// Zoo.cppm
export module zoo;

import <memory>;
import <vector>;
import animals;

export using AnimalPtr = std::shared_ptr<Animal>;

export class Zoo
{
public:
    Zoo()          = default;
    virtual ~Zoo() = default;

    void addAnimal(AnimalPtr naimal);
    void showAnimals() const;

    std::vector<Sheep*> herd() const;

private:
    std::vector<AnimalPtr> m_animals;
};