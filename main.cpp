#include <iostream>


#include "I_View.h"

int main() {

    auto view = create_view();


    while (view->start()) {

    }

    std::cout << "END" << std::endl;

    return 0;
}
