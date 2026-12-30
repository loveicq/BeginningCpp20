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