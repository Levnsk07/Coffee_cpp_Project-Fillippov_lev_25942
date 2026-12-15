#ifndef COFFEE_CPP_PROJECT_V1_DAO_H
#define COFFEE_CPP_PROJECT_V1_DAO_H

#include <vector>
#include "I_DataBase.h"
#include <memory>

class DAO {
private:
    // static I_DataBase& getRepo();

public:

    // DAO() = delete; // Запрещаем создание экземпляров фасада

virtual ~DAO() = default;
    virtual std::vector<Food> getFoodList() = 0;
    virtual std::vector<Order> getOrders() = 0;
    virtual int makeNewOrder(std::vector<Food> foodList)=0;
    virtual int orderStep(int ID) = 0;

};

std::unique_ptr<DAO> create_DB();


#endif //COFFEE_CPP_PROJECT_V1_DAO_H
