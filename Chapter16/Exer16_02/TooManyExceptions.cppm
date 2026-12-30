// TooManyExceptions.cppm
export module too_many_exception;

import <exception>;
import <string>;

export class TooManyExceptions : public std::exception
{
public:
    explicit TooManyExceptions(size_t howMany)
        : m_howMany{howMany}, m_message{"Too many exceptions occurred: " + std::to_string(m_howMany)} {}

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