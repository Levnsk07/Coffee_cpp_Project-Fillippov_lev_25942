#include "Repo_SQL.h"
#include <stdexcept>
#include <filesystem>
#include <system_error>
#include <iterator>
#include  <vector>

Repo_SQL::Repo_SQL(const std::string& dbPath) : dbPath_(dbPath) {
    if (sqlite3_open(dbPath_.c_str(), &db_) != SQLITE_OK) {
        std::string err = db_ ? sqlite3_errmsg(db_) : "Unknown error";
        if (db_) sqlite3_close(db_);
        throw std::runtime_error("Failed to open database: " + err);
    }
    executeSimpleSQL("PRAGMA foreign_keys = ON;");
    initTables();
}

Repo_SQL::~Repo_SQL() {
    if (db_) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

void Repo_SQL::executeSimpleSQL(const std::string& sql) {
    char* errMsg = nullptr;
    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::string error = errMsg ? errMsg : "SQL execution error";
        sqlite3_free(errMsg);
        throw std::runtime_error("SQL error: " + error);
    }
}

void Repo_SQL::initTables() {
    const std::string sqlMenu = R"(
        CREATE TABLE IF NOT EXISTS menu (
            ID INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            price REAL NOT NULL,
            discount INTEGER NOT NULL DEFAULT 0
        );
    )";

    const std::string sqlOrders = R"(
        CREATE TABLE IF NOT EXISTS orders (
            ID INTEGER PRIMARY KEY AUTOINCREMENT,
            status INTEGER NOT NULL DEFAULT 1
        );
    )";

    const std::string sqlOrdersFood = R"(
        CREATE TABLE IF NOT EXISTS ordersFood (
            order_id INTEGER NOT NULL,
            food_id INTEGER NOT NULL,
            name TEXT NOT NULL,
            price REAL NOT NULL,
            discount INTEGER NOT NULL DEFAULT 0,
            FOREIGN KEY (order_id) REFERENCES orders(ID) ON DELETE CASCADE
        );
    )";

    executeSimpleSQL(sqlMenu);
    executeSimpleSQL(sqlOrders);
    executeSimpleSQL(sqlOrdersFood);
}

std::vector<Food> Repo_SQL::getFoodList() {
    std::vector<Food> list;
    const std::string sql = "SELECT ID, name, price, discount FROM menu;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error("Failed to prepare getFoodList query: " + std::string(sqlite3_errmsg(db_)));
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* rawName = sqlite3_column_text(stmt, 1);
        std::string name = rawName ? reinterpret_cast<const char*>(rawName) : "";
        double price = sqlite3_column_double(stmt, 2);
        int discount = sqlite3_column_int(stmt, 3);

        list.emplace_back(id, name, price, discount);
    }

    sqlite3_finalize(stmt);
    return list;
}

std::vector<Order> Repo_SQL::getOrders() {
    std::vector<Order> orders;
    const std::string sqlOrders = "SELECT ID, status FROM orders;";
    const std::string sqlFoods = "SELECT food_id, name, price, discount FROM ordersFood WHERE order_id = ?;";

    sqlite3_stmt* stmtOrders = nullptr;
    sqlite3_stmt* stmtFoods = nullptr;

    if (sqlite3_prepare_v2(db_, sqlOrders.c_str(), -1, &stmtOrders, nullptr) != SQLITE_OK) {
        throw std::runtime_error("Failed to prepare getOrders query: " + std::string(sqlite3_errmsg(db_)));
    }

    if (sqlite3_prepare_v2(db_, sqlFoods.c_str(), -1, &stmtFoods, nullptr) != SQLITE_OK) {
        sqlite3_finalize(stmtOrders);
        throw std::runtime_error("Failed to prepare ordersFood query: " + std::string(sqlite3_errmsg(db_)));
    }

    while (sqlite3_step(stmtOrders) == SQLITE_ROW) {
        int orderId = sqlite3_column_int(stmtOrders, 0);
        int dbStatus = sqlite3_column_int(stmtOrders, 1);

        std::vector<Food> orderFoods;
        sqlite3_bind_int(stmtFoods, 1, orderId);

        while (sqlite3_step(stmtFoods) == SQLITE_ROW) {
            int foodId = sqlite3_column_int(stmtFoods, 0);
            const unsigned char* rawName = sqlite3_column_text(stmtFoods, 1);
            std::string name = rawName ? reinterpret_cast<const char*>(rawName) : "";
            double price = sqlite3_column_double(stmtFoods, 2);
            int discount = sqlite3_column_int(stmtFoods, 3);

            orderFoods.emplace_back(foodId, name, price, discount);
        }

        sqlite3_reset(stmtFoods);
        sqlite3_clear_bindings(stmtFoods);

        if (dbStatus < 0 || dbStatus > 3) {
            dbStatus = 0;
        }

        orders.emplace_back(orderId, orderFoods, dbStatus);
    }

    sqlite3_finalize(stmtFoods);
    sqlite3_finalize(stmtOrders);
    return orders;
}

