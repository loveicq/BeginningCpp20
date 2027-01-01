# 运行时错误和异常

## 16.1 处理错误

- 在程序正常运行过程中出现的错误不能使用异常，如输入数据时，错误的按键导致的错误的输入，应该当时检测并处理
- 如果发现错误的函数不能从错误中恢复，就应该使用异常
- 如果某个错误常常发生，并且大多数时候可被忽略，可以考虑返回一个错误代码而不是引发异常
- 如果错误需要程序进一步处理，或者如果程序在发生错误后不应该继续运行，则仍然推荐使用异常作为错误处理机制

## 16.2 理解异常

- 异常是**任意类型**的临时对象，用于警示错误。涉及的信息不止一项，最好用类对象来处理
- 如果要捕获异常，抛出异常的代码必须包含在一个特殊的代码块中，称为`try块`
- `try块`的后面是一个或多个`catch块`。`catch块`有时称为异常处理程序
- 如图16-1 catch块是花括号中的正常代码块，前面用关键字catch来标识。catch块处理的异常类型用圆括号中的一个参数标识，前面是catch关键字  
    ![图16-1 try块及其catch块](../Images/image16_1.drawio.png)

### 16.2.1 抛出异常

- 抛出异常要使用throw表达式，该表达式用关键字`throw`来表示
- 案例Ex16_01
    - Ex16_01.cpp

        ```cpp
        // Ex16_01.cpp
        import <iostream>;

        int main()
        {
            for (size_t i{}; i < 5; ++i)
            {
                try
                {
                    if (i < 2)
                        throw i;
                    std::cout << "i not thrown - value is " << i << std::endl;

                    if (i > 3)
                        throw "Here is another!";
                    std::cout << "End of the try block." << std::endl;
                } 
                catch (size_t i) // 捕获类型为 size_t 的异常...
                {
                    std::cout << "i caught - value is " << i << std::endl;
                } 
                catch (const char* message) // 捕获类型为 char* 的异常...
                {
                    std::cout << "message caught - value is \"" << message << '"' << std::endl;
                }
                std::cout << "End of the for loop body (after the catch blocks)"
                        << " - i is " << i << std::endl;
            }
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        i caught - value is 0 
        End of the for loop body (after the catch blocks) - i is 0 
        i caught - value is 1 
        End of the for loop body (after the catch blocks) - i is 1 
        i not thrown - value is 2  
        End of the try block. 
        End of the for loop body (after the catch blocks) - i is 2
        i not thrown - value is 3
        End of the try block.
        End of the for loop body (after the catch blocks) - i is 3
        i not thrown - value is 4
        message caught - value is "Here is another!"
        End of the for loop body (after the catch blocks) - i is 4
        ```

        ---
- try块与catch块之间，或try块的各个catch块之间都不能有其它代码，否则不能编译
- catch块的顺序在上例中并不重要，但并不总是这样，在有些地方顺序比较重要

### 16.2.2 异常处理过程

- 抛出异常时，系统后台进行了一些复制/移动和赋值等一系列操作，如图16-2所示  
    ![图16-2 抛出和捕获异常背后的机制](../Images/image16_2.drawio.png)
- 异常对象的类型必须是可以复制的
- try块和catch块都是一个作用域，在结束前（“}”）都会释放块内建立的对象

### 16.2.3 导致抛出异常的代码

- 如果在函数中抛出的异常没有被该函数捕获，异常就会传递到下一级的调用函数，如图16-3所示  
    ![图16-3 在try块中调用的函数抛出的异常](../Images/image16_3.drawio.png)
- 如果在程序的不同位置调用了同一个函数，函数体中代码抛出的异常有可能在不同的时间由不同的catch块处理，如图16-4所示  
    ![图16-4 在不同的try块中调用同一个函数](../Images/image16_4.drawio.png)
- 在极端情况下，应在main()中捕获程序的所有异常，即把main()中的代码都放在try块中，其后带数量合适的catch块

### 16.2.4 嵌套的try块

- 在一个try块中可以嵌套另一个try块。每个try块都有自己的一组catch块来处理该try块中抛出的异常。try块的catch块只能处理该try块中抛出的异常，
如图16-5所示  
    ![图16-5 嵌套的try块](../Images/image16_5.drawio.png)

## 16.3 用类对象作为异常

- 可以把任意类型的类对象作为抛出的异常
- 通常要定义一个特殊的异常类来表示某种类型的问题
- 案例Ex16_02
    - Ex16_02.cpp

        ```cpp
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
        ```

    - Troubles.cppm

        ```cpp
        // Troubles.cppm
        export module troubles;

        import <string_view>;
        import <string>;

        export class Trouble
        {
        public:
            explicit Trouble(std::string_view message = "There's a problem") 
                : m_message{message} {}

            std::string_view what() const { return m_message; }

        private:
            std::string m_message;
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Exception: There's a problem 
        Exception: Nobody knows the trouble I've seen... 
        ```

### 16.3.1 匹配catch处理程序和异常

