// Ex16_04.cpp
import troubles;
import <typeinfo>;
import <iostream>;

int main()
{
    for (size_t i{}; i < 7; ++i)
    {
        try
        {
            if (i == 3)
                throw Trouble{};
            else if (i == 5)
                throw MoreTrouble{};
            else if (i == 6)
                throw BigTrouble{};
        }
        catch (const Trouble& t) // 一般按const引用传递，既避免切片又避免拷贝
        {
            std::cout << typeid(t).name() << "object caught: " << t.what() << std::endl;
        }

        std::cout << "End of the for loop (after the catch blocks) - i is " << i << std::endl;
    }
}