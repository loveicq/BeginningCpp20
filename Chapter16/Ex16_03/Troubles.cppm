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