- 在匹配参数类型和抛出的异常类型时，出现下列情形就是匹配的：
    - 参数类型与异常类型完全匹配，忽略const
    - 参数类型是异常类的直接或间接基类，或是异常类的直接或间接基类的引用，忽略const
    - 异常和参数都是指针，异常类型可以隐式转换为参数类型，忽略const
- 如果为同一个类层次结构中的异常类型创建了几个处理程序，则最特殊的派生类类型排在第一，最一般的类类型排在最后
- 派生类应该排在基类前面，否则派生类类型的处理程序永远不会执行
- 案例Ex16_03
    - Ex16_03.cpp

        ```cpp
        // Ex16_03.cpp
        import troubles;
        import <iostream>;

        int main()
        {
            for (size_t i{}; i < 7; ++i)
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
                catch (const BigTrouble& t)
                {
                    std::cout << "BigTrouble object caught: " << t.what() << std::endl;
                }
                catch (const MoreTrouble& t)
                {
                    std::cout << "MoreTrouble object caught: " << t.what() << std::endl;
                }
                catch (const Trouble& t)
                {
                    std::cout << "Trouble object caught: " << t.what() << std::endl;
                }
                std::cout << "End of the for loop (after the catch blocks) - i is " 
                            << i << std::endl;
            }
        }
        ```

    - Troubles.cppm

        ```cpp
        // Troubles.cppm
        export module troubles;

        import <string_view>;
        import <string>;

        export class Trouble
        {
        public:
            Trouble(std::string_view message = "There's a problem")
                : m_message{message} {}
            virtual ~Trouble() = default;

            virtual std::string_view what() const { return m_message; }

        private:
            std::string m_message;
        };

        export class MoreTrouble : public Trouble
        {
        public:
            explicit MoreTrouble(std::string_view str = "There's more trouble...")
                : Trouble{str} {}
        };

        export class BigTrouble : public Trouble
        {
        public:
            explicit BigTrouble(std::string_view str = "Really big trouble...")
                : Trouble{str} {}
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        End of the for loop (after the catch blocks) - i is 0
        End of the for loop (after the catch blocks) - i is 1
        End of the for loop (after the catch blocks) - i is 2
        Trouble object caught: There's a problem
        End of the for loop (after the catch blocks) - i is 3
        End of the for loop (after the catch blocks) - i is 4
        MoreTrouble object caught: There's more trouble...
        End of the for loop (after the catch blocks) - i is 5
        BigTrouble object caught: Really big trouble...
        End of the for loop (after the catch blocks) - i is 6
        ```

        ---

### 16.3.2 用基类处理程序捕获派生类异常

- 派生类类型的异常会隐匿转换为基类类型以匹配catch处理程序的参数，所以用一个处理程序就可以捕获所有的异常
- 案例Ex16_04
    - Ex16_04.cpp

        ```cpp
        // Ex16_04.cpp
        import troubles;
        import <iostream>;

        int main()
        {
            for (size_t i{}; i < 7; ++i)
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
                    std::cout << "Trouble object caught: " << t.what() << std::endl;
                }

                std::cout << "End of the for loop (after the catch blocks) - i is " 
                            << i << std::endl;
            }
        }
        ```

    - Troubles.cppm

        ```cpp
        // Troubles.cppm
        export module troubles;

        import <string>;
        import <string_view>;

        export class Trouble
        {
        public:
            explicit Trouble(std::string_view message = "There's a problem")
                : m_message{message} {}

            virtual ~Trouble() = default;

            virtual std::string_view what() const { return m_message; }

        private:
            std::string m_message;
        };

        export class MoreTrouble : public Trouble
        {
        public:
            explicit MoreTrouble(std::string_view str = "There's more trouble...")
                : Trouble{str} {}
        };

        export class BigTrouble : public Trouble
        {
        public:
            explicit BigTrouble(std::string_view str = "Really big trouble...")
                : Trouble{str} {}
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        End of the for loop (after the catch blocks) - i is 0  
        End of the for loop (after the catch blocks) - i is 1 
        End of the for loop (after the catch blocks) - i is 2  
        Trouble object caught: There's a problem   
        End of the for loop (after the catch blocks) - i is 3  
        End of the for loop (after the catch blocks) - i is 4 
        Trouble object caught: There's more trouble... 
        End of the for loop (after the catch blocks) - i is 5
        Trouble object caught: Really big trouble...
        End of the for loop (after the catch blocks) - i is 6
        ```

        ---

- 在按引用传递异常时，其动态类型保持不变。可以使用typeid()运算符获取和显示动态类型。注意typeid()运算符返回ytpe_info类的对象，调用其name()成员会返回类名
    - 代码如下：

        ```cpp
        catch (const Trouble& t)
        {
            std::cout << typeid(t).name() << "object caught: " << t.what() << std::endl;
        }
        ```

        以上代码运行结果如下：

        ---

        ```cpp
        End of the for loop (after the catch blocks) - i is 0
        End of the for loop (after the catch blocks) - i is 1
        End of the for loop (after the catch blocks) - i is 2
        class Trouble[troubles]object caught: There's a problem
        End of the for loop (after the catch blocks) - i is 3
        End of the for loop (after the catch blocks) - i is 4
        class MoreTrouble[troubles]object caught: There's more trouble...
        End of the for loop (after the catch blocks) - i is 5
        class BigTrouble[troubles]object caught: Really big trouble...
        End of the for loop (after the catch blocks) - i is 6
        ```

        ---

