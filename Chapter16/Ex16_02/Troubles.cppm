// Troubles.cppm
export module troubles;

import <string_view>;
import <string>;

export class Trouble
{
public:
    explicit Trouble(std::string_view message = "There's a problem") : m_message{message} {}

    std::string_view what() const { return m_message; }

private:
    std::string m_message;
};