// Exer15_01.cpp
/*************************第15章_练习_第1题************************\
定义一个基类Animal，它包含两个成员变量：一个是string成员，存储动物的名称
（如“Fido”）；另一个是整数成员weight，存储动物的重量（单位是磅）。该基类
还包含一个公共的成员函数who()和一个纯虚函数sound()：who()返回一个string
对象，该对象包含Animal对象的名称和重量；sound()在派生类中应返回一个
string对象，表示该动物发出的声音。把Animal类作为一个公共基类，派生至少
3个类，即Sheep、Dog和Cow，在每个类中实现sound()函数。
定义一个类Zoo，它可以在向量容器中存储任意多个不同类型的动物的地址。编写
一个main()函数，创建任意数量的派生类对象的随机序列，在Zoo对象中存储这些
对象的指针。为简单起见，使用std::shared_ptr<>指针在Zoo中转移和存储
Animal（第19章将介绍移动语义，这种语义也允许为此目的使用unique_ptr<>
智能指针）。使用键盘输入对象的数量。定义并使用Zoo类的成员函数，输出Zoo中
每个动物的信息，以及每个动物发出的声音的文本。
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

    // std::vector<AnimalPtr> animals;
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