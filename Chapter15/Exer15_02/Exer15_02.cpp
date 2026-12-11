// Exer15_02.cpp
/*************************第15章_练习_第2题************************\
将第1题的答案作为基础，因为Cow特别在意自己的体重，所以Cow类的who()函数的
结果不能再包含重量。另一方面，Sheep则是异想天开的动物。它们喜欢在name前面
加上“Woolly”。也就是说 ，对于一个名为“Pete”的Sheep，who()应该返回字符串
“Woolly Pete”。此外，还应该反映Sheep的真正重量，即总重量（存储在Animal
基类对象中）减去羊毛（Sheep自身知道）的重量。假设羊毛的重量默认为总重量
的10%。
\*****************************************************************/
import zoo;
import <random>;
import <functional>;
import <iostream>;
import <string_view>;
import <array>;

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
}