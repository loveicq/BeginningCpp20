# 第15章 多态性

## 15.1 理解多态性

在C++中，多态性要在调用成员函数时使用对象的指针或引用。多态性仅用于共享一个公共基类的类层次结构。

### 15.1.1 使用基类指针

- 可以使用任何直接或间接基类的指针来存储派生类对象的地址，如下图

    ![图15-1 在基类指针中存储派生类对象的地址](../Images/image15_1.drawio.png)

- 派生类对象总是包含每个基类的完整子对象，但每个基类只表示派生类对象的一部分

    ```cpp
    class Carton : public Box
    {
    public:
        double volume() const;
        //Details of the class...
    };

    class ToughPack : public Box
    {
    public:
        double volume() const;
        //Details of the class...
    };

    Carton carton {10.0, 10.0, 5.0};
    Box* box {&carton}; // 用carton地址初始化box指针

    ToughPack hardcase {12.0, 8.0, 4.0};
    box = &hardcase;    // 将hardcase的地址赋值给box指针
    ```

- `多态性：`box指针的类型Box*被称为静态类型，它也具有动态类型
    - 当box指向Carton对象时，其动态类型是“指向Carton对象的指针”
    - 当box指向ToughtPack对象时，其动态类型就是“指向ToughPack对象的指针”
    - 在box指向Box对象时，其动态类型就与静态类型相同
- 可以使用指针box调用基类和每个派生类中定义的函数。编译器会根据box的动态类型在运行期间选择调用哪个函数

    ```cpp
    double volume = box->volume();
    // 如果box指向Carton对象，就调用Carton对象的volume()函数；如果指向ToughPack对象，就调用ToughPack对象的volume()函数
    ```

### 15.1.2 调用继承的函数

- 案例Ex15-01
    - Ex15-01.cpp

        ```cpp
        // Ex15_01.cpp 派生类中继承函数的行为
        import boxes;

        int main()
        {
            Box box{20.0, 30.0, 40.0};
            ToughPack hardcase{20.0, 30.0, 40.0};

            box.showVolume();
            hardcase.showVolume();

            // 以下代码显示：如果 volume() 不是 virtual 的，通过基类指针调用只会调用基类的 volume()，而非派生类的。
            // std::cout<<"hardcase volume is "<<hardcase.volume()<<std::endl;
            // Box* box_pointer{&hardcase};
            // std::cout<<"hardcase volume through a Box* pointer is "
            //           <<box_pointer->volume()<<std::endl;
        }
        ```

    - Boxes.cppm

        ```cpp
        // Boxes.cppm 主模块接口文件
        export module boxes;

        // 导出全部分区
        export import :box;
        export import :tough_pack;
        ```

    - Box.cppm

        ```cpp
        // Box.cppm 基类
        export module boxes:box;

        import <iostream>;

        export class Box
        {
        public:
            Box() : Box{1.0, 1.0, 1.0} {}
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height} {}

            void showVolume() const
            {
                std::cout << "Box usable volume is " << volume() << std::endl;
            }

            double volume() const { return m_length * m_width * m_height; }

        protected:
            double m_length, m_width, m_height;
        };
        ```

    - ToughPack.cppm

        ```cpp
        // ToughPack.cppm 派生类
        export module boxes:tough_pack;

        import :box;

        export class ToughPack : public Box
        {
        public:
            using Box::Box;

            double volume() const { return 0.85 * m_length * m_width * m_height; }
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Box usable volume is 24000
        Box usable volume is 24000 
        ```

        ---

- 静态绑定（早绑定）：在编译阶段由编译器完成的函数调用绑定。编译器会根据「函数名、参数类型/个数、作用域」以及对象的静态类型（变量/表达式在编译时声明的固定类型），直接锁定要调用的函数版本，生成明确的机器码调用指令。
- 动态绑定（晚绑定）：在运行阶段才完成的函数调用绑定。仅当通过基类的指针/引用调用虚函数时触发——编译器不会提前锁定函数版本，而是通过运行时对象的动态类型（对象实际所属的类类型，即指针/引用当前绑定的真实派生类类型），结合C++虚函数表（vtable）机制，确定最终调用的虚函数版本。

### 15.1.3 虚函数

- 虚函数在基类中声明时使用限定符virtual，如下图：

    ![图15-2 调用虚函数](../Images/image15_2.drawio.png)

- 使用对象调用虚函数总是进行静态解析，只有通过指针或引用调用虚函数才会进行动态解析
- 如果成员函数的定义在类定义的外部，就不能在函数定义中添加关键字virtual，这会产生错误
- 案例Ex15_02
    - Box.cppm

        ```cpp
        // Box.cppm
        export module boxes:box;

        import <iostream>;

        export class Box
        {
        public:
            Box() : Box{1.0, 1.0, 1.0} {}
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height} {}

            void showVolume() const
            {
                std::cout << "Box usable volume is " << volume() << std::endl;
            }

            virtual double volume() const
            {
                return m_length * m_width * m_height;
            }

        protected:
            double m_length, m_width, m_height;
        };
        ```

    - Carton.cppm

        ```cpp
        // Carton.cppm
        export module boxes:carton;
        import <algorithm>;
        import <string>;
        import <string_view>;
        import :box;

        export class Carton : public Box
        {
        public:
            Carton(double length, double width, double height, std::string_view mat = "carboard")
                : Box{length, width, height}, m_material{mat} {}

            double volume() const
            {
                const double volume{(m_length - 0.5) * (m_width - 0.5) * (m_height - 0.5)};
                return std::max(volume, 0.0);
            }

        private:
            std::string m_material;
        };
        ```

    - ToughPack.cppm

        ```cpp
        // ToughPack.cppm
        export module boxes:tough_pack;
        import :box;

        export class ToughPack : public Box
        {
        public:
            using Box::Box;
            double volume() const { return 0.85 * m_length * m_width * m_height; }
        };
        ```

    - Boxes.cppm

        ```cpp
        // Boxes.cppm
        export module boxes;

        export import :box;
        export import :carton;
        export import :tough_pack;
        ```

    - Ex15_02.cppm

        ```cpp
        // Ex15_02.cpp
        import <iostream>;
        import boxes;

        int main()
        {
            Box box{20.0, 30.0, 40.0};
            ToughPack hardcase{20.0, 30.0, 40.0};
            Carton carton{20.0, 30.0, 40.0, "Plastic"};

            box.showVolume();
            hardcase.showVolume();
            carton.showVolume();

            Box* base{&box};
            std::cout << "\nbox volume through base pointer is " << base->volume() << std::endl;
            base->showVolume();

            base = &hardcase;
            std::cout << "hardcase volume through base pointer is " << base->volume() << std::endl;
            base->showVolume();

            base = &carton;
            std::cout << "carton volume through base pointer is " << base->volume() << std::endl;
            base->showVolume();
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Box usable volume is 24000 
        Box usable volume is 20400 
        Box usable volume is 22722.4 
                                                                                          
        box volume through base pointer is 24000 
        Box usable volume is 24000 
        hardcase volume through base pointer is 20400 
        Box usable volume is 20400
        carton volume through base pointer is 22722.4
        Box usable volume is 22722.4
        ```

        ---

- **1.使用虚函数时的要求**
    - 对于虚函数，在任意派生类和基类中的定义都必须有相同的签名，包括const，也包括返回类型
    - 虚函数不能是模板函数
    - 不能对静态成员函数使用关键字virtual
- **2.使用`override`限定符**
    - volume()与Volume()不同，不是多态；volume() const与volume()也不同，也不是多态
    - 使用override限定符可以验证基类是否用相同的签名声明了一个虚成员（成员函数）
    - 应总是在虚函数重写（派生类的虚函数）的声明中添加override限定符
- **3.使用`final`限定符**
    - 在函数签名中使用final限定符可以禁止在派生类中重写此函数
    - final与override在先后顺序不论，但必须在函数签名的最后
    - 也可以将类指定为final，禁止将此类用作基类继续派生子类
    - final与override都不是关键字，可以用作变量名、函数名或类名等，但最好不要如此
- **4.虚函数和类层次结构**
    任何基类都可以声明虚函数，如下图所示：  
    ![图15-3 类层次结构中的虚函数](../Images/image15_3.drawio.png)
- **5.访问修饰符和虚函数**
    - 派生类中虚函数的访问修饰符可以不同于基类中的访问修饰符。在基类中虚函数声明在private部分，也可以通过多态调用
    - 案例Ex15_03
        - Box.cppm

            ```cpp
            // Box.cppm
            export module boxes:box;

            import <iostream>;

            export class Box
            {
            public:
                Box() : Box{1.0, 1.0, 1.0} {}
                Box(double length, double width, double height)
                    : m_length{length}, m_width{width}, m_height{height} {}

                void showVolume() const
                {
                    std::cout << "Box usable volume is " << volume() << std::endl;
                }

                virtual double volume() const
                {
                    return m_length * m_height * m_width;
                }

            protected:
                double m_length, m_width, m_height;
            };
            ```

        - Carton.cppm

            ```cpp
            // Carton.cppm
            export module boxes:carton;

            import <string_view>;
            import <string>;
            import <algorithm>;
            import :box;

            export class Carton : public Box
            {
            public:
                Carton(double length, double width, double height, 
                        std::string_view mat = "carboard")
                    : Box{length, width, height}, m_material{mat} {}

                double volume() const override
                {
                    const double inner_volume{(m_length - 0.5) * (m_width - 0.5) 
                                                * (m_height - 0.5)};
                    return std::max(inner_volume, 0.0);
                }

            private:
                std::string m_material;
            };
            ```

        - ToughPack.cppm

            ```cpp
            // ToughPack.cppm
            export module boxes:tough_pack;

            import <iostream>;
            import :box;

            export class ToughPack : public Box
            {
            public:
                using Box::Box;

            private:
                double volume() const override
                {
                    return 0.85 * m_length * m_width * m_height;
                }
            };
            ```

        - Boxes.cppm

            ```cpp
            // Boxes.cppm
            export module boxes;

            export import :box;
            export import :carton;
            export import :tough_pack;
            ```

        - Ex15_03.cpp

            ```cpp
            // Ex15_03.cpp
            import boxes;
            import <iostream>;

            int main()
            {
                Box box{20.0, 30.0, 40.0};
                ToughPack hardcase{20.0, 30.0, 40.0};
                Carton carton{20.0, 30.0, 40.0, "Plastic"};

                box.showVolume();
                hardcase.showVolume();
                carton.showVolume();

                // std::cout << "\nhardcase volume is " << hardcase.volume() << std::endl;

                Box* base{&box};
                std::cout << "\nbox volume through base pointer is " << base->volume() 
                            << std::endl;
                base->showVolume();

                base = &hardcase;
                std::cout << "hardcase volume through base pointer is " << base->volume() 
                            << std::endl;
                base->showVolume();

                base = &carton;
                std::cout << "carton volume through base pointer is " << base->volume() 
                            << std::endl;
                base->showVolume();
            }
            ```

            以上程序运行结果如下：

            ---

            ```cpp
            Box usable volume is 24000
            Box usable volume is 20400
            Box usable volume is 22722.4

            box volume through base pointer is 24000
            Box usable volume is 24000
            hardcase volume through base pointer is 20400
            Box usable volume is 20400
            carton volume through base pointer is 22722.4
            Box usable volume is 22722.4
            ```

            ---

