// Ex16_09.cpp
import box;
import <iostream>;
import <exception>;

int main()
{
    try
    {
        Box box1{1.0, 2.0, 3.0};
        std::cout << "box1 volume is " << box1.volume() << std::endl;
        Box box2{1.0, -2.0, 3.0};
        std::cout << "box2 volume is " << box2.volume() << std::endl;
    }
    catch (const std::exception& ex)
    {
        std::cout << "Exception caught in main(): " << ex.what() << std::endl;
    }
}