#pragma once

#include "Node.h"
#include <vector>

class HashTable
{
public:
	HashTable();
	~HashTable();

	void ReadItemData(std::string filename);

	void StartHashTable();

	void Add(const std::string& name, const std::string& type, const int value);

	bool Find(const std::string& name, int bucketIndex = -1);

	bool Remove(const std::string& name);

	void List();

private:
	void ShowNodeData(const Node& node);

	bool FindNodeInBucket(const int bucketIndex, const std::string& name, Node*& outNode);

private:
	static const int bucketSize = 19;

	std::vector<Node*> buckets[bucketSize];
};

