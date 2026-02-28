#include "HashTable.h"

#include <iostream>
#include <Windows.h>
#include <fstream>

static int HashCode(const std::string& key)
{
    int hash = 0;

    int length = static_cast<int>(key.size());
    for (int index = 0; index < length; index++)
    {
        hash = hash * 31 + key[index];
    }

    return abs(hash);
}

HashTable::HashTable()
{
}

HashTable::~HashTable()
{
    // 메모리 정리
    for (int index = 0;index < bucketSize;index++)
    {
        if (buckets[index].empty())
        {
            continue;
        }

        for (auto& node : buckets[index])
        {
            delete node;
            node = nullptr;
        }

        buckets[index].clear();
    }
}

void HashTable::ReadItemData(std::string filename)
{
    std::cout << "저장된 아이템 정보를 불러옵니다..\n";

    // 파일 로드
    std::string path = "../Resources/" + filename;
    std::ifstream file(path);

    // 예외 처리
    if (!file.is_open())
    {
        std::cout << "파일 로드 오류..\n";
        __debugbreak();
    }

    std::string line;

    // 첫 줄은 아무 처리도 하지 않고 넘어감
    getline(file, line);

    // 한 줄씩 읽기
    while (getline(file, line))
    {
        // 개행 문자 처리
        size_t rPos = line.find('\r');
        if (rPos != std::string::npos)
        {
            line.erase(rPos);
        }

        // 빈 줄이면 스킵
        if (line.empty())
        {
            continue;
        }

        // CSV 파싱 (쉼표 기준 분리)
        std::vector<std::string> row;
        size_t start = 0;
        size_t end = 0;

        // start 인덱스부터 ',' 찾기
        while ((end = line.find(',', start)) != std::string::npos)
        {
            row.emplace_back(line.substr(start, end - start));
            start = end + 1;
        }

        // 마지막 데이터 추가
        row.emplace_back(line.substr(start));

        // HashTable에 삽입
        Add(row[0], row[1], stoi(row[2]));
    }

    // 파일 닫기
    file.close();

    std::cout << "아이템 정보를 전부 저장했습니다.\n";

    DWORD delay = static_cast<DWORD>(1.0f * 1000);
    Sleep(delay);
}

void HashTable::StartHashTable()
{
    ReadItemData("ItemData.csv");
    system("cls");

    std::string order = "";

    while (1)
    {
        std::cout << "수행할 명령을 입력하세요\n";
        std::cout << "add name type value : 아이템 정보를 저장합니다. \n"
            << "find name : 아이템 정보를 검색합니다. \n"
            << "remove name : 아이템 정보를 삭제합니다. \n"
            << "list : 현재 저장한 모든 아이템 정보를 출력합니다. \n"
            << "quit : 프로그램을 종료합니다\n";

        std::cout << "명령 : ";
        std::cin >> order;

        std::string name;
        if (order == "add")
        {
            std::string type;
            int value;
            std::cin >> name >> type >> value;

            std::cout << "------------------------------\n";
            Add(name, type, value);
        }
        else if (order == "find")
        {
            std::cin >> name;

            std::cout << "------------------------------\n";
            Find(name);
        }
        else if (order == "remove")
        {
            std::cin >> name;

            std::cout << "------------------------------\n";
            Remove(name);
        }
        else if (order == "list")
        {
            std::cout << "------------------------------\n";
            List();
        }
        else if (order == "quit")
        {
            system("cls");

            std::cout << "\n프로그램을 종료합니다..\n";
            DWORD delay = static_cast<DWORD>(1.0f * 1000);
            Sleep(delay);
            break;
        }
        else
        {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);
            std::cout << "\n!!!!!!!!! Invalid Order : " << order << "!!!!!!!!!\n";
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),
                FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        }

        DWORD delay = static_cast<DWORD>(1.0f * 1000);
        Sleep(delay);
        std::cout << "\n";
    }
}

void HashTable::Add(const std::string& name, const std::string& type, const int value)
{
    int bucketIndex = HashCode(name) % bucketSize;

    Node* outNode = nullptr;
    // 중복된 이름 삽입 허용 안함
    if (FindNodeInBucket(bucketIndex, name, outNode))
    {
        std::cout << "중복된 이름 (" << name << ") 삽입은 허용되지 않습니다!\n";
        return;
    }

    Node* newNode = new Node(name, type, value);
    buckets[bucketIndex].emplace_back(newNode);
}

bool HashTable::Find(const std::string& name, int bucketIndex)
{
    if (bucketIndex == -1)
    {
        bucketIndex = HashCode(name) % bucketSize;
    }

    Node* outNode = nullptr;
    if (!FindNodeInBucket(bucketIndex, name, outNode))
    {
        std::cout << "아이템 이름 " << name << " 이 해시테이블에 없습니다!\n";
        return false;
    }

    ShowNodeData(*outNode);
    return true;
}

bool HashTable::Remove(const std::string& name)
{
    int bucketIndex = HashCode(name) % bucketSize;

    Node* outNode = nullptr;
    if (!FindNodeInBucket(bucketIndex, name, outNode))
    {
        std::cout << "아이템 이름 " << name << " 이 해시테이블에 없습니다!\n";
        return false;
    }

    auto iterator = std::find(buckets[bucketIndex].begin(), buckets[bucketIndex].end(), outNode);
    buckets[bucketIndex].erase(iterator);
    delete outNode;
    outNode = nullptr;

    std::cout << "아이템 " << name << " 의 정보를 삭제했습니다!\n";

    return true;
}

void HashTable::List()
{
    std::cout << "현재 해시테이블에 저장된 모든 아이템 정보를 출력합니다!\n";

    for (int index = 0;index < bucketSize;index++)
    {
        if (buckets[index].empty())
        {
            continue;
        }

        for (auto& node : buckets[index])
        {
            ShowNodeData(*node);
        }
    }
}

void HashTable::ShowNodeData(const Node& node)
{
    std::cout << "아이템 이름 : " << node.name << ", 아이템 타입 : "
        << node.type << ", 아이템 가치 : " << node.value << "\n";
}

bool HashTable::FindNodeInBucket(const int bucketIndex, const std::string& name, Node*& outNode)
{
    if (buckets[bucketIndex].empty())
    {
        return false;
    }

    for (auto& node : buckets[bucketIndex])
    {
        if (node->name == name)
        {
            outNode = node;
            return true;
        }
    }

    return false;
}
