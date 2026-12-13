// Zoo.cppm
export module zoo;

import animals;
import <memory>;
import <vector>;

export using AnimalPtr = std::shared_ptr<Animal>;
export using SheepPtr  = std::shared_ptr<Sheep>;

export class Zoo
{
public:
    Zoo()          = default;
    virtual ~Zoo() = default;

    void addAnimal(AnimalPtr animal);
    void showAnimals() const;

    std::vector<SheepPtr> herd() const;

private:
    std::vector<AnimalPtr> m_animals;
};