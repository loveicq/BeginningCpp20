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
    const double& operator[](size_t index) const noexcept { return m_resource[index]; }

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