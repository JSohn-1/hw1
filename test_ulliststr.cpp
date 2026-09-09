#include <string>
#include <vector>
#include <iostream>
#include <sstream>

#include "ulliststr.h"

int main(int argc, char* argv[])
{
    ULListStr *list = new ULListStr();

    list->push_back("First item");
    list->push_front("Second item");

    std::cout << list->get(0) << std::endl;
    std::cout << list->front() << std::endl;

    std::cout << list->get(1) << std::endl;
    std::cout << list->back() << std::endl;

    list->push_back("Third item");
    list->push_front("Fourth item");

    std::cout << list->get(0) << std::endl;
    std::cout << list->get(1) << std::endl;
    std::cout << list->get(2) << std::endl;
    std::cout << list->get(3) << std::endl;

    std::cout << list->front() << std::endl;
    std::cout << list->back() << std::endl;

    list->pop_back();
    std::cout << list->back() << std::endl;

    list->pop_front();
    std::cout << list->front() << std::endl;

    list->pop_back();
    std::cout << list->back() << std::endl;

    list->pop_front();

    list->push_back("Fifth item");
    std::cout << list->get(0) << std::endl;
    std::cout << list->front() << std::endl;
    std::cout << list->back() << std::endl;

    list->push_front("Sixth item");
    std::cout << list->get(0) << std::endl;
    std::cout << list->get(1) << std::endl;

    list->pop_front();
    list->pop_back();

    delete list;

    return 0;
}