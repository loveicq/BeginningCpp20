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

- 在一个try块中可以嵌套另一个try块。每个try块都有自己的一组catch块来处理该try块中抛出的异常。try块的catch块只能处理该try块中抛出的异常，如图16-5所示  
    ![图16-5 嵌套的try块](../Images/image16_5.drawio.png)

## 16.3 用类对象作为异常

- 可以把任意类型的类对象作为抛出的异常
- 通常要定义一个特殊的异常类来表示某种类型的问题
- 案例Ex16_02