- 按值传递异常时，不会按引用被捕获。注意！！！一般不采用按值传递这种方式，因为：一是导致对象切片，失去多态性；二是导致拷贝开销
    - 代码如下：

        ```cpp
        catch (Trouble t)
        {
            std::cout << typeid(t).name() << "object caught: " << t.what() << std::endl;
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        End of the for loop (after the catch blocks) - i is 0
        End of the for loop (after the catch blocks) - i is 1
        End of the for loop (after the catch blocks) - i is 2
        class Trouble[troubles]object caught: There's a problem
        End of the for loop (after the catch blocks) - i is 3
        End of the for loop (after the catch blocks) - i is 4
        class Trouble[troubles]object caught: There's more trouble...
        End of the for loop (after the catch blocks) - i is 5
        class Trouble[troubles]object caught: Really big trouble...
        End of the for loop (after the catch blocks) - i is 6
        ```

        ---
- 关于异常的黄金规则是：总是按值抛出异常，按引用捕获异常(通常是const引用)。换句话说，不能抛出用new新创建的异常（而且肯定不能抛出局部对象的指针），也不应该按值捕获异常

## 16.4 重新抛出异常

- 使用只包含throw关键字的语句就可以重新抛出当前的异常，不是复制它
    - `throw; //Rethrow the exception`
- 在内层try块抛出的异常对象，可以在内层catch块中重新抛出，这样就可以在外层（前一级）的catch块中再次捕获并处理
- 在内层try块中重新抛出异常并不能使该 异常由内层try块的其它处理程序捕获，如图16-6所示  
    ![图16-6 重新抛出异常](../Images/image16_6.drawio.png)
- 案例Ex16_05
    - Ex16_05.cpp

        ```cpp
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
                            std::cout << "Trouble object caught in inner block: " 
                                    << t.what() << std::endl;
                        else
                            throw;
                    }
                }
                catch (const Trouble& t)
                {
                    std::cout << typeid(t).name() << " object caught in outer block: "
                            << t.what() << std::endl;
                }
                std::cout << "End of the for loop (after the catch blocks) - i is "
                             << i << std::endl;
            }
        }
        ```

    - Troubles.cppm

        ```cpp
        // Troubles.cppm
        export module troubles;

        import <string>;
        import <string_view>;

        export class Trouble
        {
        public:
            explicit Trouble(std::string_view message = "There's a problem")
                : m_message{message} {}

            virtual ~Trouble() = default;

            virtual std::string what() const { return m_message; }

        private:
            std::string m_message;
        };

        export class MoreTrouble : public Trouble
        {
        public:
            MoreTrouble(std::string_view str = "There's more trouble...")
                : Trouble{str} {}
        };

        export class BigTrouble : public Trouble
        {
        public:
            BigTrouble(std::string_view str = "Really the big trouble...")
                : Trouble{str} {}
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        End of the for loop (after the catch blocks) - i is 0 
        End of the for loop (after the catch blocks) - i is 1 
        End of the for loop (after the catch blocks) - i is 2  
        Trouble object caught in inner block: There's a problem 
        End of the for loop (after the catch blocks) - i is 3 
        End of the for loop (after the catch blocks) - i is 4 
        class MoreTrouble[troubles] object caught in outer block: There's more trouble... 
        End of the for loop (after the catch blocks) - i is 5 
        class BigTrouble[troubles] object caught in outer block: Really the big trouble...
        End of the for loop (after the catch blocks) - i is 6
        ```

        ---
- 上例的内层try块的处理程序的throw语句不能写成下面这样：
    - `throw t;`，这样写会导致对象切片，输出时就是Trouble基类子对象了
- 应总是按值抛出异常，按引用捕获异常，使用throw语句重新抛出异常

## 16.5 未处理的异常

- 如果抛出的异常没有被直接或间接捕获，那么程序会立即结束，不会调用对象的析构函数。程序会立即崩溃
- 如果异常未被捕获，就会调用标准库函数std::terminate()(在`<exception>`模块中声明)，而该函数在默认情况下会调用std::abort()
(在`<cstdlib>`模块中声明)，或者终止程序。如图16-7所示：  
    ![图16-7 未捕获的异常](../Images/image16_7.drawio.png)
- 未捕获异常最正确的方式是结束程序，而不是通过其它手段继续执行，因为会导致更多、可能更严重的错误，而且难以调试发现

## 16.6 捕获所有的异常

