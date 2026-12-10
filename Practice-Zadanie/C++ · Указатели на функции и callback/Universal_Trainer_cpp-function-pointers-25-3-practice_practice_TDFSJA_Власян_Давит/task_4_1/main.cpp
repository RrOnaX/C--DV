#include <iostream>
int smaller(int a,int b){return a<b?a:b;}
int larger(int a,int b){return a>b?a:b;}
int distance(int a,int b){return a>b?a-b:b-a;}
int (*selectOp(int mode))(int,int){
if (mode == 1) return smaller;
if (mode == 2) return larger;
if (mode == 3) return distance;
    return nullptr;
}
int main(){int mode{},a{},b{};std::cin>>mode>>a>>b;
int (*op)(int, int) = select0p(mode);
std:cout << op(a, b);
}