### 15.1.4 虚函数中的默认实参值

- 如果虚函数在基类的声明中带有默认实参值，则通过基类指针调用该函数时，就总是从函数的基类版本中接收默认实参值。而该函数在派生类版本中的默认实参值不起作用
- 案例Ex15_04
    - Boxes.cppm

        ```cpp
        // Boxes.cppm
        export module boxes;

        export import :box;
        export import :carton;
        export import :tough_pack;
        ```

    - Box.cppm

        ```cpp
        // Box.cppm
        export module boxes:box;

        import <iostream>;

        export class Box
        {
        public:
            Box() : Box{1.0, 1.0, 1.0} {};
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height} {}

            void showVolume() const
            {
                std::cout << "Box usable volume is " << volume() << std::endl;
            }

            virtual double volume(int i = 5) const
            {
                std::cout << "(Box argument i = " << i << ") ";
                return m_length * m_width * m_height;
            }

        protected:
            double m_length, m_width, m_height;
        };
        ```

    - Carton.cppm

        ```cpp
        // Carton.cppm
        export module boxes:carton;

        import :box;
        import <string>;
        import <string_view>;
        import <iostream>;

        export class Carton : public Box
        {
        public:
            Carton(double length, double width, double height, std::string_view mat = "cardboard")
                : Box{length, width, height}, m_material{mat} {}

            double volume(int i=50) const override
            {
                std::cout << "(Carton argument i = " << i << ") ";
                const double inner_volume{(m_length - 0.5) * (m_width - 0.5)
                             * (m_height - 0.5)};
                return inner_volume > 0.0 ? inner_volume : 0.0;
            }

        private:
            std::string m_material;
        };
        ```

    - ToughPack.cppm

        ```cpp
        // ToughPack.cppm
        export module boxes:tough_pack;

        import :box;
        import <iostream>;

        export class ToughPack : public Box
        {
        public:
            using Box::Box;

            double volume(int i = 500) const override
            {
                std::cout << "(ToughPack argument i = " << i << ") ";
                return 0.85 * m_length * m_width * m_height;
            }
        };
        ```

    - Ex15_04.cppm

        ```cpp
        // Ex15_04.cppm
        import boxes;
        import <iostream>;

        int main()
        {
            Box box{20.0, 30.0, 40.0};
            Carton carton{20.0, 30.0, 40.0, "Plastic"};
            ToughPack hardcase{20.0, 30.0, 40.0};

            box.showVolume();
            carton.showVolume();
            hardcase.showVolume();

            std::cout << "\nhardcase volume is " << hardcase.volume() << std::endl;

            Box* base{&box};
            std::cout << "\nbox volume through base pointer is " << base->volume() << std::endl;
            base->showVolume();

            base = &carton;
            std::cout << "carton volume through base pointer is " << base->volume() << std::endl;
            base->showVolume();

            base = &hardcase;
            std::cout << "hardcase volume through base pointer is " << base->volume() << std::endl;
            base->showVolume();
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Box usable volume is (Box argument i = 5) 24000 
        Box usable volume is (Carton argument i = 5) 22722.4 
        Box usable volume is (ToughPack argument i = 5) 20400 
                                                                         
        hardcase volume is (ToughPack argument i = 500) 20400
                                                                          
        box volume through base pointer is (Box argument i = 5) 24000 
        Box usable volume is (Box argument i = 5) 24000 
        carton volume through base pointer is (Carton argument i = 5) 22722.4 
        Box usable volume is (Carton argument i = 5) 22722.4 
        hardcase volume through base pointer is (ToughPack argument i = 5) 20400 
        Box usable volume is (ToughPack argument i = 5) 20400  
        ```

        ---

    - 使用派生类对象直接调用成员函数是静态解析的，如上例的`hardcase.volume()`就是静态解析（i = 500）

### 15.1.5通过引用调用虚函数

- 在函数体中，可以使用引用参数调用基类的虚函数，获得多态性
- 案例Ex15_05
    - Boxes.cppm

        ```cpp
        // Boxes.cppm
        export module boxes;

        export import :box; // 一定不能忘记冒号！！！
        export import :carton;
        export import :tough_pack;
        ```

    - Box.cppm

        ```cpp
        // Box.cppm
        export module boxes:box;

        import <iostream>;

        export class Box
        {
        public:
            Box() : Box{1.0, 1.0, 1.0} {}
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height} {}

            void showVolume() const
            {
                std::cout << "Box usable volume is " << volume() << std::endl;
            }

            virtual double volume() const
            {
                return m_length * m_width * m_height;
            }

        protected:
            double m_length, m_width, m_height;
        };
        ```

    - Carton.cppm

        ```cpp
        // Carton.cppm
        export module boxes:carton;

        import :box;
        import <algorithm>;
        import <string>;
        import <string_view>;

        export class Carton : public Box
        {
        public:
            Carton(double length, double width, double height, std::string_view mat = "cardboard")
                : Box{length, width, height}, m_material{mat} {}

            double volume() const override
            {
                const double volume{(m_length - 0.5) * (m_width - 0.5) * (m_height - 0.5)};
                return std::max(volume, 0.0);
            }

        private:
            std::string m_material;
        };
        ```

    - ToughPack.cppm

        ```cpp
        // ToughPack.cppm
        export module boxes:tough_pack;

        import :box;

        export class ToughPack : public Box
        {
        public:
            using Box::Box;

            double volume() const override
            {
                return 0.85 * m_length * m_width * m_height;
            }
        };
        ```

    - Ex15_05.cpp

        ```cpp
        // Ex15_05.cpp
        import <iostream>;
        import boxes;

        void showVolume(const Box& box) // 如果去掉引用&，则输出结果均为24000
        {
            std::cout << "Box usable volume is " << box.volume() << std::endl;
        }

        int main()
        {
            Box box{20.0, 30.0, 40.0};
            ToughPack hardcase{20.0, 30.0, 40.0};
            Carton carton{20.0, 30.0, 40.0, "Plastic"};

            showVolume(box);
            showVolume(hardcase);
            showVolume(carton);
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Box usable volume is 24000 
        Box usable volume is 20400
        Box usable volume is 22722.4
        ```

        ---

### 15.1.6 多态集合

- 当操作多态或异构对象集合时，多态性就特别值得关注。集合的例子包括C风格数组、std::array<>和std::vector<>模板等
- 案例Ex15_06
    - Box.cppm

        ```cpp
        // Box.cppm
        export module boxes:box;

        import <iostream>;

        export class Box
        {
        public:
            Box() : Box{1.0, 1.0, 1.0} {}
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height} {}

            void showVolume() const
            {
                std::cout << "Box usable volume is " << volume() << std::endl;
            }

            virtual double volume() const
            {
                return m_length * m_height * m_width;
            }

        protected:
            double m_length, m_width, m_height;
        };
        ```

    - Carton.cppm

        ```cpp
        // Carton.cppm
        export module boxes:carton;

        import :box;
        import <string>;
        import <string_view>;
        import <algorithm>;

        export class Carton : public Box
        {
        public:
            Carton(double length, double width, double height, std::string_view mat = "cardboard")
                : Box{length, width, height}, m_material{mat} {}

            double volume() const override
            {
                const double volume{(m_length - 0.5) * (m_width - 0.5) * (m_height - 0.5)};
                return std::max(volume, 0.0);
            }

        private:
            std::string m_material;
        };
        ```

    - ToughPack.cppm

        ```cpp
        // ToughPack.cppm
        export module boxes:tough_pack;

        import :box;

        export class ToughPack : public Box
        {
        public:
            using Box::Box;

        protected:
            double volume() const override
            {
                return 0.85 * m_length * m_width * m_height;
            }
        };
        ```

    - Boxes.cppm

        ```cpp
        // Boxes.cppm
        export module boxes;

        export import :box;
        export import :carton;
        export import :tough_pack;
        ```

    - Ex15_06.cpp

        ```cpp
        // Ex15_06.cpp
        import <iostream>;
        import boxes;
        import <memory>;
        import <vector>;

        int main()
        {
            std::vector<Box> boxes;
            boxes.push_back(Box{20.0, 30.0, 40.0});
            boxes.push_back(Carton{20.0, 30.0, 40.0, "plastic"});//对象切片
            boxes.push_back(ToughPack{20.0, 30.0, 40.0});//对象切片

            for (const auto& box : boxes)
                box.showVolume();//第一部分：非指针或引用，不是多态

            std::cout << std::endl;

            std::vector<std::unique_ptr<Box>> polymorphicBoxes;
            polymorphicBoxes.push_back(std::make_unique<Box>(20.0, 30.0, 40.0));
            polymorphicBoxes.push_back(std::make_unique<Carton>(20.0, 30.0, 40.0));
            polymorphicBoxes.push_back(std::make_unique<ToughPack>(20.0, 30.0, 40.0));

            for (const auto& box : polymorphicBoxes)
                box->showVolume();//第二部分：指针调用，是多态
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Box usable volume is 24000 
        Box usable volume is 24000 
        Box usable volume is 24000 
                                
        Box usable volume is 24000 
        Box usable volume is 22722.4 
        Box usable volume is 20400   
        ```

        ---

- 如果将派生类对象按值添加到基类对象的vector<>中，就会发生对象切片，如上面案例的第一部分
- 要获得内存安全的多态对象集合，可以在标准容器中存储标准智能指针，如上面案例的第二部分

### 15.1.7 通过指针释放对象

