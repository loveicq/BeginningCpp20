// Ex16_06.cpp
import troubles;
import <iostream>;
import <typeinfo>;

int main()
{
    for (size_t i{}; i < 7; ++i)
    {
        try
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
            catch (const BigTrouble& bt)
            {
                std::cout << "Oh dear, big trouble. Let's handle it here and now." << std::endl;
            }
            catch (...)
            {
                std::cout << "We caught something else! Let's rethrow it. " << std::endl;
                throw;
            }
        }
        catch (const Trouble& t)
        {
            std::cout << typeid(t).name() << " object caught in outer block: "
                      << t.what() << std::endl;
        }
        std::cout << "End of the for loop (after the catch blocks) - i is " << i << std::endl;
    }
}