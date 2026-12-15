
#ifndef COFFEE_CPP_PROJECT_V1_I_VIEW_H
#define COFFEE_CPP_PROJECT_V1_I_VIEW_H

#include <memory>

class I_View {
public:

   // I_View() {
   //     create_view();
   // }

    virtual ~I_View() = default;
    virtual int start() = 0;
};

std::unique_ptr<I_View> create_view();

#endif //COFFEE_CPP_PROJECT_V1_I_VIEW_H
