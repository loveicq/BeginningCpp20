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