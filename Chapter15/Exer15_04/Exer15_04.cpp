// Exer15_04.cpp
/*************************第15章_练习_第4题************************\
为第2题或第3题创建的Zoo类添加一个函数herd()，使其返回一个vector<Sheep*>，
后者包含的指针指向Zoo中的所有Sheep。Sheep仍然是Zoo的一部分。为Sheep定义
一个函数shear()来剪掉羊毛。在正确调整了Sheep对象的weight成员后，该函数
返回羊毛的重量。修改第2题的程序，使其使用herd()聚集所有Sheep，收集这些
Sheep的全部羊毛，然后在Zoo中再次输出信息。
\*****************************************************************/

import zoo;
import <functional>;
import <random>;
import <array>;
import <vector>;
import <iostream>;

auto createUniformPseudoRandomNumberGenerator(unsigned min, unsigned max)
{
    std::random_device seeder;
    std::default_random_engine generator{seeder()};
    std::uniform_int_distribution distribution{min, max};
    return std::bind(distribution, generator);
}

int main()
{
    const size_t num_name_options{10};
    using NameOptions = std::array<std::string_view, num_name_options>;

    const NameOptions dogNames{
        "Fido", "Rover", "Lassie", "Lambikins", "Poochy",
        "Spit", "Gnasher", "Samuel", "Wellington", "Patch"};

    const NameOptions sheepNames{
        "Bozo", "Killer", "Tasty", "Pete", "Chops",
        "Blackie", "Whitey", "Eric", "Sean", "Shep"};
    const NameOptions cowNames{
        "Dolly", "Daisy", "Shakey", "Amy", "Dilly",
        "Dizzy", "Eleanor", "Zippy", "Zappy", "Happy"};

    const unsigned minDogWt{1};
    const unsigned maxDogWt{120};
    const unsigned minSheepWt{80};
    const unsigned maxSheepWt{150};
    const unsigned minCowWt{800};
    const unsigned maxCowWt{1500};

    auto randomAnimalType{createUniformPseudoRandomNumberGenerator(0, 2)};
    auto randomNameIndex{createUniformPseudoRandomNumberGenerator(0, num_name_options - 1)};
    auto randomDogWeight{createUniformPseudoRandomNumberGenerator(minDogWt, maxDogWt)};
    auto randomSheepWeight{createUniformPseudoRandomNumberGenerator(minSheepWt, maxSheepWt)};
    auto randomCowWeight{createUniformPseudoRandomNumberGenerator(minCowWt, maxCowWt)};

    std::vector<AnimalPtr> animals;
    size_t numAnimals{};
    std::cout << "How many animals in the zoo? ";
    std::cin >> numAnimals;

    Zoo zoo;

    for (size_t i{}; i < numAnimals; ++i)
    {
        switch (randomAnimalType())
        {
        case 0:
            zoo.addAnimal(std::make_shared<Sheep>(sheepNames[randomNameIndex()], randomSheepWeight()));
            break;
        case 1:
            zoo.addAnimal(std::make_shared<Dog>(dogNames[randomNameIndex()], randomDogWeight()));
            break;
        case 2:
            zoo.addAnimal(std::make_shared<Cow>(cowNames[randomNameIndex()], randomCowWeight()));
            break;
        }
    }

    zoo.showAnimals();

    std::cout << "\nHerding and shearing all sheep..." << std::endl;
    for (auto* sheep : zoo.herd())
        sheep->shear();

    zoo.showAnimals();
}