// Ex15_09.cpp
import boxes;
import <iostream>;
import <typeinfo>;

class NonPolyBase
{};
class NonPolyDerived : public NonPolyBase
{};

Box& getSomeBox();
NonPolyBase& getSomeNonPoly();

int main()
{
    // 第1部分：typeid（）关于类型和==操作符
    std::cout << "Type double has name " << typeid(double).name() << std::endl;
    std::cout << "1 is " << (typeid(1) == typeid(int) ? "an int" : "no int") << std::endl;

    // 第2部分：多态引用的typeid（）
    Carton carton{1, 2, 3, "paperboard"};
    Box& boxReference{carton};

    std::cout << "Type of carton is " << typeid(carton).name() << std::endl;
    std::cout << "Type of boxReference is " << typeid(boxReference).name() << std::endl;
    std::cout << "These are " << (typeid(carton) == typeid(boxReference) ? "" : "not ")
              << "equal" << std::endl;

    // 第3部分：多态指针的typeid（）
    Box* boxPointer{&carton};
    std::cout << "Type of &carton is " << typeid(&carton).name() << std::endl;
    std::cout << "Type of boxPointer is " << typeid(boxPointer).name() << std::endl;
    std::cout << "Type of *boxPointer is " << typeid(*boxPointer).name() << std::endl;

    // 第4部分：带有非多态类的typeid（）
    NonPolyDerived derived;
    NonPolyBase& baseRef{derived};

    std::cout << "Type of baseRef is " << typeid(baseRef).name() << std::endl;

    // 第5部分：关于表达式的typeid（）
    const auto& type_info1{typeid(getSomeBox())};
    const auto& type_info2{typeid(getSomeNonPoly())};
    std::cout << "Type of getSomeBox() is " << type_info1.name() << std::endl;
    std::cout << "Type of getSomeNonPoly() is " << type_info2.name() << std::endl;
}

Box& getSomeBox()
{
    std::cout << "getSomeBox() called..." << std::endl;
    static Carton carton{2, 3, 5, "duplex"};
    return carton;
}

NonPolyBase& getSomeNonPoly()
{
    std::cout << "getSomeNonPoly() Called..." << std::endl;
    static NonPolyDerived derived;
    return derived;
}