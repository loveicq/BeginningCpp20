// Ex16_02.cpp
import troubles;
import <iostream>;

void trySomething(size_t i);

int main()
{
    for (size_t i{}; i < 2; ++i)
    {
        try
        {
            trySomething(i);
        }
        catch (const Trouble& t)
        {
            std::cout << "Exception: " << t.what() << std::endl;
        }
    }
}

void trySomething(size_t i)
{
    if (i == 0)
        throw Trouble{};
    else
        throw Trouble{"Nobody knows the trouble I've seen..."};
}