- 案例Ex15_07
    - Box.cppm

        ```cpp
        // Box.cppm
        export module boxes:box;

        import <iostream>;

        export class Box
        {
        public:
            Box() : Box{1.0, 1.0, 1.0} {}
            Box(double l, double w, double h) : m_length{l}, m_width{w}, m_height{h} {}

            ~Box()
            {
                std::cout << "Box destructor called" << std::endl;
            }

            void showVolume() const
            {
                std::cout << "Box usable volume is " << volume() << std::endl;
            }

            virtual double volume() const
            {
                return m_length * m_width * m_height;
            }

        protected:
            double m_length, m_width, m_height;
        };
        ```

    - Carton.cppm

        ```cpp
        // Carton.cppm
        export module boxes:carton;

        import <iostream>;
        import <string>;
        import <string_view>;
        import <algorithm>;
        import :box;

        export class Carton : public Box
        {
        public:
            Carton(double length, double width, double height, std::string_view mat = "cardboard")
                : Box{length, width, height}, m_material{mat} {}

            ~Carton()
            {
                std::cout << "Carton destructor called" << std::endl;
            }

            double volume() const override
            {
                const double volume{(m_length - 0.5) * (m_width - 0.5) * (m_height - 0.5)};
                return std::max(volume, 0.0);
            }

        private:
            std::string m_material;
        };
        ```

    - ToughPack.cppm

        ```cpp
        // ToughPack.cppm
        export module boxes:tough_pack;

        import :box;
        import <iostream>;

        export class ToughPack : public Box
        {
        public:
            using Box::Box;

            ~ToughPack()
            {
                std::cout << "ToughPack destructor called" << std::endl;
            }

            double volume() const override
            {
                return 0.85 * m_length * m_width * m_height;
            }
        };
        ```

    - Boxes.cppm

        ```cpp
        //Boxes.cppm
        export module boxes;

        export import :box;
        export import :carton;
        export import :tough_pack;
        ```

    - Ex15_07.cpp

        ```cpp
        // Ex15_07.cpp
        import boxes;
        import <iostream>;
        import <memory>;
        import <vector>;

        int main()
        {
            std::vector<Box> boxes;
            boxes.push_back(Box{20.0, 30.0, 40.0});
            boxes.push_back(Carton{20.0, 30.0, 40.0});
            boxes.push_back(ToughPack{20.0, 30.0, 40.0});

            for (const auto& box : boxes)
                box.showVolume();

            std::cout << std::endl;

            std::vector<std::unique_ptr<Box>> polymorphicBoxes;
            polymorphicBoxes.push_back(std::make_unique<Box>(20.0, 30.0, 40.0));
            polymorphicBoxes.push_back(std::make_unique<Carton>(20.0, 30.0, 40.0, "plastic"));
            polymorphicBoxes.push_back(std::make_unique<ToughPack>(20.0, 30.0, 40.0));

            for (const auto& box : polymorphicBoxes)
                box->showVolume();
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Box destructor called 
        Box destructor called 
        Carton destructor called  
        Box destructor called 
        Box destructor called 
        Box destructor called 
        ToughPack destructor called 
        Box destructor called 
        Box usable volume is 24000 
        Box usable volume is 24000 
        Box usable volume is 24000 

        Box usable volume is 24000
        Box usable volume is 22722.4
        Box usable volume is 20400
        Box destructor called
        Box destructor called
        Box destructor called
        Box destructor called
        Box destructor called
        Box destructor called
        ```

        ---

- 派生类的析构函数是静态解析而不是动态解析的，如上例的最后面六个对象都调用了基类析构函数

**虚析构函数**  

- 要在派生类中实现虚析构函数，只需要在**基类的析构函数**声明中添加关键字`virual`，这样析构函数就在运行期间选择
- 在声明虚基类的析构函数之后，所有派生类的析构函数就自动成为虚析构函数
    - 案例Ex15_07，修改Box类的析构函数定义添加关键字virual

        ```cpp
        export class Box
        {
        public:
            Box() : Box{1.0, 1.0, 1.0} {}
            Box(double l, double w, double h) : m_length{l}, m_width{w}, m_height{h} {}

            virtual ~Box()
            {
                std::cout << "Box destructor called" << std::endl;
            }
            //Remainder of the Box class as before...
        };
        ```

    - 修改后的程序运行结果如下：

        ```cpp
        Box destructor called
        Box destructor called
        Carton destructor called
        Box destructor called
        Box destructor called
        Box destructor called
        ToughPack destructor called
        Box destructor called
        Box usable volume is 24000
        Box usable volume is 24000
        Box usable volume is 24000

        Box usable volume is 24000
        Box usable volume is 22722.4
        Box usable volume is 20400
        Box destructor called
        Carton destructor called
        Box destructor called
        ToughPack destructor called
        Box destructor called
        Box destructor called
        Box destructor called
        Box destructor called
        ```

    - ☯理解：以上输出结果共16次析构函数调用过程如下：

        | 次数 | 析构内容 | 来源 |
        | :--: | :------- | :--- |
        | 1 | `Box destructor` | 第10行 `push_back` 的临时 `Box` |
        | 2 | `Box destructor` | 第11行 `push_back` 扩容 → 旧位置 Box 析构 |
        | 3 | `Carton destructor` | 第11行 `push_back` 的临时 `Carton` |
        | 4 | `Box destructor` | 临时 `Carton` 的基类 `Box` |
        | 5 | `Box destructor` | 第12行 `push_back` 扩容 → 旧位置 Box#1 析构 |
        | 6 | `Box destructor` | 第12行 `push_back` 扩容 → 旧位置 Box#2 析构 |
        | 7 | `ToughPack destructor` | 第12行 `push_back` 的临时 `ToughPack` |
        | 8 | `Box destructor` | 临时 `ToughPack` 的基类 `Box` |
        | 9 | `Box destructor` | 第二组 vector 析构 → `unique_ptr` 管的 `Box` |
        | 10 | `Carton destructor` | 第二组 vector 析构 → `unique_ptr` 管的 `Carton` |
        | 11 | `Box destructor` | `Carton` 的基类 `Box` |
        | 12 | `ToughPack destructor` | 第二组 vector 析构 → `unique_ptr` 管的 `ToughPack` |
        | 13 | `Box destructor` | `ToughPack` 的基类 `Box` |
        | 14 | `Box destructor` | 第一组 vector 析构 → Box#1 |
        | 15 | `Box destructor` | 第一组 vector 析构 → Box#2（被切割） |
        | 16 | `Box destructor` | 第一组 vector 析构 → Box#3（被切割） |

- 当一个类至少有一个虚成员函数时，就必须使其析构函数成为虚析构函数

### 15.1.8 在指针和类对象之间转换

- 可以把派生类的指针转换为基类指针，基类指针可以是直接基类指针，也可以是间接基类指针
- 强制转换是静态的，在编译时已确定。如果基类不能访问(如private)，或者是虚基类，就不允许进行强制转换  
    `Box* box {static_cast<Box*>(cerealPack)};`
- 一般可以向上转换指针，如图15-4  
    ![图15-4 沿着类层次结构向上转换指针](../Images/image15_4.drawio.png)
- 有时也可以向下转换指针，但强制转换是否可行取决于基类指针指向什么对象，如图15-5。  
    这种情况应使用`dynamic_cast<>()`运算符  
    ![图15-5 沿着类层次结构向下转换指针](../Images/image15_5.drawio.png)

### 15.1.9 动态强制转换

- 要指定动态强制转换，应使用`dynamic_cast<>()`关键字，这个运算符只能用于**多态**类类型的指针和引用，不能用于其他情形

    - **1.动态强制转换指针**  
        - 如图15-6所示  
        ![图15-6 downcast和crosscast](../Images/image15_6.drawio.png)
        - 沿着类层次结构向下转换`downcast`  
        `Carton* carton {dynamic_cast<Carton*>(box)};`
        - 跨类层次结构转换`crosscast`  
        `FoodContainer* foodContainer {dynamic_cast<FoodContainer*>(box)};`  
        - `dynamic_cast<>()`如果转换不成功，指针就会设置为nullptr，而不会如静态强制转换一样的“未定义”
        - 基类指针只允许调用派生类的虚函数，而dynamic_cast<>()运算符可以调用非虚函数，nullptr->非虚成员函数  
        会导致“未定义”的结果，需要判断为非nullptr再调用。如下例：

            ```cpp
            //假定surface()是Carton类的一个非虚成员函数
            Carton* carton {dynamic_cast<Carton*>(box)}
            if (carton)
                carton->surace();
            ```

        - 不能用dynamic_cast<>()去除指针的const性质。如果确有必要，须先用const_cast<>()运算符转换为非const指针，但这经常会导致意外结果
        - 不能过多地依赖动态强制转换，如果经常需要动态强制转换，也许需要重新思考类的设计
        - 不能向下强制转换this指针，应该替换为使用多态性
        - 一般来说，利用多态性可能需要将一个函数拆分成多个函数，然后重写其中的一些函数，这与“模板方法”设计模式相关

    - **2.转换引用**
        - 可以把dynamic_cast<>()运算符应用于函数中的引用参数，沿着类层次结构向下进行强制转换，生成另一个引用

            ```cpp
            double doThat(Box& box)
            {
                ...
                Carton& carton {dynamic_cast<Carton&>(box)};
                ...
            }
            ```

        - 转换引用失败，函数的执行会停止，并抛出std::bad_cast类型的异常
        - 盲目添加引用的动态强制转换有风险，可以将引用转换为指针，然后对指针应用强制转换，之后可以检查得到的指针是否为nullptr  
            `if (Carton* carton {dynamic_cast<Carton*>(&box)}; carton != nullptr)`

### 15.1.10 调用虚函数的基类版本

使用类名加上作用域解析运算符的方法来调用虚函数的基类版本  
    `double difference {box->Box::volume() - box->volume()};`
    `double difference {carton.Box::volume() - carton.volume()};`

### 15.1.11 在构造函数或析构函数中调用虚函数

- 案例Ex15_08
    - Ex15_08.cpp

        ```cpp
        //Ex15_08.cpp
        import boxes;

        int main()
        {
            ToughPack toughPack{1.0, 2.0, 3.0};
            toughPack.showVolume();
        }
        ```

    - Boxes.cppm

        ```cpp
        // Boxes.cppm
        export module boxes;

        export import :box;
        export import :tough_pack;
        ```

    - Box.cppm

        ```cpp
        // Box.cppm
        export module boxes:box;

        import <iostream>;

        export class Box
        {
        public:
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height}
            {
                std::cout << "Box constructor called for a Box of volume " 
                            << volume() << std::endl;
            }

            virtual ~Box()
            {
                std::cout << "Box destructor called for a Box of volume " 
                            << volume() << std::endl;
            }

            virtual double volume() const { return m_length * m_width * m_height; }

            void showVolume() const
            {
                std::cout << "The volume from inside Box::showVolume() is "
                        << volume() << std::endl;
            }

        private:
            double m_length, m_width, m_height;
        };
        ```

    - ToughPack.cppm

        ```cpp
        // ToughPack.cppm
        export module boxes:tough_pack;

        import :box;
        import <iostream>;

        export class ToughPack : public Box
        {
        public:
            ToughPack(double length, double width, double height)
                : Box{length, width, height}
            {
                std::cout << "ToughPack constructor called for a Box of volume "
                        << volume() << std::endl;
            }

            virtual ~ToughPack()
            {
                std::cout << "TouthPack destructor called for a Box of volume "
                        << volume() << std::endl;
            }

            double volume() const override { return 0.85 * Box::volume(); }
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Box constructor called for a Box of volume 6 
        ToughPack constructor called for a Box of volume 5.1  
        The volume from inside Box::showVolume() is 5.1 
        TouthPack destructor called for a Box of volume 5.1 
        Box destructor called for a Box of volume 6
        ```

        ---

- 上例说明子类对象调用了父类函数，因为子类重写了volume()，所以多态生效
- 上例说明构造函数和析构函数中的虚函数调用总是静态解析的
- 如果确实需要在初始化期间进行多态调用，应该在init()成员函数中实现，该函数常是虚函数，
在完成对象的构造后调用。这称为初始化期间的动态绑定

