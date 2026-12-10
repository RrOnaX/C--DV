#include <iostream>
int twice(int x){return 2*x;}
int decrease(int x){return x-10;}
int square(int x){return x*x;}
int main(){int mode{},x{};std::cin>>mode>>x;
int (*action)(int) = nullptr;
if (mode == 1) action = twice;
else if (mode == 2) action = decrease;
else if (mode == 3) action = square;

if (action) std::cout << action(x);
else std::cout << "Invalid";
}
