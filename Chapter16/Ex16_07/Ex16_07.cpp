// Ex16_07.cpp
import troubles;
import <iostream>;
#include <cmath>

double computeValue(size_t x);
double* computeValues(size_t howMany);

int main()
{
    try
    {
        double* values{computeValues(10'000)};
        delete[] values;
    }
    catch (const Trouble&)
    {
        std::cout << "No worries:I've caught it!" << std::endl;
    }
}

double computeValue(size_t x)
{
    if (x < 100)
        return std::sqrt(x);
    else
        throw Trouble{"The trouble with trouble is, it starts out as fun!"};
}

double* computeValues(size_t howMany)
{
    double* values{new double[howMany]};
    for (size_t i{}; i < howMany; ++i)
        values[i] = computeValue(i);
    return values;
}