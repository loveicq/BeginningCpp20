// Exer16_03.cpp
/*************************第16章_练习_第3题************************\
还记得第12章的Ex12_11中的难道吗？在该例的Truckload类中，我们面临的一个
挑战是定义一个数组下标运算符(operator[])，使其返回一个Box&引用。问题在于
，即使提供给函数的索引越界，我们也必须返回一个Box&引用。当时的方法是“创造”
一个特殊的null对象，但我们已经知道这种方法有着严重的缺陷。现在我们已经学习
了异常，应该能够彻底修复这个函数了。选择一个合适的标准库异常类型，用来恰当
地重新实现Ex12_11中的Truckload::operator[]()。编写一个小程序来测试这个
新运算符的行为。
\*****************************************************************/
import <iostream>;
import <memory>;
import truckload;
import box.random;

int main()
{
    Truckload load;
    const size_t boxCount{20};

    for (size_t i{}; i < boxCount; ++i)
        load.addBox(randomSharedBox());

    try
    {
        std::cout << "The truckload contains the following boxes: " << std::endl;
        for (size_t i{}; i < 100; ++i)
            std::cout << *load[i] << std::endl;
    }
    catch (const std::exception& caughtException)
    {
        std::cerr << "Oops: " << caughtException.what() << std::endl;
    }
}