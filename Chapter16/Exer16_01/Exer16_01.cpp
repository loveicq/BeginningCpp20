// Exer16_01.cpp
/*************************第16章_练习_第1题************************\
从std::exception类中派生自己的异常类CruveBall，表示一个随机错误，再编写
一个函数，有大约25%的概率抛出这个异常。一种方式是生成一个介于0（包含在内）
和100（不包含在内）之间的随机数，如果该数小于25，就抛出该异常。定义函数
main()，调用这个函数1000次，记录并显示异常被抛出的次数。当然，如果一切
顺利，这个数字应该在250左右浮动。
\*****************************************************************/
import <iostream>;
import <random>;
import <functional>;
import curveball;

void throwCurveballSometimes();

int main()
{
    size_t number{1000};
    size_t exceptionCount{};

    for (size_t i{}; i < number; ++i)
    {
        try
        {
            throwCurveballSometimes();
        }
        catch (const CurveBall&)
        {
            exceptionCount++;
        }
    }

    std::cout << "Curveball exception thrown " << exceptionCount << " times out of "
              << number << ".\n";
}

auto createUniformPseudoRandomNumberGenerator(double min, double max)
{
    std::random_device seeder;
    std::default_random_engine generator{seeder()};
    std::uniform_real_distribution distribution{min, max};
    return std::bind(distribution, generator);
}
void throwCurveballSometimes()
{
    static auto random{createUniformPseudoRandomNumberGenerator(0, 100)};
    if (random() < 25)
        throw CurveBall{};
}

_EXPORT_STD class random_device { // class to generate random numbers (from hardware where available)
public:
    using result_type = unsigned int;

    random_device() = default;

    explicit random_device(const string&) noexcept /* strengthened */ {}

    _NODISCARD static constexpr result_type(min)() noexcept /* strengthened */ {
        return 0;
    }

    _NODISCARD static constexpr result_type(max)() noexcept /* strengthened */ {
        return static_cast<result_type>(-1);
    }

    _NODISCARD double entropy() const noexcept {
        return 32.0;
    }

    _NODISCARD result_type operator()() {
        return _Random_device();
    }

    random_device(const random_device&)            = delete;
    random_device& operator=(const random_device&) = delete;
};