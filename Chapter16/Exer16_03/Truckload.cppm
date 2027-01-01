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