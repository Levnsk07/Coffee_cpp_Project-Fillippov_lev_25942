#ifndef COFFEE_CPP_PROJECT_V1_REPO_SQL_H
#define COFFEE_CPP_PROJECT_V1_REPO_SQL_H

#include <string>
#include <vector>
#include <memory>
#include <sqlite3.h>
#include "DAO.h"

class Repo_SQL : public DAO {
private:
    sqlite3* db_ = nullptr;
    std::string dbPath_;

    void initTables();
    void executeSimpleSQL(const std::string& sql);

public:
    explicit Repo_SQL(const std::string& dbPath = "base.db");
    ~Repo_SQL() override;

    Repo_SQL(const Repo_SQL&) = delete;
    Repo_SQL& operator=(const Repo_SQL&) = delete;

    std::vector<Food> getFoodList() override;
    std::vector<Order> getOrders() override;
    int makeNewOrder(std::vector<Food> foodList) override;
    int orderStep(int ID) override;
};

#endif //COFFEE_CPP_PROJECT_V1_REPO_SQL_H