- 对于catch块，可将省略号(...)用作参数说明 ，表示该块处理所有的异常
- 案例Ex16_06
    - Ex16_06.cpp

        ```cpp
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
                        std::cout << "Oh dear, big trouble. Let's handle it here and now."
                                    << std::endl;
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
                std::cout << "End of the for loop (after the catch blocks) - i is " 
                            << i << std::endl;
            }
        }
        ```

    - Troubles.cppm

        ```cpp
        // Trouble.cppm
        export module troubles;

        import <string>;
        import <string_view>;

        export class Trouble
        {
        public:
            explicit Trouble(std::string_view message = "There's a problem")
                : m_message{message} {}

            virtual ~Trouble() = default;

            virtual std::string what() const { return m_message; }

        private:
            std::string m_message;
        };

        export class MoreTrouble : public Trouble
        {
        public:
            explicit MoreTrouble(std::string_view str = "There's more trouble...")
                : Trouble{str} {}
        };

        export class BigTrouble : public MoreTrouble
        {
        public:
            explicit BigTrouble(std::string_view str = "Really big trouble...")
                : MoreTrouble{str} {}
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        End of the for loop (after the catch blocks) - i is 0
        End of the for loop (after the catch blocks) - i is 1 
        End of the for loop (after the catch blocks) - i is 2  
        We caught something else! Let's rethrow it.  
        class Trouble object caught in outer block: There's a problem  
        End of the for loop (after the catch blocks) - i is 3  
        End of the for loop (after the catch blocks) - i is 4  
        We caught something else! Let's rethrow it. 
        class MoreTrouble object caught in outer block: There's more trouble...
        End of the for loop (after the catch blocks) - i is 5
        Oh dear, big trouble. Let's handle it here and now.
        End of the for loop (after the catch blocks) - i is 6
        ```

        ---
- 一般不应该偷懒使用通用catch块，而应该深入研究函数可能抛出的异常并处理它。即使程序异常崩溃，
再及时修正，这样也更合适，可以使程序更加健壮。但也不是绝对的，有时候通用catch块也有特定的用途，
比如做了记录或清理后重新抛出异常的通用catch块

## 16.7 不抛出异常的函数

- 任何函数都可以抛出异常，但有时候明确知道自己编写的函数不会抛出异常，一些类型的函数甚至在任何时候都不应该抛出异常

### 16.7.1 noexcept限定符

- 通过在函数头中追加noexcept限定符，可指定该函数不会抛出异常：
    - `void doThat(int argument) noexcept;`
- 如果noexcept函数确定无意中抛出了一个异常，并且没有在函数内捕获该异常，该异常就不会传播给调用函数，
C++程序将视其为不可恢复的错误，并且调用std::terminate()
- 加noexcept限定符的函数也允许抛出异常，但必须在函数自身内处理

    ```cpp
    void doThat(int argument) noexcept
    {
        try
        {
            ...
        }
        catch(...)
        {
            ...
        }
    }
    ```

- 可对所有函数使用noexcept限定符
- 在现代C++中不能指定非noexcept函数抛出的异常的类型，但可以按异常类型捕获

### 16.7.2 异常和析构函数

- 从C++11开始，析构函数基本上被隐式声明为noexcept
- 通过显式添加noexcept(false)，可以定义能够抛出异常的析构函数，但是一般来说不应该这么做。绝对不要让异常离开析构函数

## 16.8 异常和资源泄漏（RAII）

- 有时候看起来健壮运行的程序仍可能隐藏着缺陷，如案例Ex16_07
    - Ex16_07.cpp

        ```cpp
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
        ```

    - Troubles.cppm

        ```cpp
        // Troubles.cppm
        export module troubles;

        import <string>;
        import <string_view>;

        export class Trouble
        {
        public:
            explicit Trouble(std::string_view message = "There's a problem")
                : m_message{message} {}

            virtual ~Trouble() = default;

            virtual std::string what() const { return m_message; }

        private:
            std::string m_message;
        };

        export class MoreTrouble : public Trouble
        {
        public:
            explicit MoreTrouble(std::string_view str = "There's more trouble...")
                : Trouble{str} {}
        };

        export class BigTrouble : public MoreTrouble
        {
        public:
            explicit BigTrouble(std::string_view str = "Really big trouble...")
                : MoreTrouble{str} {}
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        No worries:I've caught it!  
        ```

        ---

- 上面程序因为在执行computeValues()的过程抛出了异常，values数组并没有返回给main()，因此，这个数组的内存最后并没有被delete，而是泄漏了！修正后的程序如案例Ex16_07A
    - Ex16_07A.cpp

        ```cpp
        // Ex16_07A.cpp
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
                std::cout << "No worries: I've caught it!" << std::endl;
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
            try
            {
                for (size_t i{}; i < howMany; ++i)
                    values[i] = computeValue(i);
                return values;
            }
            catch (const Trouble&)
            {
                std::cout << "I sense trouble...Freeing memory..." << std::endl;
                delete[] values;
                throw;
            }
        }
        ```

    - Troubles.cppm

        ```cpp
        // Troubles.cppm
        export module troubles;

        import <string>;
        import <string_view>;

        export class Trouble
        {
        public:
            explicit Trouble(std::string_view message = "There's a problem")
                : m_message{message} {}

            virtual ~Trouble() = default;
            virtual std::string_view what() const { return m_message; }

        private:
            std::string m_message;
        };

        export class MoreTrouble : public Trouble
        {
        public:
            explicit MoreTrouble(std::string_view str = "There's more trouble...")
                : Trouble{str} {}
        };

        export class BigTrouble : public MoreTrouble
        {
        public:
            explicit BigTrouble(std::string_view str = "Really big trouble...")
                : MoreTrouble{str} {}
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        I sense trouble...Freeing memory...
        No worries: I've caught it! 
        ```

        ---
