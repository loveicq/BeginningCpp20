// Exer16_02.cpp
/*************************第16章_练习_第2题************************\
定义另一个异常类TooManyExceptions。在第1题中，当捕获的异常次数超过10次
时，就从CurveBall异常的catch块中抛出这种类型的异常。观察如果没有捕获异
常，会发生什么。
\*****************************************************************/
import curveball;
import too_many_exception;
import <iostream>;
import <random>;
import <functional>;

void throwCurveballSometimes();

int main()
{
    size_t number{1000};
    size_t exceptionCount{};
    const size_t maxExceptions{10};

    for (size_t i{}; i < number; ++i)
    {
        try
        {
            throwCurveballSometimes();
        }
        catch (CurveBall& e)
        {
            std::cout << e.what() << std::endl;

            if (++exceptionCount > maxExceptions)
                throw TooManyExceptions{maxExceptions};
        }
    }
}

auto createUniformPseudoRandomBooleanGenerator(double probabilityOfTrue)
{
    std::random_device seeder;
    std::default_random_engine generator{seeder()};
    std::bernoulli_distribution distribution{probabilityOfTrue};
    return std::bind(distribution, generator);
}

void throwCurveballSometimes()
{
    static auto random{createUniformPseudoRandomBooleanGenerator(0.25)};
    if (random())
        throw CurveBall{};
}