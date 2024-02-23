#ifndef GLOBALFUNCTION_H
#define GLOBALFUNCTION_H
#include <condition_variable>
#include "functional"
#include <sstream>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>


//template <typename T>
//T changeEndian(T& t){
//    T t1(t);
//    std::reverse((char*)&t1,(char*)&t1+sizeof(T));
//    return t1;
//}

void Stringsplit(const std::string& str, const std::string& split, std::vector<std::string>& res);



#endif // GLOBALFUNCTION_H
