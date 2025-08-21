#include <iostream>
#include "SqlSelectQueryBuilder.h"
#include <vector>
#include <map>

bool static_assert_(std::string a, std::string b) {
    if (a == b) {
        return true;
    }
    else {
        return false;
    }

};
  
int main()
{
    SQLSELECT::AdvancedSqlSelectQueryBuilder query_builder;
    query_builder.AddColumns({ "name", "phone" });
    query_builder.AddFrom("students");
    query_builder.SomeMethod("id>42"); // Добавляем условие id > 42
    // query_builder.SomeMethod("id>32"); // Добавляем условие id > 42

    std::cout << query_builder.BuildQuery() << std::endl;
    std::cout << "the result of the SELECT query collector: ";
    
    if (static_assert_(query_builder.BuildQuery(), "SELECT name, phone FROM students WHERE id>42;")) {
        std::cout << "TRUE";
    } else std::cout << "FALSE";
    
    
} 