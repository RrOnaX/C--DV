#include <iostream>
int main(){
    int a[6]{};
    for(int& x:a) std::cin>>x;
    int pos{},value{}; std::cin>>pos>>value;
    if (pos >= 1 && pos <= 6) {
       int* p = a + (pos - 1);
       *p = value;
    } else {
       std::cout << "Invalid\n";
    }
    int firstSum=0, secondSum=0;
    for (const int* q = a; q != a + 6; ++q) {
        if (q < a + 3) {
          firstSum += *q;
     } else {
        secondSum += *q;
     }
}
std::cout << firstSum << " " << secondSum;}