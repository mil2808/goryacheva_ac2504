#pragma once
#include <unordered_map>
#include <set>
#include <vector>
#include "Pipe.h"
#include "CS.h"
class gts
{
private:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, CS> stations;

    void showAllPipes() const;
    void showAllCS() const;
    void showPipes(const std::set<int>& ids) const;
    void showCS(const std::set<int>& ids) const;

    void showAllPipes() const;
    void showAllCS() const;
    void showPipes(const std::set<int>& ids) const;
    void showCS(const std::set<int>& ids) const;

    std::set<int> allPipes() const;
    std::set<int> selectPipes() const;
    std::set<int> chooseSubset(const std::set<int>& ids) const;

    void changeRepair(const std::set<int>& ids);
    void removePipe(int id);
    void removePipes(const std::set<int>& ids);

    bool sortStations(std::vector<int>& order) const;
    bool hasCycle() const;

public:
    void addPipe();
    void addCS();
    void showAll() const;
    void editPipe();
    void editCS();
    void deletePipe();
    void deleteCS();
    void searchPipes() const;
    void searchCS() const;
    void batchPipes();

    void connect();
    void disconnectPipe();
    void showNetwork() const;
    void topologicalSort() const;

    void save() const;
    void load();
};