- 上例程序复杂，使用RAII类是一种更好的方法，见下面章节

### 16.8.1 资源获取即初始化

- RAII是现代C++语言的特征之一，代表“资源获取即初始化”（Resource Acquisition Is Initialization）
- 每次获取资源时，都应当通过初始化一个对象来获取，包含堆内存、文件句柄和网络连接等。根据RAII，每个这样的资源都应该由一个对象管理，该对象要么在栈上分配，要么是一个成员变量
- 避免资源泄漏的技巧是，默认情况下，对象的析构函数确保资源总是会被释放
- 案例Ex16_07B
    - Ex16_07B.cpp

        ```cpp
        // Ex16_07B.cpp
        import troubles;
        import raii;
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
                std::cout << "No worries: I've caught it!" << std::endl;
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
            DoubleArrayRAII values{howMany};
            for (size_t i{}; i < howMany; ++i)
                values[i] = computeValue(i);
            return values.release();
        }
        ```

    - Troubles.cppm

        ```cpp
        // Troubles.cppm
        export module troubles;

        import <string>;
        import <string_view>;

        export class Trouble
        {
        public:
            explicit Trouble(std ::string_view message = "There's a problem")
                : m_message{message} {}

            virtual ~Trouble() = default;

            virtual std::string_view what() const { return m_message; }

        private:
            std::string m_message;
        };

        export class MoreTrouble : public Trouble
        {
        public:
            explicit MoreTrouble(std::string_view str = "There's more trouble...")
                : Trouble{str} {}
        };

        export class BigTrouble : public MoreTrouble
        {
        public:
            explicit BigTrouble(std::string_view str = "Really big trouble...")
                : MoreTrouble{str} {}
        };
        ```

    - DoubleArrayRAII.cppm

        ```cpp
        // DoubleArrayRAII.cppm
        export module raii;

        import <iostream>;

        export class DoubleArrayRAII
        {
        public:
            DoubleArrayRAII(size_t size) : m_resource{new double[size]} {}
            ~DoubleArrayRAII()
            {
                std::cout << "Freeing memory..." << std::endl;
                delete[] m_resource;
            }

            DoubleArrayRAII(const DoubleArrayRAII&)            = delete;
            DoubleArrayRAII& operator=(const DoubleArrayRAII&) = delete;

            double& operator[](size_t index) noexcept { return m_resource[index]; }
            const double& operator[](size_t index) const noexcept 
            { 
                return m_resource[index]; 
            }

            double* get() const noexcept { return m_resource; }

            double* release() noexcept
            {
                double* result = m_resource;
                m_resource     = nullptr;
                return result;
            }

        private:
            double* m_resource;
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Freeing memory...
        No worries: I've caught it! 
        ```

        ---

- 【对比三种写法的本质差异】
    - Ex16_07（裸指针）：异常跳过 delete[]，内存泄漏
    - Ex16_07A（try/catch 手动清理）：能正确清理，但代码繁琐、易漏写
    - Ex16_07B（RAII类）：清理交给析构函数，异常时自动执行，最简洁可靠
- 【DoubleArrayRAII 逐行解析】
    - 构造函数 `DoubleArrayRAII(size_t size) : m_resource{new double[size]}`：获取资源 = 初始化对象，
    这正是 RAII（Resource Acquisition Is Initialization）名字的由来
    - 析构函数 `~DoubleArrayRAII()`：打印 "Freeing memory..." 并 `delete[] m_resource`。这是 RAII 的灵魂——对象离开作用域（含异常栈展开）时，析构函数一定会被调用
    - `= delete` 拷贝构造/拷贝赋值：防止两个对象指向同一块内存，避免析构时二次 delete 导致崩溃（独占语义）
    - `operator[]`：让对象像真数组一样用 `values[i] = ...`
    - `get()`：返回裸指针但不放弃所有权（内存仍由对象负责释放）
    - `release()`：放弃所有权，返回裸指针并把 m_resource 置空 nullptr（防止析构时重复释放同一块内存）
- 【异常路径执行流程】
    1. computeValues 内 i==100 时 computeValue 抛 Trouble
    2. 异常向上传播，C++ 进行栈展开（stack unwinding）
    3. 离开 computeValues 前，局部对象 values 被析构 -> ~DoubleArrayRAII() 自动执行 delete[]
    4. 内存被干净释放，异常继续飞到 main 的 catch，输出 "No worries: I've caught it!"
