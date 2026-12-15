#include "DAO.h"

#ifdef USE_SQL_REPO
    #include "Repo_SQL.h"
#else
    #include "Stub_Data.h"
#endif

I_DataBase& DAO::getRepo() {
#ifdef USE_SQL_REPO
    return Repo_SQL::getInstance();
#else
    static Stub_Data instance;
    return instance;
#endif
}

std::vector<Food> DAO::getFoodList() {
    return getRepo().getFoodList();
}

std::vector<Order> DAO::getOrders() {
    return getRepo().getOrders();
}

int DAO::makeNewOrder(const std::vector<Food>& foodList) {
    return getRepo().makeNewOrder(foodList);
}