int Repo_SQL::makeNewOrder(std::vector<Food> foodList) {
    if (foodList.empty()) {
        return -1;
    }

    executeSimpleSQL("BEGIN TRANSACTION;");

    try {
        executeSimpleSQL("INSERT INTO orders (status) VALUES (1);");
        int newOrderId = static_cast<int>(sqlite3_last_insert_rowid(db_));

        const std::string sqlInsertFood =
            "INSERT INTO ordersFood (order_id, food_id, name, price, discount) VALUES (?, ?, ?, ?, ?);";

        sqlite3_stmt* stmtInsert = nullptr;

        if (sqlite3_prepare_v2(db_, sqlInsertFood.c_str(), -1, &stmtInsert, nullptr) != SQLITE_OK) {
            throw std::runtime_error("Failed to prepare makeNewOrder insert query: " + std::string(sqlite3_errmsg(db_)));
        }

        for (const auto& food : foodList) {
            sqlite3_bind_int(stmtInsert, 1, newOrderId);
            sqlite3_bind_int(stmtInsert, 2, food.getId());
            sqlite3_bind_text(stmtInsert, 3, food.getName().c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_double(stmtInsert, 4, food.getPrice());
            sqlite3_bind_int(stmtInsert, 5, food.getDiscount());

            if (sqlite3_step(stmtInsert) != SQLITE_DONE) {
                sqlite3_finalize(stmtInsert);
                throw std::runtime_error("Failed to insert item into ordersFood: " + std::string(sqlite3_errmsg(db_)));
            }

            sqlite3_reset(stmtInsert);
            sqlite3_clear_bindings(stmtInsert);
        }

        sqlite3_finalize(stmtInsert);
        executeSimpleSQL("COMMIT;");
        return newOrderId;

    } catch (...) {
        executeSimpleSQL("ROLLBACK;");
        throw;
    }
}

int Repo_SQL::orderStep(int ID) {
    const std::string sqlSelect = "SELECT status FROM orders WHERE ID = ?;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db_, sqlSelect.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error("Failed to prepare orderStep select query: " + std::string(sqlite3_errmsg(db_)));
    }

    sqlite3_bind_int(stmt, 1, ID);
    int currentStatus = -1;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        currentStatus = sqlite3_column_int(stmt, 0);
    }
    sqlite3_finalize(stmt);

    if (currentStatus == -1) {
        return -1;
    }

    int nextStatus = 0;
    switch (currentStatus) {
        case 1: nextStatus = 2; break;
        case 2: nextStatus = 3; break;
        case 3: nextStatus = 0; break;
        case 0:
        default: nextStatus = 0; break;
    }

    const std::string sqlUpdate = "UPDATE orders SET status = ? WHERE ID = ?;";
    if (sqlite3_prepare_v2(db_, sqlUpdate.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error("Failed to prepare orderStep update query: " + std::string(sqlite3_errmsg(db_)));
    }

    sqlite3_bind_int(stmt, 1, nextStatus);
    sqlite3_bind_int(stmt, 2, ID);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        return -1;
    }

    return nextStatus;
}

std::unique_ptr<DAO> create_DB() {
    std::error_code ec;
    auto exePath = std::filesystem::read_symlink("/proc/self/exe", ec);
    if (!ec) {
        auto dbPath = exePath.parent_path() / "base.db";
        return std::make_unique<Repo_SQL>(dbPath.string());
    }
    return std::make_unique<Repo_SQL>("base.db");
}