- 【RAII 核心要点】
    - RAII一般都通过类实现：构造 = 获取资源，析构 = 释放资源
    - 利用 C++ "局部对象离开作用域必析构" 的语言保证
    - 即使抛异常导致栈展开，析构函数也会执行 -> 杜绝资源泄漏
    - 适用资源：堆内存、文件句柄、锁、网络连接等
- 【标准库现成的 RAII 工具】（理解 DoubleArrayRAII 即理解了它们的原理）
    - std::unique_ptr`<T>`：独占式智能指针（本示例 DoubleArrayRAII 的通用版）
    - std::shared_ptr`<T>`：共享式智能指针
    - std::fstream：文件 RAII（离开作用域自动关闭文件）
    - std::lock_guard / std::unique_lock：锁 RAII（离开作用域自动解锁）

### 16.8.2 用于动态内存的标准RAII类

- 在管理应用程序特定的资源的过程中，几乎都会创建一个RAII类
- 有一些标准库类型能够执行RAII类相同的工作
    - `std::unique_ptr<T[]>`类型（包含在`<memory>`模块中）
    - 还可以使用`std::vector<>`
- 所有动态内存都应该由一个RAII对象管理

## 16.9 标准库异常

- 标准库中定义了几个异常类型，它们都派生自std::exception类（在`<exception>`模块中定义），并且都在std名称空间中定义
- 标准异常类的层次结构如图16-8所示  
    ![图16-8 标准异常类以及定义它们的模块](../Images/image16_8.drawio.png)
- 许多标准异常类型属于两个类别，每个类别由一个派生自exception的基类标识。这两个基类分别是logic_error和runtime_error，定义在`<stdexcept>`模块中
    - 将logic_error作为基类的类别是由程序逻辑缺陷导致的异常，至少在原则上可在程序执行前发现导致抛出这些异常的错误
    - 另一类异常类型派生自runtime_error，对应的错误一般依赖于数据，只能在运行时检测到
- 常见异常类型
    - 当使用无效索引（即位于有效索引范围[0,size-1]之外的索引）访问类似数组的数据结构时，会发生std::out_of_range异常
    - 当传递一个无效的格式字符串时，std::format()会抛出std::format_error
    - 当对多态类型的已被解引用的指针应用typeid()运算符时，将抛出std::bad_typeid异常
    - 如果不能将expr强制转换为T&，dynamic_cast`<T&>`(expr)将抛出std::bad_cast异常
    - 对不包含值的std::optional<>对象调用value()成员将抛出bad_optional_access异常
    - std::bad_alloc异常（或派生于bad_alloc的其他异常）可以由运算符new和new[]抛出

### 16.9.1 异常类的定义

- 所有标准异常类都以std::exception为基类，所以应理解这个类包括哪些成员

    ```cpp
    namespace std
    {
        class exception
        {
        public:
            exception() noexcept;
            exception(const exception&) noexcept;
            exception& operator=(const exception&) noexcept;
            virtual ~exception();
            virtual const char* what() const noexcept; 
        };
    }
    ```

- 带有基类参数的catch块匹配任意派生类异常，所以使用exception&类型的参数可以捕获任意标准异常

    ```cpp
    int main()
    {
        try
        {
            ...
        }
        catch (const std::exception& ex)
        {
            std::cerr << typeid(ex).name() << " caught in main: " << ex.what() << std::endl;
            return 1;
        }
    }
    ```

### 16.9.2 使用标准异常

- **1.直接抛出标准异常**

    ```cpp
    Box::Box(double length, double width, double height)
        : m_length{length}, m_width{width}, m_height{height}
    {
        if(length <= 0.0 || width <= 0.0 || height <= 0.0)
            throw std::out_of_range("Zero or negative Box dimension.");
    }
    ```

- **2.派生自己的异常类**

    ```cpp
    class Trouble : public std::exception
    {
    public:
        explicit Trouble(std::string_view message = "There's a problem");
        const char* what() const noexcept override;

    private:
        std::string m_message;
    };
    ```

- 案例Ex16_09
    - Ex16_09

        ```cpp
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
        ```

    - Dimension_error.cppm

        ```cpp
        // Dimension_error.cppm
        export module dimension_error;

        import <stdexcept>;
        import <string>;

        export class DimensionError : public std::out_of_range
        {
        public:
            explicit DimensionError(double value)
                : std::out_of_range{"Zero or negative dimension: " 
                    + std::to_string(value)}, m_value{value} {}

            double getValue() const noexcept { return m_value; }

        private:
            double m_value;
        };
        ```

    - Box.cppm

        ```cpp
        // Box.cppm
        export module box;

        import <algorithm>;
        import dimension_error;

        export class Box
        {
        public:
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height}
            {
                if (length <= 0.0 || width <= 0.0 || height <= 0.0)
                    throw DimensionError{std::min({length, width, height})};
            }

            double volume() const { return m_length * m_width * m_height; }

        private:
            double m_length{1.0}, m_width{1.0}, m_height{1.0};
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        box1 volume is 6 
        Exception caught in main(): Zero or negative dimension: -2.000000  
        ```

        ---
- 当抛出异常时，总是抛出对象而不是基本类型，并且这些对象的类型总是应该直接或间接派生于std::exception

