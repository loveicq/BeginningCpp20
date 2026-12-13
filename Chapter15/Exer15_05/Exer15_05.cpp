// Exer15_05.cpp
/*************************第15章_练习_第5题*****************************\
读者可能疑惑，为什么在第4题的herd()函数中，我们要求从使用Animal shared_ptr<>
改为使用Sheep*原指针。不是应该使用shared_ptr<Sheep>吗？主要问题是，不能
简单地将shared_ptr<Animal>强制转换为shared_ptr<Sheep>。在编译器看来，
它们是完全没有任何关系的类型。但是，如果能够使用shared_ptr<Sheep>，的确
会更好；而我们可能也低估了读者在这方面的能力。读者真正需要知道的是，要把
shared_ptr<Animal>强制转换为shared_ptr<Sheep>，不能使用内置的
dynamic_cast<>和static_cast<>运算符，而应该使用<memory>模块中定义的
std::dynamic_pointer_cast<>和std::static_pointer_cast<>标准库函数。
例如，让shared_animal成为shared_ptr<Animal>。这样一来，
dynamic_pointer_cast<Sheep>(shared_animal)将得到shared_ptr<Sheep>。
如果 shared_animal 指向一个 Sheep，则得到的智能指针将指向该Sheep；否则，
将包含nullptr。修改第4题的答案以恰当地使用智能指针。
\*********************************************************************/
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
    const size_t num_mame_options{10};
    using NameOptions = std::array<std::string_view, num_mame_options>;

    const NameOptions dogNames{"Fido", "Rover", "Lassie", "Lambikins", "Poochy",
                               "Spit", "Gnasher", "Samuel", "Wellington", "Patch"};

    const NameOptions sheepNames{"Bozo", "Killer", "Tasty", "Pete", "Chops",
                                 "Blackie", "Whitey", "Eric", "Sean", "Shep"};

    const NameOptions cowNames{"Dolly", "Daisy", "Shakey", "Amy", "Dilly",
                               "Dizzy", "Eleanor", "Zippy", "Zappy", "Happy"};

    const unsigned minDogWt{1};
    const unsigned maxDogWt{120};
    const unsigned minSheepWt{80};
    const unsigned maxSheepWt{150};
    const unsigned minCowWt{800};
    const unsigned maxCowWt{1500};

    auto randomAnimalType{createUniformPseudoRandomNumberGenerator(0, 2)};
    auto randomNameIndex{createUniformPseudoRandomNumberGenerator(0, num_mame_options - 1)};
    auto randomDogWeight{createUniformPseudoRandomNumberGenerator(minDogWt, maxDogWt)};
    auto randomSheepWeight{createUniformPseudoRandomNumberGenerator(minSheepWt, maxSheepWt)};
    auto randomCowWeight{createUniformPseudoRandomNumberGenerator(minCowWt, maxCowWt)};

    size_t numAnimals{};
    std::cout << "How many animals in the zoo? ";
    std::cin >> numAnimals;

    Zoo zoo;

    for (size_t i{}; i < numAnimals; i++)
    {
        switch (randomAnimalType())
        {
        case 0:
            zoo.addAnimal(std::make_shared<Dog>(dogNames[randomNameIndex()], randomDogWeight()));
            break;
        case 1:
            zoo.addAnimal(std::make_shared<Sheep>(sheepNames[randomNameIndex()], randomSheepWeight()));
            break;
        case 2:
            zoo.addAnimal(std::make_shared<Cow>(cowNames[randomNameIndex()], randomCowWeight()));
            break;
        }
    }

    zoo.showAnimals();

    std::cout << "\nHerding and shearing all sheep..." << std::endl;
    for (auto sheep : zoo.herd())
    {
        sheep->shear();
    }

    zoo.showAnimals();
}