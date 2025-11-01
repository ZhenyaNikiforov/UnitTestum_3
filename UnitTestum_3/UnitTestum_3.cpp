#include <iostream>
#include "extended_array.h"
#include <typeinfo>
using namespace std;

template <typename T>
void testumCheckSum(ExtArray<T>& array)
{
    try
    {
        int sum = array.checkSum();
        cout << sum << endl;
    }
    catch (const std::invalid_argument& e) //-- если массив не bool и не int;
    {
        std::cout << e.what() << '\n';
    }
    catch (const std::logic_error& e) //-- если массив не 0 и не 1;
    {
        std::cout << e.what() << '\n';
    }
    catch (const std::exception& e) //-- соломку подстилаем;
    {
        std::cout << e.what() << '\n';
    }
}

int main()
{
    ExtArray<double> a{ 1.2, 1.3, 1.4 }; //-- типа duoble;
    testumCheckSum(a);

    ExtArray<int> b{ 1, 1, 1 }; //-- типа int;
    testumCheckSum(b);

    ExtArray<bool> c{ true, false, true, false }; //-- типа bool;
    testumCheckSum(c);

    ExtArray<int> d{ 1, 1, 2 }; //-- типа int, но не 0 и не 1;
    testumCheckSum(d);

    return 0;
}
