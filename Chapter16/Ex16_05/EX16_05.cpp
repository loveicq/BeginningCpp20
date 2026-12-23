// Ex16_05.cpp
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
            catch (const Trouble& t)
            {
                if (typeid(t) == typeid(Trouble))
                    /*
                    typeid(表达式)     // 参数是一个对象/变量
                    typeid(类型名)     // 参数是 int、Trouble 这种类型
                    两者都返回 const std::type_info&——也就是运行期类型信息（RTTI）对象
                    */
                    std::cout << "Trouble object caught in inner block: " << t.what() << std::endl;
                else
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