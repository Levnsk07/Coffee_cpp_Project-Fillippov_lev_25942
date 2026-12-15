#ifndef COFFEE_CPP_PROJECT_V1_WX_VIEW_H
#define COFFEE_CPP_PROJECT_V1_WX_VIEW_H

#include "FoodService.h"
#include "OrderService.h"
#include "I_View.h"

class Wx_view : public I_View {
private:
    FoodService foodService;
    OrderService orderService;

public:
    int start() override;
};

#endif //COFFEE_CPP_PROJECT_V1_WX_VIEW_H