## 15.2 多态性引发的成本

- 有虚函数的类对象比没有虚函数的类对象占用内存多一些，原因是在创建多态类类型的对象时，要在对象中创建一个`特殊的指针`。
这个指针指向一个为类创建的函数指针表，这个表通常称为`vtable`，它为类中的每个虚函数建立一个数据项，如图15-7所示  
    ![图15-7 多态性函数调用的工作原理](../Images/image15_7.drawio.png)
- 唯一需要权衡虚函数表指针的开销是否物有所值的情况，是在需要管理对应类型的数百万个对象时，此时不使用虚函数可节省大量内存

## 15.3 确定动态类型

- typeid()运算符可确定对象的动态类型，与sizeof运算符用法类似。
- typeid()返回一个std::type_info 对象，它的返回值可以通过`.name()`拿到人类可读的字符串。
- typeid()运算符的操作数可以是表达式或类型。使用此运算符需要导入`<typeinfo>`标准库。
- 案例Ex15_09
    - Ex15_09.cpp

        ```cpp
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
            std::cout << "These are " 
                        << (typeid(carton) == typeid(boxReference) ? "" : "not ")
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
        ``

    - Boxes.cppm

        ```cpp
        //Boxes.cppm
        export module boxes;

        export import :box;
        export import :carton;
        ```

    - Box.cppm

        ```cpp
        // Box.cppm
        export module boxes:box;

        import <iostream>;

        export class Box
        {
        public:
            Box() : Box{1.0, 1.0, 1.0} {}
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height} {}
            virtual ~Box() = default;

            void showVolume() const
            {
                std::cout << "Box usable volume is " << volume() << std::endl;
            }

            virtual double volume() const
            {
                return m_length * m_width * m_height;
            }

        protected:
            double m_length, m_width, m_height;
        };
        ```

    - Carton.cppm

        ```cpp
        // Carton.cppm
        export module boxes:carton;

        import :box;
        import <string>;
        import <string_view>;
        import <algorithm>;

        export class Carton : public Box
        {
        public:
            Carton(double length, double width, double height, std::string_view mat = "cardboard")
                : Box{length, width, height}, m_material{mat} {}

            double volume() const override
            {
                const double volume{(m_length - 0.5) * (m_width - 0.5) * (m_height - 0.5)};
                return std::max(volume, 0.0);
            }

        private:
            std::string m_material;
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
                Type double has name double
                1 is an int
                Type of carton is class Carton
                Type of boxReference is class Carton
                These are equal
                Type of &carton is class Carton * __ptr64
                Type of boxPointer is class Box * __ptr64
                Type of *boxPointer is class Carton
                Type of baseRef is class NonPolyBase
                getSomeBox() called...
                Type of getSomeBox() is class Carton
                Type of getSomeNonPoly() is class NonPolyBase
        ```

        ---

- 对多态类型（有 virtual 函数）的引用或解引用的指针 → typeid() 返回运行时真实类型
- 其他一切情况 → typeid() 返回编译期静态类型
- 只有当传递给typeid()作为操作数的表达式有多态类型时，才会被计算。如案例以下代码：  
    `const auto& type_info2{typeid(getSomeNonPoly())};`不会调用getSomeNonPoly()，  
    因为此函数不涉及多态
- 建议不要在typeid()的操作数中包含函数调用

## 15.4 纯虚函数 Pure virtual function

- 在类声明中带有 = 0的虚函数。包含至少一个纯虚函数的类称为抽象类，抽象类不能被实例化。派生类必须覆盖其所有继承来的纯虚函数才能成为具体类。纯虚函数可以有函数体，这不会影响其纯虚性质
- 纯虚函数的主要作用是允许函数的派生类版本进行多态性调用
- 纯虚函数与声明虚函数语法相同，但在类的声明中要加上=0

    ```cpp
    class Shape
    {
    public:
        Shape(const Point& position) : m_position {position}{}
        virtual ~Shape()=default;

        virtual double area() const = 0;
        virtual void scale(double factor) = 0;
        virtual void move(const Point& position) {m_positon = position;};

    private:
        Point m_position;
    };
    ```

### 15.4.1 抽象类

- 包含至少一个纯虚函数的类称为抽象类
- 抽象类不能创建对象，不能按值传递给一个函数，也不能从函数返回抽象类对象
- 抽象类的指针或引用可以用作参数或返回类型，这是派生类对象获得多态性行为所需的
- 抽象类的构造函数是用于初始化其成员变量的，可以在派生类的构造函数中隐式调用，或者在其初妈化列表中调用。如果不用初始化成员变量，就可以没有显式构造函数（编译器会生成一个默认的构造函数）
- 抽象类的构造函数不能调用纯虚函数，其结果是未定义的
- 派生于抽象类的任何类都必须定义全部的纯虚函数，否则派生类也会成为一个抽象类
- 案例Ex15_10
    - Ex15_10.cpp

        ```cpp
        // Ex15_10.cpp
        import boxes;
        import <iostream>;

        int main()
        {
            ToughPack hardcase{20.0, 30.0, 40.0};
            Carton carton{20.0, 30.0, 40.0, "plastic"};

            Box* pBox{&hardcase};
            std::cout << "hardcase volume is " << pBox->volume() << std::endl;

            pBox = &carton;
            std::cout << "carton volume is " << pBox->volume() << std::endl;
        }
        ```

    - Boxes.cppm

        ```cpp
        // Boxes.cppm
        export module boxes;

        export import :box;
        export import :carton;
        export import :tough_pack;
        ```

    - Box.cppm

        ```cpp
        // Box.cppm
        export module boxes:box;

        export class Box
        {
        public:
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height} {}

            virtual ~Box() = default;

            virtual double volume() const = 0;

        protected:
            double m_length, m_width, m_height;
        };

        double Box::volume() const
        {
            return m_length * m_width * m_height;
        }
        ```

    - Carton.cppm

        ```cpp
        // Carton.cppm
        export module boxes:carton;

        import :box;
        import <string_view>;
        import <string>;
        import <algorithm>;

        export class Carton : public Box
        {
        public:
            Carton(double length, double width, double height, std::string_view mat = "cardboard")
                : Box{length, width, height}, m_material{mat} {}

            double volume() const override
            {
                const double volume{(m_length - 0.5) * (m_width - 0.5) * (m_height - 0.5)};
                return std::max(volume, 0.0);
            }

        private:
            std::string m_material;
        };
        ```

    - ToughPack.cppm

        ```cpp
        // ToughPack.cppm
        export module boxes:tough_pack;

        import :box;

        export class ToughPack : public Box
        {
        public:
            using Box::Box;

        protected:
            double volume() const override
            {
                return 0.85 * Box::volume();
            }
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        hardcase volume is 20400 
        carton volume is 22722.4   
        ```

        ---

### 15.4.2 用作接口的抽象类

- 只包含纯虚函数，没有成员变量和其他函数的抽象类可以用于定义面向对象术语中所称的接口
- 案例Ex15_11
    - Ex15_11.cpp

        ```cpp
        // Ex15_11.cpp
        import boxes;
        import vessel;
        import can;
        import <vector>;
        import <iostream>;

        int main()
        {
            Box box{40, 30, 20};
            Can can{10, 3};
            Carton carton{40, 30, 20, "Plastic"};
            ToughPack hardcase{40, 30, 20};

            std::vector<const Vessel*> vessels{&box, &can, &carton, &hardcase};

            for (const auto* vessel : vessels)
                std::cout << "Volume is " << vessel->volume() << std::endl;
        }
        ```

    - Vessel.cppm

        ```cpp
        // Vessel.cppm
        export module vessel;

        //容器类
        export class Vessel
        {
        public:
            virtual ~Vessel()             = default;
            virtual double volume() const = 0;
        };
        ```

    - Can.cppm

        ```cpp
        // Can.cppm
        export module can;

        import vessel;
        import <numbers>;

        export class Can : public Vessel
        {
        public:
            Can(double diameter, double height)
                : m_diameter{diameter}, m_height{height} {}

            double volume() const override
            {
                return std::numbers::pi * m_diameter * m_diameter * m_height / 4;
            }

        private:
            double m_diameter, m_height;
        };
        ```

    - Boxes.cppm

        ```cpp
        // Boxes.cppm
        export module boxes;

        export import :box;
        export import :carton;
        export import :tough_pack;
        ```

    - Box.cppm

        ```cpp
        // Box.cppm
        export module boxes:box;

        import vessel;

        export class Box : public Vessel
        {
        public:
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height} {}

            double volume() const override
            {
                return m_length * m_width * m_height;
            }

        protected:
            double m_length, m_width, m_height;
        };
        ```

    - Carton.cppm

        ```cpp
        // Carton.cppm
        export module boxes:carton;

        import :box;
        import <string_view>;
        import <string>;
        import <algorithm>;

        export class Carton : public Box
        {
        public:
            Carton(double length, double width, double height, std::string_view mat = "cardboard")
                : Box{length, width, height}, m_material{mat} {}

            double volume() const override
            {
                const double volume{(m_length - 0.5) * (m_width - 0.5) * (m_height - 0.5)};
                return std::max(volume, 0.0);
            }

        private:
            std::string m_material;
        };
        ```

    - ToughPack.cppm

        ```cpp
        //Toughpack.cppm
        export module boxes:tough_pack;

        import :box;

        export class ToughPack:public Box
        {
            using Box::Box;

            double volume()const override
            {
                return 0.85 * Box::volume();
            }
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Volume is 24000 
        Volume is 235.619 
        Volume is 22722.4 
        Volume is 20400 
        ```

        ---

- 上面案例有一个三级的类层次结构，如图15-8所示  
    ![图15-8 三级的类层次结构](../Images/image15_8.drawio.png)

## 15.5 本章小结

- 多态性涉及通过指针或引用调用类的（虚）成员函数，而且调用是动态解析的，即在程序执行时，根据引用或指针指向的对象来确定调用哪个函数
- 基类中的函数可以声明为virual。在派生于基类的所有类中，这会迫使函数总是为虚函数
- 总是应该将用作基类的类的析构函数声明为virual（通常可以结合使用=default）。这确保了为动态创建的派生类对象选择正确的析构函数。对大部分基类这么做就足够了，但在其他地方这么做也没有坏处
- 派生类的成员函数要重写基类的虚成员，应使用override限定符。这使编译器验证基类和派生类中的函数签名是否相同
- 可以对虚函数重写使用final限定符，指出不能再进一步重写虚函数。如果将整个类指定为final，则不能从该类派生其他类
- 虚函数中参数的默认实参值是静态赋值的，因此，如果虚函数的基类版本有默认值，那么对于动态解析的函数调用，会忽略派生类中指定的默认值
- dynamic_cast<>运算符一般用于将多态基类的指针强制转换为派生类的指针。如果指针没有指向给定的派生类对象，dynamic_cast<>的计算结果将为nullptr。指针类型检查是在运行时动态检查的
- 纯虚函数没有定义。基类中的虚函数在函数声明的最后加上=0，就变成了纯虚函数
- 包含一个或多个纯虚函数的类称为抽象类，这种类不能创建对象。在该类的任何派生类中，必须定义所继承的所有纯虚函数。否则，该派生类也是抽象类，也不能创建该类的对象

## 15.6 练习

1. 第1题
    - Exer15_01.cpp

        ```cpp
        // Exer15_01.cpp
        /*************************第15章_练习_第1题************************\
        定义一个基类Animal，它包含两个成员变量：一个是string成员，存储动物的名称
        （如“Fido”）；另一个是整数成员weight，存储动物的重量（单位是磅）。该基类
        还包含一个公共的成员函数who()和一个纯虚函数sound()：who()返回一个string
        对象，该对象包含Animal对象的名称和重量；sound()在派生类中应返回一个
        string对象，表示该动物发出的声音。把Animal类作为一个公共基类，派生至少
        3个类，即Sheep、Dog和Cow，在每个类中实现sound()函数。
        定义一个类Zoo，它可以在向量容器中存储任意多个不同类型的动物的地址。编写
        一个main()函数，创建任意数量的派生类对象的随机序列，在Zoo对象中存储这些
        对象的指针。为简单起见，使用std::shared_ptr<>指针在Zoo中转移和存储
        Animal（第19章将介绍移动语义，这种语义也允许为此目的使用unique_ptr<>
        智能指针）。使用键盘输入对象的数量。定义并使用Zoo类的成员函数，输出Zoo中
        每个动物的信息，以及每个动物发出的声音的文本。
        \*****************************************************************/

        import zoo;
        import <random>;
        import <functional>;
        import <iostream>;
        import <array>;
        import <string_view>;

        auto createUniformPseudoRandomNumberGenerator(unsigned min, unsigned max)
        {
            std::random_device seeder;
            std::default_random_engine generator{seeder()};
            std::uniform_int_distribution distribution{min, max};
            return std::bind(distribution, generator);
        }

        int main()
        {
            const size_t num_name_options{10};
            using NameOptions = std::array<std::string_view, num_name_options>;

            const NameOptions dogNames{
                "Fido", "Rover", "Lassie", "Lambikins", "Poochy",
                "Spit", "Gnasher", "Samuel", "Wellington", "Patch"};

            const NameOptions sheepNames{
                "Bozo", "Killer", "Tasty", "Pete", "Chops",
                "Blackie", "Whitey", "Eric", "Sean", "Shep"};

            const NameOptions cowNames{
                "Dolly", "Daisy", "Shakey", "Amy", "Dilly",
                "Dizzy", "Eleanor", "Zippy", "Zappy", "Happy"};

            const unsigned minDogWt{1};
            const unsigned maxDogWt{120};
            const unsigned minSheepWt{80};
            const unsigned maxSheepWt{150};
            const unsigned minCowWt{800};
            const unsigned maxCowWt{1500};

            auto randomAnimalType{createUniformPseudoRandomNumberGenerator(0, 2)};
            auto randomNameIndex{createUniformPseudoRandomNumberGenerator
                                (0, num_name_options - 1)};
            auto randomDogWeight{createUniformPseudoRandomNumberGenerator(minDogWt, maxDogWt)};
            auto randomSheepWeight{createUniformPseudoRandomNumberGenerator(minSheepWt, maxSheepWt)};
            auto randomCowWeight{createUniformPseudoRandomNumberGenerator(minCowWt, maxCowWt)};

            std::vector<AnimalPtr> animals;
            size_t numAnimals{};
            std::cout << "How many animals in the zoo? ";
            std::cin >> numAnimals;

            Zoo zoo;

            for (size_t i{}; i < numAnimals; ++i)
            {
                switch (randomAnimalType())
                {
                case 0:
                    zoo.addAnimal(std::make_shared<Sheep>(sheepNames[randomNameIndex()], randomSheepWeight()));
                    break;
                case 1:
                    zoo.addAnimal(std::make_shared<Dog>(dogNames[randomNameIndex()], randomDogWeight()));
                    break;
                case 2:
                    zoo.addAnimal(std::make_shared<Cow>(cowNames[randomNameIndex()], randomCowWeight()));
                    break;
                }
            }

            zoo.showAnimals();
        }
        ```

    - Animals.cppm

        ```cpp
        // Animals.cppm
        export module animals;

        import <string>;
        import <string_view>;

        export class Animal
        {
        public:
            Animal(std::string_view name, unsigned weight);
            virtual ~Animal() = default;
            virtual std::string who() const;
            virtual std::string_view sound() const = 0;

        private:
            std::string m_name;
            unsigned m_weight;
        };

        export class Sheep : public Animal
        {
        public:
            using Animal::Animal;
            std::string_view sound() const override;
        };

        export class Dog : public Animal
        {
        public:
            using Animal::Animal;
            std::string_view sound() const override;
        };

        export class Cow : public Animal
        {
        public:
            using Animal::Animal;
            std::string_view sound() const override;
        };
        ```

    - Animals.cpp

        ```cpp
        // Animals.cpp
        module animals;

        Animal::Animal(std::string_view name, unsigned weight)
            : m_name{name}, m_weight{weight} {}

        std::string Animal::who() const
        {
            return "My name is " + m_name + ". My weight is " 
                    + std::to_string(m_weight) + " lbs.";
        }

        std::string_view Sheep::sound() const
        {
            return "Baaaa!!";
        }

        std::string_view Dog::sound() const
        {
            return "Woof woof!!";
        }

        std::string_view Cow::sound()const
        {
            return "Mooooo!!";
        }
        ```

    - Zoo.cppm

        ```cpp
        // Zoo.cppm
        export module zoo;

        import animals;
        import <vector>;
        import <memory>;

        export using AnimalPtr = std::shared_ptr<Animal>;

        export class Zoo
        {
        public:
            Zoo() = default;
            Zoo(const std::vector<AnimalPtr>& new_animals);
            virtual ~Zoo() = default;

            void addAnimal(AnimalPtr animal);
            void showAnimals() const;

        private:
            std::vector<AnimalPtr> m_animals;
        };
        ```

    - Zoo.cpp

        ```cpp
        // Zoo.cpp
        module zoo;

        import animals;
        import <iostream>;
        import <string>;
        import <string_view>;

        Zoo::Zoo(const std::vector<AnimalPtr>& animals)
            : m_animals{animals} {}

        void Zoo::addAnimal(AnimalPtr animal)
        {
            m_animals.push_back(animal);
        }

        void Zoo::showAnimals() const
        {
            for (const auto& animal : m_animals)
                std::cout << animal->who() << ' ' << animal->sound() << std::endl;
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        How many animals in the zoo? 12
        My name is Shakey. My weight is 868 lbs. Mooooo!!
        My name is Shep. My weight is 106 lbs. Baaaa!!
        My name is Bozo. My weight is 147 lbs. Baaaa!!
        My name is Dolly. My weight is 1224 lbs. Mooooo!!
        My name is Rover. My weight is 65 lbs. Woof woof!!
        My name is Fido. My weight is 60 lbs. Woof woof!!
        My name is Spit. My weight is 58 lbs. Woof woof!!
        My name is Dizzy. My weight is 1471 lbs. Mooooo!!
        My name is Killer. My weight is 89 lbs. Baaaa!!
        My name is Fido. My weight is 56 lbs. Woof woof!!
        My name is Lambikins. My weight is 71 lbs. Woof woof!!
        My name is Lassie. My weight is 40 lbs. Woof woof!!
        ```

        --

2. 第2题
    - Exer15_02.cpp

        ```cpp
        // Exer15_02.cpp
        /*************************第15章_练习_第2题************************\
        将第1题的答案作为基础，因为Cow特别在意自己的体重，所以Cow类的who()函数的
        结果不能再包含重量。另一方面，Sheep则是异想天开的动物。它们喜欢在name前面
        加上“Woolly”。也就是说 ，对于一个名为“Pete”的Sheep，who()应该返回字符串
        “Woolly Pete”。此外，还应该反映Sheep的真正重量，即总重量（存储在Animal
        基类对象中）减去羊毛（Sheep自身知道）的重量。假设羊毛的重量默认为总重量
        的10%。
        \*****************************************************************/
        import zoo;
        import <random>;
        import <functional>;
        import <iostream>;
        import <string_view>;
        import <array>;

        auto createUniformPseudoRandomNumberGenerator(unsigned min, unsigned max)
        {
            std::random_device seeder;
            std::default_random_engine generator{seeder()};
            std::uniform_int_distribution distribution{min, max};
            return std::bind(distribution, generator);
        }

        int main()
        {
            const size_t num_name_options{10};
            using NameOptions = std::array<std::string_view, num_name_options>;

            const NameOptions dogNames{
                "Fido", "Rover", "Lassie", "Lambikins", "Poochy",
                "Spit", "Gnasher", "Samuel", "Wellington", "Patch"};

            const NameOptions sheepNames{
                "Bozo", "Killer", "Tasty", "Pete", "Chops",
                "Blackie", "Whitey", "Eric", "Sean", "Shep"};
            const NameOptions cowNames{
                "Dolly", "Daisy", "Shakey", "Amy", "Dilly",
                "Dizzy", "Eleanor", "Zippy", "Zappy", "Happy"};

            const unsigned minDogWt{1};
            const unsigned maxDogWt{120};
            const unsigned minSheepWt{80};
            const unsigned maxSheepWt{150};
            const unsigned minCowWt{800};
            const unsigned maxCowWt{1500};

            auto randomAnimalType{createUniformPseudoRandomNumberGenerator(0, 2)};
            auto randomNameIndex{createUniformPseudoRandomNumberGenerator(0, 
                                    num_name_options - 1)};
            auto randomDogWeight{createUniformPseudoRandomNumberGenerator(minDogWt, maxDogWt)};
            auto randomSheepWeight{createUniformPseudoRandomNumberGenerator(minSheepWt, maxSheepWt)};
            auto randomCowWeight{createUniformPseudoRandomNumberGenerator(minCowWt, maxCowWt)};

            size_t numAnimals{};
            std::cout << "How many animals in the zoo? ";
            std::cin >> numAnimals;

            Zoo zoo;

            for (size_t i{}; i < numAnimals; ++i)
            {
                switch (randomAnimalType())
                {
                case 0:
                    zoo.addAnimal(std::make_shared<Sheep>(sheepNames[randomNameIndex()], randomSheepWeight()));
                    break;
                case 1:
                    zoo.addAnimal(std::make_shared<Dog>(dogNames[randomNameIndex()], randomDogWeight()));
                    break;
                case 2:
                    zoo.addAnimal(std::make_shared<Cow>(cowNames[randomNameIndex()], randomCowWeight()));
                    break;
                }
            }

            zoo.showAnimals();
        }
        ```

    - Animals.cppm

        ```cpp
        // Animals.cppm
        export module animals;

        import <string>;
        import <string_view>;

        export class Animal
        {
        public:
            Animal(std::string_view name, unsigned weight);
            virtual ~Animal() = default;

            virtual std::string who() const;
            virtual std::string_view sound() const = 0;

        protected:
            const std::string& getName() const { return m_name; }
            unsigned getWeight() const { return m_weight; }

        private:
            std::string m_name;
            unsigned m_weight;
        };

        export class Sheep : public Animal
        {
        public:
            Sheep(std::string_view name, unsigned weight);
            Sheep(std::string_view name, unsigned weight, unsigned wool);

            std::string who() const override;
            std::string_view sound() const override;

        private:
            unsigned m_wool_weight;
        };

        export class Dog : public Animal
        {
        public:
            using Animal::Animal;
            std::string_view sound() const override;
        };

        export class Cow : public Animal
        {
        public:
            using Animal::Animal;

            std::string who() const override;
            std::string_view sound() const override;
        };
        ```

    - Animals.cpp

        ```cpp
        // Animals.cpp
        module animals;

        Animal::Animal(std::string_view name, unsigned weight)
            : m_name{name}, m_weight{weight} {}

        std::string Animal::who() const
        {
            return "My name is " + m_name + ". My weight is " 
                    + std::to_string(m_weight) + " lbs.";
        }

        Sheep::Sheep(std::string_view name, unsigned weight)
            : Sheep{name, weight, static_cast<unsigned>(0.1 * weight)} {}

        Sheep::Sheep(std::string_view name, unsigned weight, unsigned wool)
            : Animal{name, weight}, m_wool_weight{wool} {}

        std::string Sheep::who() const
        {
            return "My name is Woolly " + getName() + ". My weight is " 
                    + std::to_string(getWeight() - m_wool_weight) + " lbs.";
        }

        std::string_view Sheep::sound() const
        {
            return "Baaaa!!";
        }

        std::string_view Dog::sound() const
        {
            return "Woof woof!!";
        }

        std::string Cow::who() const
        {
            return "My name is " + getName() + ".";
        }

        std::string_view Cow::sound() const
        {
            return "Mooooo!!";
        }
        ```

    - Zoo.cppm

        ```cpp
        // Zoo.cppm
        export module zoo;

        import animals;
        import <vector>;
        import <memory>;

        export using AnimalPtr = std::shared_ptr<Animal>;

        export class Zoo
        {
        public:
            Zoo() = default;
            virtual ~Zoo() = default;

            void addAnimal(AnimalPtr animal);
            void showAnimals() const;

        private:
            std::vector<AnimalPtr> m_animals;
        };
        ```

    - Zoo.cpp

        ```cpp
        // Zoo.cpp
        module zoo;

        import <iostream>;

        void Zoo::addAnimal(AnimalPtr animal)
        {
            m_animals.push_back(animal);
        }

        void Zoo::showAnimals() const
        {
            for (const auto& animal : m_animals)
                std::cout << animal->who() << ' ' << animal->sound() << std::endl;
        }

        ```

3. 第3题
    - Exer15_03.cpp

        ```cpp
        // Exer15_03.cpp
        /*************************第15章_练习_第3题************************\
        对于第2题的要求，如果不在Sheep类中重写who()，是否还有其他方法来实现这些
        要求？（提示：也许Aniaml::who()可以调用多态函数来获取某个动物的名称和
        重量）。
        \*****************************************************************/
        import zoo;
        import <random>;
        import <functional>;
        import <iostream>;
        import <array>;
        import <string_view>;

        auto createUniformPseudoRandomNumberGenerator(unsigned min, unsigned max)
        {
            std::random_device seeder;
            std::default_random_engine generator{seeder()};
            std::uniform_int_distribution distribution{min, max};
            return std::bind(distribution, generator);
        }

        int main()
        {
            const size_t num_name_options{10};
            using NameOptions = std::array<std::string_view, num_name_options>;

            const NameOptions dogNames{
                "Fido", "Rover", "Lassie", "Lambikins", "Poochy",
                "Spit", "Gnasher", "Samuel", "Wellington", "Patch"};

            const NameOptions sheepNames{
                "Bozo", "Killer", "Tasty", "Pete", "Chops",
                "Blackie", "Whitey", "Eric", "Sean", "Shep"};
            const NameOptions cowNames{
                "Dolly", "Daisy", "Shakey", "Amy", "Dilly",
                "Dizzy", "Eleanor", "Zippy", "Zappy", "Happy"};

            const unsigned minDogWt{1};
            const unsigned maxDogWt{120};
            const unsigned minSheepWt{80};
            const unsigned maxSheepWt{150};
            const unsigned minCowWt{800};
            const unsigned maxCowWt{1500};

            auto randomAnimalType{createUniformPseudoRandomNumberGenerator(0, 2)};
            auto randomNameIndex{createUniformPseudoRandomNumberGenerator
                                    (0, num_name_options - 1)};
            auto randomDogWeight{createUniformPseudoRandomNumberGenerator(minDogWt, maxDogWt)};
            auto randomSheepWeight{createUniformPseudoRandomNumberGenerator(minSheepWt, maxSheepWt)};
            auto randomCowWeight{createUniformPseudoRandomNumberGenerator(minCowWt, maxCowWt)};

            size_t numAnimals{}; // Number of animals to be created
            std::cout << "How many animals in the zoo? ";
            std::cin >> numAnimals;

            Zoo zoo;

            for (size_t i{}; i < numAnimals; ++i)
            {
                switch (randomAnimalType())
                {
                case 0:
                    zoo.addAnimal(std::make_shared<Sheep>(sheepNames[randomNameIndex()], randomSheepWeight()));
                    break;
                case 1:
                    zoo.addAnimal(std::make_shared<Dog>(dogNames[randomNameIndex()], randomDogWeight()));
                    break;
                case 2:
                    zoo.addAnimal(std::make_shared<Cow>(cowNames[randomNameIndex()], randomCowWeight()));
                    break;
                }
            }

            zoo.showAnimals();
        }
        ```

    - Animals.cppm

        ```cpp
        // Amimals.cppm
        export module animals;

        import <string>;
        import <string_view>;

        export class Animal
        {
        public:
            Animal(std::string_view name, unsigned weight);

            virtual ~Animal() = default;

            virtual std::string who() const;
            virtual std::string_view sound() const = 0;

        protected:
            virtual std::string getName() const { return m_name; }
            virtual unsigned getWeight() const { return m_weight; }

        private:
            std::string m_name;
            unsigned m_weight;
        };

        export class Sheep : public Animal
        {
        public:
            Sheep(std::string_view name, unsigned weight);
            Sheep(std::string_view name, unsigned weight, unsigned wool);

            std::string_view sound() const override;

        protected:
            std::string getName() const override;
            unsigned getWeight() const override;

        private:
            unsigned m_wool_weight;
        };

        export class Dog : public Animal
        {
        public:
            using Animal::Animal;

            std::string_view sound() const override;
        };

        export class Cow : public Animal
        {
        public:
            using Animal::Animal;

            std::string who() const override;
            std::string_view sound() const override;
        };
        ```

    - Animals.cpp

        ```cpp
        // Animals.cpp
        module animals;

        Animal::Animal(std::string_view name, unsigned weight)
            : m_name(name), m_weight{weight} {}

        std::string Animal::who() const
        {
            return "My name is " + m_name + ". My weight is " + std::to_string(m_weight) 
                    + " lbs.";
        }

        Sheep::Sheep(std::string_view name, unsigned weight)
            : Sheep{name, weight, static_cast<unsigned>(0.1 * weight)} {}

        Sheep::Sheep(std::string_view name, unsigned weight, unsigned wool)
            : Animal{name, weight}, m_wool_weight{wool} {}

        std::string Sheep::getName() const
        {
            return "Woolly " + Animal::getName();
        }

        unsigned Sheep::getWeight() const
        {
            return Animal::getWeight() - m_wool_weight;
        }

        std::string_view Sheep::sound() const
        {
            return "Baaaa!!";
        }

        std::string_view Dog::sound() const
        {
            return "Woof woof!!";
        }

        std::string Cow::who() const
        {
            return "My name is " + getName() + ".";
        }

        std::string_view Cow::sound() const
        {
            return "Mooooo!!";
        }
        ```

    - Zoo.cppm

        ```cpp
        // Zoo.cppm
        export module zoo;

        import <vector>;
        import <memory>;
        import animals;

        export using AnimalPtr = std::shared_ptr<Animal>;

        export class Zoo
        {
        public:
            Zoo()          = default;
            virtual ~Zoo() = default;

            void addAnimal(AnimalPtr animal);
            void showAnimals() const;

        private:
            std::vector<AnimalPtr> m_animals;
        };
        ```

    - Zoo.cpp

        ```cpp
        // Zoo.cpp
        module zoo;

        import <iostream>;

        void Zoo::addAnimal(AnimalPtr animal)
        {
            m_animals.push_back(animal);
        }

        void Zoo::showAnimals() const
        {
            for (const auto& animal : m_animals)
                std::cout << animal->who() << ' ' << animal->sound() << std::endl;
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        How many animals in the zoo? 10 
        My name is Dilly. Mooooo!! 
        My name is Shakey. Mooooo!! 
        My name is Samuel. My weight is 39 lbs. Woof woof!! 
        My name is Poochy. My weight is 96 lbs. Woof woof!! 
        My name is Tasty. My weight is 148 lbs. Baaaa!! 
        My name is Lassie. My weight is 107 lbs. Woof woof!!
        My name is Tasty. My weight is 114 lbs. Baaaa!!
        My name is Tasty. My weight is 83 lbs. Baaaa!!
        My name is Poochy. My weight is 65 lbs. Woof woof!!
        My name is Shep. My weight is 108 lbs. Baaaa!!
        ```

        ---

4. 第4题
    - Exer15_04.cpp

        ```cpp
        // Exer15_04.cpp
        /*************************第15章_练习_第4题************************\
        为第2题或第3题创建的Zoo类添加一个函数herd()，使其返回一个vector<Sheep*>，
        后者包含的指针指向Zoo中的所有Sheep。Sheep仍然是Zoo的一部分。为Sheep定义
        一个函数shear()来剪掉羊毛。在正确调整了Sheep对象的weight成员后，该函数
        返回羊毛的重量。修改第2题的程序，使其使用herd()聚集所有Sheep，收集这些
        Sheep的全部羊毛，然后在Zoo中再次输出信息。
        \*****************************************************************/

        import zoo;
        import <functional>;
        import <random>;
        import <array>;
        import <vector>;
        import <iostream>;

        auto createUniformPseudoRandomNumberGenerator(unsigned min, unsigned max)
        {
            std::random_device seeder;
            std::default_random_engine generator{seeder()};
            std::uniform_int_distribution distribution{min, max};
            return std::bind(distribution, generator);
        }

        int main()
        {
            const size_t num_name_options{10};
            using NameOptions = std::array<std::string_view, num_name_options>;

            const NameOptions dogNames{
                "Fido", "Rover", "Lassie", "Lambikins", "Poochy",
                "Spit", "Gnasher", "Samuel", "Wellington", "Patch"};

            const NameOptions sheepNames{
                "Bozo", "Killer", "Tasty", "Pete", "Chops",
                "Blackie", "Whitey", "Eric", "Sean", "Shep"};
            const NameOptions cowNames{
                "Dolly", "Daisy", "Shakey", "Amy", "Dilly",
                "Dizzy", "Eleanor", "Zippy", "Zappy", "Happy"};

            const unsigned minDogWt{1};
            const unsigned maxDogWt{120};
            const unsigned minSheepWt{80};
            const unsigned maxSheepWt{150};
            const unsigned minCowWt{800};
            const unsigned maxCowWt{1500};

            auto randomAnimalType{createUniformPseudoRandomNumberGenerator(0, 2)};
            auto randomNameIndex{createUniformPseudoRandomNumberGenerator
                                    (0, num_name_options - 1)};
            auto randomDogWeight{createUniformPseudoRandomNumberGenerator(minDogWt, maxDogWt)};
            auto randomSheepWeight{createUniformPseudoRandomNumberGenerator(minSheepWt, maxSheepWt)};
            auto randomCowWeight{createUniformPseudoRandomNumberGenerator(minCowWt, maxCowWt)};

            std::vector<AnimalPtr> animals;
            size_t numAnimals{};
            std::cout << "How many animals in the zoo? ";
            std::cin >> numAnimals;

            Zoo zoo;

            for (size_t i{}; i < numAnimals; ++i)
            {
                switch (randomAnimalType())
                {
                case 0:
                    zoo.addAnimal(std::make_shared<Sheep>(sheepNames[randomNameIndex()], randomSheepWeight()));
                    break;
                case 1:
                    zoo.addAnimal(std::make_shared<Dog>(dogNames[randomNameIndex()], randomDogWeight()));
                    break;
                case 2:
                    zoo.addAnimal(std::make_shared<Cow>(cowNames[randomNameIndex()], randomCowWeight()));
                    break;
                }
            }

            zoo.showAnimals();

            std::cout << "\nHerding and shearing all sheep..." << std::endl;
            for (auto* sheep : zoo.herd())
                sheep->shear();

            zoo.showAnimals();
        }
        ```

    - Animals.cppm

        ```cpp
        // Animals.cppm
        export module animals;

        import <string>;
        import <string_view>;

        export class Animal
        {
        public:
            Animal(std::string_view name, unsigned weight);

            virtual ~Animal() = default;

            virtual std::string who() const;
            virtual std::string_view sound() const = 0;

        protected:
            virtual std::string getName() const { return m_name; }
            virtual unsigned getWeight() const { return m_weight; }
            void setWeight(unsigned weight);

        private:
            std::string m_name;
            unsigned m_weight;
        };

        export class Sheep : public Animal
        {
        public:
            Sheep(std::string_view name, unsigned weight);
            Sheep(std::string_view name, unsigned weight, unsigned wool);

            std::string_view sound() const override;
            std::string who() const override; // 教材少了这个函数，得出错误的结果
            unsigned shear();

        protected:
            std::string getName() const override;
            unsigned getWeight() const override;

        private:
            unsigned m_wool_weight;
        };

        export class Dog : public Animal
        {
            using Animal::Animal;
            std::string_view sound() const override;
        };

        export class Cow : public Animal
        {
            using Animal::Animal;

            std::string who() const override;
            std::string_view sound() const override;
        };
        ```

    - Animals.cpp

        ```cpp
        // Animals.cpp
        module animals;

        Animal::Animal(std::string_view name, unsigned weight)
            : m_name{name}, m_weight{weight} {}

        std::string Animal::who() const
        {
            return "My name is " + getName() + ". My weight is " 
                        + std::to_string(getWeight()) + " lbs.";
        }

        void Animal::setWeight(unsigned weight)
        {
            m_weight = weight;
        }

        Sheep::Sheep(std::string_view name, unsigned weight)
            : Sheep{name, weight, static_cast<unsigned>(0.1 * weight)} {}

        Sheep::Sheep(std::string_view name, unsigned weight, unsigned wool)
            : Animal{name, weight}, m_wool_weight{wool} {}

        std::string Sheep::getName() const
        {
            return "Woolly " + Animal::getName();
        }

        unsigned Sheep::getWeight() const
        {
            return Animal::getWeight() - m_wool_weight;
        }

        unsigned Sheep::shear()
        {
            setWeight(getWeight());

            const unsigned wool_weight{m_wool_weight};
            m_wool_weight = 0;
            return wool_weight;
        }

        std::string_view Sheep::sound() const
        {
            return "Baaaa!! [sheep]";
        }

        // 教材少了这个函数
        std::string Sheep::who() const
        {
            return "My name is " + getName() + ". My weight is " 
                    + std::to_string(Animal::getWeight()) + " lbs.";
        }

        std::string_view Dog::sound() const
        {
            return "Woof woff!! [dog]";
        }

        std::string Cow::who() const
        {
            return "My name is " + getName() + ".";
        }

        std::string_view Cow::sound() const
        {
            return "Mooooo!! [cow]";
        }
        ```

    - Zoo.cppm

        ```cpp
        // Zoo.cppm
        export module zoo;

        import <memory>;
        import <vector>;
        import animals;

        export using AnimalPtr = std::shared_ptr<Animal>;

        export class Zoo
        {
        public:
            Zoo()          = default;
            virtual ~Zoo() = default;

            void addAnimal(AnimalPtr naimal);
            void showAnimals() const;

            std::vector<Sheep*> herd() const;

        private:
            std::vector<AnimalPtr> m_animals;
        };
        ```

    - Zoo.cpp

        ```cpp
        // Zoo.cpp
        module zoo;

        import <iostream>;

        void Zoo::addAnimal(AnimalPtr animal)
        {
            m_animals.push_back(animal);
        }

        void Zoo::showAnimals() const
        {
            for (const auto& animal : m_animals)
                std::cout << animal->who() << ' ' << animal->sound() << std::endl;
        }

        std::vector<Sheep*> Zoo::herd() const
        {
            std::vector<Sheep*> sheep;
            for (auto animal : m_animals)
            {
                auto* casted{dynamic_cast<Sheep*>(animal.get())};
                if (casted)
                    sheep.push_back(casted);
            }
            return sheep;
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        How many animals in the zoo? 10
        My name is Samuel. My weight is 5 lbs. Woof woff!! [dog]
        My name is Lassie. My weight is 16 lbs. Woof woff!! [dog]
        My name is Woolly Chops. My weight is 118 lbs. Baaaa!! [sheep]
        My name is Woolly Killer. My weight is 133 lbs. Baaaa!! [sheep]
        My name is Woolly Pete. My weight is 104 lbs. Baaaa!! [sheep]
        My name is Eleanor. Mooooo!! [cow]
        My name is Poochy. My weight is 104 lbs. Woof woff!! [dog]
        My name is Shakey. Mooooo!! [cow]
        My name is Woolly Chops. My weight is 105 lbs. Baaaa!! [sheep]
        My name is Wellington. My weight is 26 lbs. Woof woff!! [dog]

        Herding and shearing all sheep...
        My name is Samuel. My weight is 5 lbs. Woof woff!! [dog]
        My name is Lassie. My weight is 16 lbs. Woof woff!! [dog]
        My name is Woolly Chops. My weight is 107 lbs. Baaaa!! [sheep]
        My name is Woolly Killer. My weight is 120 lbs. Baaaa!! [sheep]
        My name is Woolly Pete. My weight is 94 lbs. Baaaa!! [sheep]
        My name is Eleanor. Mooooo!! [cow]
        My name is Poochy. My weight is 104 lbs. Woof woff!! [dog]
        My name is Shakey. Mooooo!! [cow]
        My name is Woolly Chops. My weight is 95 lbs. Baaaa!! [sheep]
        My name is Wellington. My weight is 26 lbs. Woof woff!! [dog]
        ```

        ---

5. 第5题
    - Exer15_05.cpp

        ```cpp
        // Exer15_05.cpp
        /*************************第15章_练习_第5题*****************************\
        读者可能疑惑，为什么在第4题的herd()函数中，我们要求从使用Animal shared_ptr<>
        改为使用Sheep*原指针。不是应该使用shared_ptr<Sheep>吗？主要问题是，不能
        简单地将shared_ptr<Animal>强制转换为shared_ptr<Sheep>。在编译器看来，
        它们是完全没有任何关系的类型。但是，如果能够使用shared_ptr<Sheep>，的确
        会更好；而我们可能也低估了读者在这方面的能力。读者真正需要知道的是，要把
        shared_ptr<Animal>强制转换为shared_ptr<Sheep>，不能使用内置的
        dynamic_cast<>和static_cast<>运算符，而应该使用<memory>模块中定义的
        std::dynamic_pointer_cast<>和std::static_pointer_cast<>标准库函数。
        例如，让shared_animal成为shared_ptr<Animal>。这样一来，
        dynamic_pointer_cast<Sheep>(shared_animal)将得到shared_ptr<Sheep>。
        如果 shared_animal 指向一个 Sheep，则得到的智能指针将指向该Sheep；否则，
        将包含nullptr。修改第4题的答案以恰当地使用智能指针。
        \*********************************************************************/
        import zoo;
        import <random>;
        import <functional>;
        import <iostream>;
        import <array>;
        import <string_view>;

        auto createUniformPseudoRandomNumberGenerator(unsigned min, unsigned max)
        {
            std::random_device seeder;
            std::default_random_engine generator{seeder()};
            std::uniform_int_distribution distribution{min, max};
            return std::bind(distribution, generator);
        }

        int main()
        {
            const size_t num_mame_options{10};
            using NameOptions = std::array<std::string_view, num_mame_options>;

            const NameOptions dogNames{"Fido", "Rover", "Lassie", "Lambikins", "Poochy",
                                    "Spit", "Gnasher", "Samuel", "Wellington", "Patch"};

            const NameOptions sheepNames{"Bozo", "Killer", "Tasty", "Pete", "Chops",
                                        "Blackie", "Whitey", "Eric", "Sean", "Shep"};

            const NameOptions cowNames{"Dolly", "Daisy", "Shakey", "Amy", "Dilly",
                                    "Dizzy", "Eleanor", "Zippy", "Zappy", "Happy"};

            const unsigned minDogWt{1};
            const unsigned maxDogWt{120};
            const unsigned minSheepWt{80};
            const unsigned maxSheepWt{150};
            const unsigned minCowWt{800};
            const unsigned maxCowWt{1500};

            auto randomAnimalType{createUniformPseudoRandomNumberGenerator(0, 2)};
            auto randomNameIndex{createUniformPseudoRandomNumberGenerator
                                    (0, num_mame_options - 1)};
            auto randomDogWeight{createUniformPseudoRandomNumberGenerator(minDogWt, maxDogWt)};
            auto randomSheepWeight{createUniformPseudoRandomNumberGenerator(minSheepWt, maxSheepWt)};
            auto randomCowWeight{createUniformPseudoRandomNumberGenerator(minCowWt, maxCowWt)};

            size_t numAnimals{};
            std::cout << "How many animals in the zoo? ";
            std::cin >> numAnimals;

            Zoo zoo;

            for (size_t i{}; i < numAnimals; i++)
            {
                switch (randomAnimalType())
                {
                case 0:
                    zoo.addAnimal(std::make_shared<Dog>(dogNames[randomNameIndex()], randomDogWeight()));
                    break;
                case 1:
                    zoo.addAnimal(std::make_shared<Sheep>(sheepNames[randomNameIndex()], randomSheepWeight()));
                    break;
                case 2:
                    zoo.addAnimal(std::make_shared<Cow>(cowNames[randomNameIndex()], randomCowWeight()));
                    break;
                }
            }

            zoo.showAnimals();

            std::cout << "\nHerding and shearing all sheep..." << std::endl;
            for (auto sheep : zoo.herd())
            {
                sheep->shear();
            }

            zoo.showAnimals();
        }
        ```

    - Animals.cppm

        ```cpp
        // Animals.cppm
        export module animals;

        import <string>;
        import <string_view>;

        export class Animal
        {
        public:
            Animal(std::string_view name, unsigned weight);

            virtual ~Animal() = default;

            virtual std::string who() const;
            virtual std::string_view sound() const = 0;

        protected:
            virtual std::string getName() const { return m_name; }
            virtual unsigned getWeight() const { return m_weight; }
            void setWeight(unsigned weight);

        private:
            std::string m_name;
            unsigned m_weight;
        };

        export class Sheep : public Animal
        {
        public:
            Sheep(std::string_view name, unsigned weight);
            Sheep(std::string_view name, unsigned weight, unsigned wool);

            std::string_view sound() const override;
            void shear();

        protected:
            std::string getName() const override;
            unsigned getWeight() const override;

        private:
            unsigned m_wool_weight;
        };

        export class Dog : public Animal
        {
        public:
            using Animal::Animal;

            std::string_view sound() const override;
        };

        export class Cow : public Animal
        {
        public:
            using Animal::Animal;

            std::string who() const override;
            std::string_view sound() const override;
        };
        ```

    - Animals.cpp

        ```cpp
        // Animals.cpp
        module animals;

        import <iostream>;

        Animal::Animal(std::string_view name, unsigned weight)
            : m_name{name}, m_weight{weight} {}

        std::string Animal::who() const
        {
            return "My name is " + getName() + ". My weight is " 
                    + std::to_string(Animal::getWeight()) + " lbs.";
        }

        void Animal::setWeight(unsigned weight)
        {
            m_weight = weight;
        }

        Sheep::Sheep(std::string_view name, unsigned weight)
            : Sheep{name, weight, static_cast<unsigned>(weight * 0.1)} {}

        Sheep::Sheep(std::string_view name, unsigned weight, unsigned wool)
            : Animal{name, weight}, m_wool_weight{wool} {}

        std::string_view Sheep::sound() const
        {
            return "Baaaa!! [Sheep]";
        }

        void Sheep::shear()
        {
            setWeight(getWeight());
            m_wool_weight = 0;
        }

        std::string Sheep::getName() const
        {
            return "Wolly " + Animal::getName();
        }

        unsigned Sheep::getWeight() const
        {
            return Animal::getWeight() - m_wool_weight;
        }

        std::string_view Dog::sound() const
        {
            return "Woof woof!! [Dog]";
        }

        std::string Cow::who() const
        {
            return "My name is " + getName() + ".";
        }

        std::string_view Cow::sound() const
        {
            return "Mooooo!! [Cow]";
        }

        ```

    - Zoo.cppm

        ```cpp
        // Zoo.cppm
        export module zoo;

        import animals;
        import <memory>;
        import <vector>;

        export using AnimalPtr = std::shared_ptr<Animal>;
        export using SheepPtr  = std::shared_ptr<Sheep>;

        export class Zoo
        {
        public:
            Zoo()          = default;
            virtual ~Zoo() = default;

            void addAnimal(AnimalPtr animal);
            void showAnimals() const;

            std::vector<SheepPtr> herd() const;

        private:
            std::vector<AnimalPtr> m_animals;
        };
        ```

    - Zoo.cpp

        ```cpp
        // Zoo.cpp
        module zoo;

        import <iostream>;

        void Zoo::addAnimal(AnimalPtr animal)
        {
            m_animals.push_back(animal);
        }

        void Zoo::showAnimals() const
        {
            for (const auto& animal : m_animals)
                std::cout << animal->who() << ' ' << animal->sound() << std::endl;
        }

        std::vector<SheepPtr> Zoo::herd() const
        {
            std::vector<SheepPtr> sheep;
            for (auto animal : m_animals)
            {
                auto casted{std::dynamic_pointer_cast<Sheep>(animal)};
                if (casted)
                    sheep.push_back(casted);
            }

            return sheep;
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        How many animals in the zoo? 10
        My name is Wolly Whitey. My weight is 124 lbs. Baaaa!! [Sheep]
        My name is Wellington. My weight is 102 lbs. Woof woof!! [Dog]
        My name is Wolly Eric. My weight is 99 lbs. Baaaa!! [Sheep]
        My name is Dilly. Mooooo!! [Cow]
        My name is Wolly Shep. My weight is 124 lbs. Baaaa!! [Sheep]
        My name is Wolly Whitey. My weight is 99 lbs. Baaaa!! [Sheep]
        My name is Eleanor. Mooooo!! [Cow]
        My name is Shakey. Mooooo!! [Cow]
        My name is Lassie. My weight is 39 lbs. Woof woof!! [Dog]
        My name is Daisy. Mooooo!! [Cow]

        Herding and shearing all sheep...
        My name is Wolly Whitey. My weight is 112 lbs. Baaaa!! [Sheep]
        My name is Wellington. My weight is 102 lbs. Woof woof!! [Dog]
        My name is Wolly Eric. My weight is 90 lbs. Baaaa!! [Sheep]
        My name is Dilly. Mooooo!! [Cow]
        My name is Wolly Shep. My weight is 112 lbs. Baaaa!! [Sheep]
        My name is Wolly Whitey. My weight is 90 lbs. Baaaa!! [Sheep]
        My name is Eleanor. Mooooo!! [Cow]
        My name is Shakey. Mooooo!! [Cow]
        My name is Lassie. My weight is 39 lbs. Woof woof!! [Dog]
        My name is Daisy. Mooooo!! [Cow]
        ```

        ---

6. 第6题
    - Exer15_06.cpp

        ```cpp
        // Exer15_06.cpp
        /*************************第15章_练习_第6题********************\
        以本章前面介绍抽象类时创建的Shape类和Circle类为基础。再从Shape类
        派生一个Rectangle类，它有一个width成员和一个height成员。创建一个
        函数perimeter()来计算图形的周长。定义一个main()函数，首先使用一定
        数量的Shape填充一个多态vector<>(可以使用一个硬编码的Shape列表；
        没必要随机生成这些Shape)。然后，输出这些Shape的总面积和总周长，
        将所有Shape缩放1.5倍，然后再次输出这些总和。当然，读者应该没有
        忘记本章前半部分介绍的内容，所以不要将所有的代码都放到main()中，
        而应该定义合适的辅助函数。
        提示：对于半径为r的圆形，周长(或圆周)的计算公式为2πr。
        \*************************************************************/
        import shapes;
        import point;
        import <iostream>;
        import <vector>;

        double calculateSumAreas(const std::vector<Shape*>& shapes);
        double calculateSumPerimeters(const std::vector<Shape*>& shapes);
        void printSums(const std::vector<Shape*>& shapes);

        int main()
        {
            Circle c1{Point{1, 1}, 1};
            Circle c2{Point{2, 2}, 2};
            Circle c3{Point{3, 3}, 3};
            Rectangle r1{{4, 5}, 4, 5};
            Rectangle r2{{6, 7}, 6, 7};
            Rectangle r3{{8, 9}, 8, 9};

            std::vector<Shape*> shapes{&c1, &r1, &r2, &c2, &c3, &r3};

            printSums(shapes);

            for (auto* shape : shapes)
                shape->scale(1.5);

            std::cout << std::endl;
            printSums(shapes);
        }

        double calculateSumAreas(const std::vector<Shape*>& shapes)
        {
            double sum{};
            for (auto* shape : shapes)
                sum += shape->area();
            return sum;
        }

        double calculateSumPerimeters(const std::vector<Shape*>& shapes)
        {
            double sum{};
            for (auto* shape : shapes)
                sum += shape->perimeter();
            return sum;
        }

        void printSums(const std::vector<Shape*>& shapes)
        {
            std::cout << "Sum of areas: " << calculateSumAreas(shapes) << std::endl;
            std::cout << "Sum of perimeters: " << calculateSumPerimeters(shapes) << std::endl;
        }
        ```

    - Point.cppm

        ```cpp
        // Point.cppm
        export module point;

        export class Point final
        {
        public:
            Point(double x, double y) : m_x{x}, m_y{y} {}

            double getX() const { return m_x; }
            double getY() const { return m_y; }

            void setX(double x) { m_x = x; }
            void setY(double y) { m_y = y; }

        private:
            double m_x, m_y;
        };
        ```

    - Shapes.cppm

        ```cpp
        // Shapes.cppm
        export module shapes;

        import point;
        import <numbers>;

        export class Shape
        {
        public:
            Shape(const Point& position) : m_position{position} {}
            virtual ~Shape() = default;

            virtual double area() const       = 0;
            virtual double perimeter() const  = 0;
            virtual void scale(double factor) = 0;

            virtual void move(const Point& position)
            {
                m_position = position;
            }

        private:
            Point m_position;
        };

        export class Circle : public Shape
        {
        public:
            Circle(const Point& center, double radius)
                : Shape{center}, m_radius{radius} {}

            double area() const override
            {
                return m_radius * m_radius * std::numbers::pi;
            }
            double perimeter() const override
            {
                return 2 * std::numbers::pi * m_radius;
            }
            void scale(double factor) override
            {
                m_radius *= factor;
            }

        private:
            double m_radius;
        };

        export class Rectangle : public Shape
        {
        public:
            Rectangle(const Point& center, double rectWidth, double rectHeight)
                : Shape{center}, m_width{rectWidth}, m_height{rectHeight} {}

            double area() const override
            {
                return m_width * m_height;
            }

            double perimeter() const override
            {
                return 2 * (m_width + m_height);
            }

            void scale(double factor) override
            {
                m_width *= factor;
                m_height *= factor;
            }

        private:
            double m_width, m_height;
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Sum of areas: 177.982 
        Sum of perimeters: 115.699 
                                                                    
        Sum of areas: 400.46 
        Sum of perimeters: 173.549 
        ```

        ---