## 16.10 本章小结

&emsp;&emsp;异常是 C++ 编程的一个组成部分。有几个运算符会抛出异常，它们大都用于标准库中，以警示错误。因此，即使不打算定义自己的异常类，掌握它们的工作原理也是非常重要的。本章的要点如下：

- 异常是用于在程序中警示错误的对象。
- 可能抛出异常的代码通常包含在 try 块中，try 块可以检测并处理程序中的异常。
- 处理 try 块中所抛出异常的代码往往放在该 try 块后面的一个或多个 catch 块中。
- try 块及其 catch 块可以嵌套在另一个 try 块中。
- 参数为基类类型的 catch 块可以捕获派生类类型的异常。
- 参数为省略号的 catch 块可以捕获任意类型的异常。
- 如果异常没有被任何 catch 块捕获，就调用 std::terminate() 函数，该函数会立即终止程序的执行。
- 每个资源，包括动态分配的内存，总是应该通过 RAII 对象来获取和释放。这意味着在现代 C++ 代码中，通常不应该再使用关键字 new 和 delete。
- 标准库提供了多种 RAII 类型，应该一贯使用它们；读者已经知道了其中的一些类型，如 std::unique_ptr<>、shared_ptr<> 和 vector<>。
- 函数的 noexcept 限定符表示，该函数不抛出异常。如果 noexcept 函数抛出了一个异常，但是自己没有捕获，就会调用 std::terminate()。
- 即使析构函数没有显式指定 noexcept 限定符，编译器也总是会生成一个。这意味着绝不允许异常离开析构函数，否则将触发 std::terminate()。
- 标准库在 `<stdexcept>` 模板中定义了一组标准异常类型，它们派生自 `<exception>` 模块中定义的 std::exception 类。

## 16.1 练习

1. 第1题

    - Exer16_01.cpp

        ```cpp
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

            std::cout << "Curveball exception thrown " << exceptionCount 
                        << " times out of "<< number << ".\n";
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
        ```

    - CurveBall.cppm

        ```cpp
        // Curveball.cppm
        export module curveball;

        import <exception>;

        export class CurveBall : public std::exception
        {
        public:
            const char* what() const noexcept override
            {
                return "Curveball exception";
            }
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Curveball exception thrown 245 times out of 1000.
        ```

        ---

2. 第2题

    - Exer16_02.cpp

        ```cpp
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
        ```

    - CurveBall.cppm

        ```cpp
        // CurveBall.cppm
        export module curveball;

        import <exception>;

        export class CurveBall : public std::exception
        {
        public:
            const char* what() const noexcept override
            {
                return "Curveball exception";
            }
        };
        ```

    - TooManyExceptions.cppm

        ```cpp
        // TooManyExceptions.cppm
        export module too_many_exception;

        import <exception>;
        import <string>;

        export class TooManyExceptions : public std::exception
        {
        public:
            explicit TooManyExceptions(size_t howMany)
                : m_howMany{howMany}, m_message{"Too many exceptions occurred: "
                    + std::to_string(m_howMany)} {}

            const char* what() const noexcept override
            {
                return m_message.c_str();
            }

            size_t howMany() const noexcept
            {
                return m_howMany;
            }

        private:
            std::string m_message;
            size_t m_howMany{};
        };
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        Curveball exception 
        Curveball exception
        Curveball exception
        Curveball exception
        Curveball exception
        Curveball exception
        Curveball exception
        Curveball exception
        Curveball exception
        Curveball exception
        Curveball exception
        弹窗报错:"abort() has been called"
        ```

        ---

