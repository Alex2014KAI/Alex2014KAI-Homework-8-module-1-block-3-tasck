#pragma once
#include <iostream>
#include <vector>
#include <map>

namespace SQLSELECT {

	class Map {
	public:
		std::string nameColumn_;
		std::string value_;
		Map(std::string nameColumn, std::string value): nameColumn_(nameColumn), value_(value){};

	};

	class Table {
	public:
		std::string nameTable_;
		std::vector<std::string> nameColumn_;
		std::vector<Map> map_;

	};

	class SqlSelectQueryBuilder
	{
	protected:
		Table table_;
	public:
		SqlSelectQueryBuilder& AddColumn(std::string nameColumn) {
			table_.nameColumn_.push_back(nameColumn);
			return *this;
		};

		SqlSelectQueryBuilder& AddFrom(std::string nameTable) {
			table_.nameTable_ = nameTable;
			return *this;
		};

		SqlSelectQueryBuilder& AddWhere(std::string nameColumn, std::string value) {
			Map map(nameColumn, value);
			table_.map_.push_back(map);
			return *this;
		};

		SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept {
			for (auto It = kv.begin(); It != kv.end(); It++) {
				Map map(It->first, It->second);
				table_.map_.push_back(map);
			};
			return *this;
		};

		SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept {
			for (auto It = columns.begin(); It != columns.end(); It++) {
				table_.nameColumn_.push_back(*It);
			};
			return *this;
		};

		virtual std::string BuildQuery() {
			std::string SQL_query;
			SQL_query = "SELECT ";
			if (table_.nameColumn_.empty()) {
				SQL_query += "* ";
			}
			else {
				for (auto It = table_.nameColumn_.begin(); It != table_.nameColumn_.end(); It++) {
					SQL_query += *It;
					SQL_query += ", ";
				};
				SQL_query.resize(SQL_query.size() - 2);
			};
			SQL_query += " FROM " + table_.nameTable_ + " WHERE ";
			if (table_.map_.empty()) {
				SQL_query = "ERROR. No search condition!";
				return SQL_query;
			}
			else {
				if (table_.map_.size() == 1) {
					SQL_query += table_.map_[0].nameColumn_ + "=" + table_.map_[0].value_ + ";";
					return SQL_query;
				}
				else {
					for (auto It = table_.map_.begin(); It != table_.map_.end(); It++) {
						SQL_query += (*It).nameColumn_ + "=" + (*It).value_ + " AND ";
					}
					SQL_query.resize(SQL_query.size() - 5);
					SQL_query += ";";
				}
			}

			return SQL_query;
		}
	};

	

	class AdvancedSqlSelectQueryBuilder : public SqlSelectQueryBuilder {
		std::vector<std::string> conditions;
	public:
		AdvancedSqlSelectQueryBuilder& SomeMethod(std::string condition) {
			conditions.push_back(condition);
			return *this;
		}

		std::string BuildQuery() override{
			std::string SQL_query;
			SQL_query = "SELECT ";
			if (table_.nameColumn_.empty()) {
				SQL_query += "* ";
			}
			else {
				for (auto It = table_.nameColumn_.begin(); It != table_.nameColumn_.end(); It++) {
					SQL_query += *It;
					SQL_query += ", ";
				};
				SQL_query.resize(SQL_query.size() - 2);
			};
			SQL_query += " FROM " + table_.nameTable_ + " WHERE ";
			if (table_.map_.empty() && conditions.empty()) {
				SQL_query = "ERROR. No search condition!";
				return SQL_query;
			}
			else {
				if (table_.map_.size() == 1) {
					SQL_query += table_.map_[0].nameColumn_ + "=" + table_.map_[0].value_ + ";";
					return SQL_query;
				}
				else {
					for (auto It = table_.map_.begin(); It != table_.map_.end(); It++) {
						SQL_query += (*It).nameColumn_ + "=" + (*It).value_ + " AND ";
					}

					if (conditions.empty()) {
						SQL_query.resize(SQL_query.size() - 5);
						SQL_query += ";";
						return SQL_query;
					}
					
					for (auto It = conditions.begin(); It != conditions.end(); It++) {
						SQL_query += *It + " AND ";
					}
					SQL_query.resize(SQL_query.size() - 5);
					SQL_query += ";";
				}
			}

			return SQL_query;
		}
	};
}


