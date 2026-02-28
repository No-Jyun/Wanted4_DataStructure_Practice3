#pragma once

#include <string>

class Node
{
	friend class HashTable;

	Node(const std::string& name, const std::string& type, const int value)
		: name(name), type(type), value(value)
	{
	}

private:
	std::string name;
	std::string type;
	int value = 0;
};