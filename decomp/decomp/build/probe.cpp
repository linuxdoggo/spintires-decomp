#include <vector>
#include <string>
extern "C" void take(const std::string&);
__declspec(noinline) void f(std::vector<std::string>& v, unsigned idx) {
    take(v[idx]);
}
