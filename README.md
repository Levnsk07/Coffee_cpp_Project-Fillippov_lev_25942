# Coffee shop clent project
- C++ coffee shop management system built with a layered architecture (Presentation — Service — DAO — DTO).
- Documentation: [Project Documentation (PDF)](Docs/kursovaya_Final.pdf) 

## Build & Run

```bash
mkdir build
cmake -S . -B ./build
cmake --build ./build
./build/Coffee_cpp_Project_V1
```
>[!CAUTION]
> Dependencies: C++17 compiler, CMake 3.16+, SQLite3 (libsqlite3-dev), Raylib & Raygui (fetched automatically via CMake).

## Database Setup

Initialize the SQLite3 database (base.db) in the working directory before running the app:
```bash
sqlite3 base.db < createBD.sql
```
>[!Warning]
> DB file must be in the same dir, where program is starting 

## Class Relationships (Default Setup: Gui_ray + Repo_SQL)

![diagram.svg](Docs/diagram.svg)
<img src="Docs/diagram.svg" alt="diagram" width="600">

• View (I_View → Gui_ray): Renders UI via Raylib/Raygui and delegates actions to services (replaceable with Console_view).
• Service (FoodService, OrderService): Handles business logic and coordinates data flow.
• DAO (I_DataBase → Repo_SQL): Singleton SQLite3 repository executing SQL queries (replaceable with Stub_Data).
• DTO (Food, Order): Data models passed across all layers.