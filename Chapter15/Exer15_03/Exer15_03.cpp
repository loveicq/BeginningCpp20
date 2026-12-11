// Exer15_03.cpp
/*************************第15章_练习_第3题************************\
对于第2题的要求，如果不在Sheep类中重写who()，是否还有其他方法来实现这些
要求？（提示：也许Aniaml::who()可以调用多态函数来获取某个动物的名称和
重量）。
\*****************************************************************/
import zoo;
import <random>;
import <functional>;
import <iostream>;
import <array>;
import <string_view>;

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

    size_t numAnimals{}; // Number of animals to be created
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
}