3. 第3题
    - Exer16_03.cpp

        ```cpp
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
        ```

    - Box.cppm

        ```cpp
        // Box.cppm
        export module box;

        import <format>;
        import <ostream>;

        export class Box
        {
        public:
            Box() = default;
            Box(double length, double width, double height)
                : m_length{length}, m_width{width}, m_height{height} {}

            double volume() const
            {
                return m_length * m_width * m_height;
            }

            friend std::ostream& operator<<(std::ostream& out, const Box& box)
            {
                return out << std::format("Box({:.1f},{:.1f},{:.1f})", box.m_length
                            , box.m_width, box.m_height);
            }

        private:
            double m_length{1.0}, m_width{1.0}, m_height{1.0};
        };
        ```

    - RandomBoxes.cppm

        ```cpp
        // RandomBoxes.cppm
        export module box.random;

        import box;
        import <random>;
        import <functional>;
        import <memory>;

        auto createUniformPseudoRandomNumberGenerator(double max)
        {
            std::random_device seeder;
            std::default_random_engine generator{seeder()};
            std::uniform_real_distribution distribution{0.0, max};
            return std::bind(distribution, generator);
        }

        export Box randomBox()
        {
            const int dimLimit{100};
            static auto random{createUniformPseudoRandomNumberGenerator(dimLimit)};
            return Box{random(), random(), random()};
        }

        export auto randomSharedBox()
        {
            return std::make_shared<Box>(randomBox());
        }

        ```

    - Truckload.cppm

        ```cpp
        // Truckload.cppm
        export module truckload;
        import box;

        import <memory>;
        import <vector>;
        import <ostream>;

        export using SharedBox = std::shared_ptr<Box>;

        export class Truckload
        {
        public:
            Truckload() = default;

            Truckload(SharedBox box);
            Truckload(const std::vector<SharedBox>& boxes);
            Truckload(const Truckload& src);
            Truckload& operator=(const Truckload& other);

            ~Truckload();

            class Iterator;

            Iterator getIterator() const;

            void addBox(SharedBox box);
            bool removeBox(SharedBox box);

            SharedBox& operator[](size_t index) const;

        private:
            class Package;

            Package* m_head{};
            Package* m_tail{};
        };
        ```

    - Truckload.cpp

        ```cpp
        // Truckload.cpp
        module truckload;

        import <iostream>;
        import <stdexcept>;
        import <string>;

        class Truckload::Package
        {
        public:
            SharedBox m_box;
            Package* m_next;

            Package(SharedBox box) : m_box{box}, m_next{nullptr} {}
            ~Package() { delete m_next; }
        };

        class Truckload::Iterator
        {
        public:
            Iterator(Package* head) : m_head{head}, m_current{nullptr} {}

            SharedBox getFirstBox();
            SharedBox getNextBox();

        private:
            Package* m_head;
            Package* m_current;
        };

        Truckload::Truckload(SharedBox box)
        {
            m_head = m_tail = new Package{box};
        }

        Truckload::Truckload(const std::vector<SharedBox>& boxes)
        {
            for (const auto& box : boxes)
                addBox(box);
        }

        Truckload::Truckload(const Truckload& src)
        {
            for (Package* package{src.m_head}; package; package = package->m_next)
                addBox(package->m_box);
        }

        Truckload& Truckload::operator=(const Truckload& other)
        {
            if (&other != this)
            {
                delete m_head;
                m_head = m_tail = nullptr;

                for (Package* package{other.m_head}; package; package = package->m_next)
                    addBox(package->m_box);
            }

            return *this;
        }

        Truckload::~Truckload()
        {
            delete m_head;
        }

        Truckload::Iterator Truckload::getIterator() const { return Iterator{m_head}; }

        SharedBox Truckload::Iterator::getFirstBox()
        {
            m_current = m_head;
            return m_current ? m_current->m_box : nullptr;
        }

        SharedBox Truckload::Iterator::getNextBox()
        {
            if (!m_current)
                return getFirstBox();

            m_current = m_current->m_next;

            return m_current ? m_current->m_box : nullptr;
        }

        void Truckload::addBox(SharedBox box)
        {
            auto package{new Package{box}};

            if (m_tail)
                m_tail->m_next = package;
            else
                m_head = package;

            m_tail = package;
        }

        bool Truckload::removeBox(SharedBox boxToRemove)
        {
            Package* previous{nullptr};
            Package* current{m_head};

            while (current)
            {
                if (current->m_box == boxToRemove)
                {
                    if (previous)
                        previous->m_next = current->m_next;

                    if (current == m_head)
                        m_head = current->m_next;

                    if (current == m_tail)
                        m_tail = previous;

                    current->m_next = nullptr;
                    delete current;

                    return true;
                }

                previous = current;
                current  = current->m_next;
            }

            return false;
        }

        SharedBox& Truckload::operator[](size_t index) const
        {
            size_t count{};
            for (Package* package{m_head}; package; package = package->m_next)
            {
                if (count++ == index)
                    return package->m_box;
            }

            throw std::out_of_range{"Index too large: " + std::to_string(index)};
        }

        std::ostream& operator<<(std::ostream& stream, const Truckload& load)
        {
            size_t count{};
            auto iterator{load.getIterator()};
            for (auto box{iterator.getFirstBox()}; box; box = iterator.getNextBox())
            {
                std::cout << *box << ' ';
                if (!(++count % 4))
                    std::cout << std::endl;
            }
            if (count % 4)
                std::cout << std::endl;
            return stream;
        }
        ```

        以上程序运行结果如下：

        ---

        ```cpp
        The truckload contains the following boxes: 
        Box(51.2,35.1,72.6)
        Box(96.9,11.9,85.4)
        Box(33.8,0.1,75.6)
        Box(33.0,61.0,67.9)
        Box(36.4,23.5,78.9)
        Box(75.5,92.3,24.0)
        Box(82.2,88.2,39.1)
        Box(6.5,61.8,16.8)
        Box(28.9,97.6,89.8)
        Box(37.4,13.1,92.6)
        Box(60.3,3.9,26.9)
        Box(19.0,65.3,84.6)
        Box(49.1,27.0,84.1)
        Box(30.2,74.1,27.1)
        Box(36.1,45.5,97.5)
        Box(92.5,6.3,77.2)
        Box(28.2,22.7,16.6)
        Box(81.9,72.9,42.0)
        Box(45.8,55.3,27.0)
        Box(80.4,70.2,34.0)
        Oops: Index too large: 20
        ```

        ---
