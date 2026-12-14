#include <iostream>


#include "I_View.h"

int main() {

    auto view = create_view();


    while (view->start()) {

    }

    std::cout << "END" << std::endl;

    return 0;
}


/** TODO
 * - [ ] make SQL BD
 * - [X] add gui
 * - [X] create git repo
 *  - [ ] make dependencies list (like sqlite3-dev)
 * - [X] rewrite main CMakeList.txt
 */
