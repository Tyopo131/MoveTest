#include <iostream>
#include <ostream>
#include <utility>

class Resource {
    std::pair<int, int> values;
public:
    Resource(std::pair<int, int> pair) : values(std::move(pair)) {}
    Resource(const Resource&) = default;
    Resource(Resource&&) = default;
    const std::pair<int, int>& getValues() const {
        return values;
    }
};
class Worker {
protected:
    Resource* resource;
    int mode;
public:
    Worker(int resource1, int resource2, int mode) : mode(mode) {
        resource = new Resource(std::pair(resource1, resource2));
    }
    Worker(Worker&& other) noexcept{
        resource = other.resource;
        mode = other.mode;
        other.resource = nullptr;
        other.mode = -1;
    }
    Worker(const Worker& other) {
        mode = other.mode;
        resource = new Resource(*other.resource);
    }
    ~Worker() {
        if (resource) delete resource;
    }
    int getMode() const { return mode; }
    std::pair<int, int> getResourceValues() const { return resource->getValues(); }
};
std::ostream& operator<<(std::ostream& stream, const Worker& worker) noexcept {
    if (worker.getMode() == -1) {
        stream << "Invalid";
        return stream;
    }
    auto resourceValues = worker.getResourceValues();
    stream << "Vals:" << resourceValues.first << "-" << resourceValues.second
           << ",Mode:" << worker.getMode();
    return stream;
}


int main() {
    Worker worker(42, 87000, 0);
    Worker worker2(std::move(worker));
    std::cout << worker << "\n" << worker2 << "\n";
}
