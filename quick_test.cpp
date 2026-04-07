#include src.hpp
#include <iostream>
int main(){
    fraction<int> a(2,6); // 1/3
    fraction<int> b = a ^ -1ll; // 3/1
    std::cout << a << n << b << n;
    fraction<int> c = a + fraction<int>(1,2); // 1/3 + 1/2 = 5/6
    std::cout << c << n;
    std::cout << (int)(a < c) << n;
    try {
        fraction<int> z; // 0/1
        auto t = z ^ -2ll;
        (void)t;
    } catch(const std::exception &e){
        std::cout << e.what() << n;
    }
}
