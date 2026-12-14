

#ifndef COFFEE_CPP_PROJECT_V1_DAO_H
#define COFFEE_CPP_PROJECT_V1_DAO_H

#include "I_DataBase.h"
#include <vector>
#include "Food.h"
#include "Order.h"

class DAO : public I_DataBase{


public:
    ~DAO() override = default;

    std::vector<Food> getFoodList() override;

    std::vector<Order> getOrders() override;

    int makeNewOrder(std::vector<Food> foodList) override;

    int orderStep(int orderID);
};


#endif //COFFEE_CPP_PROJECT_V1_DAO_H
