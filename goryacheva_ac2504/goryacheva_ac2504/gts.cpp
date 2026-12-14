#include "GTS.h"
#include <iostream>
#include <fstream>
#include <utility>
#include "utils.h"
using namespace std;

namespace
{
    template<typename Obj, typename T>
    using Filter = bool(*)(const Obj& obj, T param);

    bool CheckByName(const Pipe& p, string param)
    {
        return p.getName().find(param) != string::npos;
    }

    bool CheckByRepair(const Pipe& p, bool param)
    {
        return p.isRepair() == param;
    }

    bool CheckFreeByDiam(const Pipe& p, int param)
    {
        return !p.isConnected() && p.getDiam() == param;
    }

    bool CheckCSByName(const CS& cs, string param)
    {
        return cs.getName().find(param) != string::npos;
    }

    bool CheckCSByPercent(const CS& cs, pair<int, int> range)
    {
        double percent = cs.unusedPercent();
        return percent >= range.first && percent <= range.second;
    }

    template<typename Obj, typename T>
    set<int> FindByFilter(const unordered_map<int, Obj>& objs, Filter<Obj, T> f, T param)
    {
        set<int> ids;
        for (const auto& item : objs)
            if (f(item.second, param)) ids.insert(item.first);
        return ids;
    }
}

void GTS::showAllPipes() const
{
    if (pipes.empty())
    {
        cout << "No pipes yet.\n";
        return;
    }
    for (const auto& item : pipes)
        item.second.show();
}

void GTS::showAllCS() const
{
    if (stations.empty())
    {
        cout << "No CS yet.\n";
        return;
    }
    for (const auto& item : stations)
        item.second.show();
}

void GTS::showPipes(const set<int>& ids) const
{
    for (int id : ids)
        pipes.at(id).show();
}

void GTS::showCS(const set<int>& ids) const
{
    for (int id : ids)
        stations.at(id).show();
}

int GTS::choosePipe() const
{
    if (pipes.empty())
    {
        cout << "No pipes yet.\n";
        return -1;
    }
    showAllPipes();
    int id = inputint("Enter pipe id: ", 1);
    if (!pipes.contains(id))
    {
        cout << "Pipe with this id not found.\n";
        return -1;
    }
    return id;
}

int GTS::chooseCS() const
{
    if (stations.empty())
    {
        cout << "No CS yet.\n";
        return -1;
    }
    showAllCS();
    int id = inputint("Enter CS id: ", 1);
    if (!stations.contains(id))
    {
        cout << "CS with this id not found.\n";
        return -1;
    }
    return id;
}

set<int> GTS::allPipes() const
{
    set<int> ids;
    for (const auto& item : pipes) ids.insert(item.first);
    return ids;
}

set<int> GTS::selectPipes() const
{
    cout << "1. All pipes\n";
    cout << "2. Pipes by name\n";
    cout << "3. Pipes by repair status\n";
    int filter = inputint("Choice: ", 1);

    set<int> ids;
    if (filter == 1) ids = allPipes();
    else if (filter == 2) ids = FindByFilter(pipes, CheckByName, inputstring("Name (or part of name): "));
    else if (filter == 3) ids = FindByFilter(pipes, CheckByRepair, inputyesno("Pipes in repair?"));
    else
    {
        cout << "Wrong choice.\n";
        return ids;
    }

    if (ids.empty())
        cout << "Nothing found.\n";
    return ids;
}

set<int> GTS::chooseSubset(const set<int>& ids) const
{
    cout << "1. Process all of them\n";
    cout << "2. Choose one by one\n";
    int mode = inputint("Choice: ", 1);

    if (mode == 1) return ids;

    set<int> chosen;
    if (mode != 2)
    {
        cout << "Wrong choice.\n";
        return chosen;
    }

    for (int id : ids)
    {
        pipes.at(id).show();
        if (inputyesno("Process this pipe?")) chosen.insert(id);
    }
    if (chosen.empty())
        cout << "Nothing selected.\n";
    return chosen;
}

void GTS::changeRepair(const set<int>& ids)
{
    bool new_repair = inputyesno("Set repair to");
    for (int id : ids)
        pipes.at(id).setRepair(new_repair);
    cout << "Done. Pipes changed: " << ids.size() << "\n";
}

bool GTS::removePipe(int id)
{
    Pipe& p = pipes.at(id);
    if (p.isConnected())
    {
        cout << "Pipe " << id << " is connected to CS " << p.getIn() << " -> CS " << p.getOut() << ".\n";

        if (!inputyesno("Disconnect and delete this pipe?"))
        {
            cout << "Deletion cancelled.\n";
            return false;
        }
        p.disconnect();
        cout << "Pipe disconnected.\n";
    }
    pipes.erase(id);
    return true;
}

void GTS::removePipes(const set<int>& ids)
{
    int deleted = 0;

    for (int id : ids)
        if (removePipe(id)) deleted++;
    cout << "Done. Pipes deleted: " << deleted << "\n";
}

bool GTS::sortStations(vector<int>& order) const
{
    unordered_map<int, vector<int>> graph;
    unordered_map<int, int> indegree;


    for (const auto& item : stations)
        indegree[item.first] = 0;

    for (const auto& item : pipes)
    {
        const Pipe& p = item.second;
        if (!p.isConnected()) continue;

        graph[p.getIn()].push_back(p.getOut());
        indegree[p.getOut()]++;

    }

    set<int> current_ready;

    for (const auto& item : indegree)
    {
        if (item.second == 0)
            current_ready.insert(item.first);
    }

    order.clear();

    while (!current_ready.empty())
    {
        set<int> next_ready;

        for (int v : current_ready)
        {
            order.push_back(v);

            for (int next : graph[v])
            {
                indegree[next]--;

                if (indegree[next] == 0)
                    next_ready.insert(next);
            }
        }

        current_ready = next_ready;
    }

    return order.size() == indegree.size();
}

bool GTS::hasCycle() const
{
    vector<int> order;
    return !sortStations(order);
}

void GTS::addPipe()
{
    cout << "\nEnter pipe data:\n";
    Pipe p;
    p.input();
    pipes.emplace(p.getId(), p);
    cout << "Pipe added. Id = " << p.getId() << "\n";
}

void GTS::addCS()
{
    cout << "\nEnter cs data:\n";
    CS cs;
    cs.input();
    stations.emplace(cs.getId(), cs);
    cout << "CS added. Id = " << cs.getId() << "\n";
}

void GTS::showAll() const
{
    showAllPipes();
    showAllCS();
}

void GTS::editPipe()
{
    int id = choosePipe();
    if (id == -1) return;

    cout << "Now in repair: " << (pipes.at(id).isRepair() ? "yes" : "no") << "\n";
    pipes.at(id).setRepair(inputyesno("Set to repair"));
    cout << "Done\n";
}

void GTS::editCS()
{
    int id = chooseCS();
    if (id == -1) return;

    cout << "1. Start a shop\n";
    cout << "2. Stop a shop\n";
    int choice = inputint("Choice: ", 1);

    if (choice == 1) stations.at(id).startShop();
    else if (choice == 2) stations.at(id).stopShop();
    else cout << "Wrong choice.\n";
}

void GTS::deletePipe()
{
    int id = choosePipe();
    if (id == -1) return;

    if (removePipe(id))
        cout << "Pipe deleted.\n";
}

void GTS::deleteCS()
{
    int id = chooseCS();
    if (id == -1) return;

    set<int> connected;

    for (auto& item : pipes)
    {
        const Pipe& p = item.second;
        if (p.isConnected()&&
            (p.getIn() == id || p.getOut() == id))
        {
            connected.insert(item.first);
        }
    }

    if (!connected.empty())
    {
        cout << "CS is connected by pipes:\n";
        showPipes(connected);

        if (!inputyesno("Disconnect all these pipes and delete CS?"))
        {
            cout << "Deletion cancelled.\n";
            return;
        }
        for (int pipe_id : connected)
        {
            pipes.at(pipe_id).disconnect();
            cout << "Pipe " << pipe_id << " disconnected.\n";
        }
    }
    stations.erase(id);
    cout << "CS deleted.\n";
}

void GTS::searchPipes() const
{
    cout << "1. Search by name\n";
    cout << "2. Search by repair status\n";
    int choice = inputint("Choice: ", 1);

    set<int> ids;
    if (choice == 1) ids = FindByFilter(pipes, CheckByName, inputstring("Name (or part of name): "));
    else if (choice == 2) ids = FindByFilter(pipes, CheckByRepair, inputyesno("Search pipes in repair?"));
    else
    {
        cout << "Wrong choice.\n";
        return;
    }

    if (ids.empty()) cout << "Nothing found.\n";
    else showPipes(ids);
}

void GTS::searchCS() const
{
    cout << "1. Search by name\n";
    cout << "2. Search by percent of unused shops\n";
    int choice = inputint("Choice: ", 1);

    set<int> ids;
    if (choice == 1) ids = FindByFilter(stations, CheckCSByName, inputstring("Name (or part of name): "));
    else if (choice == 2)
    {
        int from = inputpercent("Percent of unused shops from (0-100): ", 0);
        int to = inputpercent("Percent of unused shops to (" + to_string(from) + "-100): ", from);
        ids = FindByFilter(stations, CheckCSByPercent, make_pair(from, to));
    }
    else
    {
        cout << "Wrong choice.\n";
        return;
    }

    if (ids.empty()) cout << "Nothing found.\n";
    else showCS(ids);
}

void GTS::batchPipes()
{
    if (pipes.empty())
    {
        cout << "No pipes yet.\n";
        return;
    }

    set<int> found = selectPipes();
    if (found.empty()) return;

    set<int> chosen = chooseSubset(found);
    if (chosen.empty()) return;

    cout << "1. Change repair status\n";
    cout << "2. Delete\n";
    int action = inputint("Choice: ", 1);

    if (action == 1) changeRepair(chosen);
    else if (action == 2) removePipes(chosen);
    else cout << "Wrong choice.\n";
}

void GTS::connect()
{
    if (stations.size() < 2)
    {
        cout << "Need at least 2 CS to connect.\n";
        return;
    }

    showAllCS();

    int from = inputint("Entry CS id: ", 1);
    if (!stations.contains(from))
    {
        cout << "CS with this id not found.\n";
        return;
    }

    int to = inputint("Exit CS id: ", 1);
    if (!stations.contains(to))
    {
        cout << "CS with this id not found.\n";
        return;
    }

    if (from == to)
    {
        cout << "Entry and exit must be different CS.\n";
        return;
    }

    int diam = Pipe::inputDiam();
    set<int> free_pipes = FindByFilter(pipes, CheckFreeByDiam, diam);

    int pipe_id;
    if (!free_pipes.empty())
    {
        pipe_id = *free_pipes.begin();
        cout << "Free pipe found. Id = " << pipe_id << "\n";
    }
    else
    {
        cout << "No free pipe with this diameter. Enter new pipe data:\n";
        Pipe p;
        p.input(diam);
        pipe_id = p.getId();
        pipes.emplace(pipe_id, p);
    }

    pipes.at(pipe_id).connect(from, to);
    cout << "CS " << from << " connected to CS " << to << " by pipe " << pipe_id << ".\n";

    if (hasCycle())
        cout << "Warning: the network now has a cycle, topological sort is impossible.\n";
}

void GTS::disconnectPipe()
{
    int id = choosePipe();
    if (id == -1) return;

    Pipe& p = pipes.at(id);
    if (!p.isConnected())
    {
        cout << "Pipe is already free.\n";
        return;
    }

    cout << "Pipe " << id << " disconnected from CS " << p.getIn() << " -> CS " << p.getOut() << ".\n";
    p.disconnect();
}

void GTS::showNetwork() const
{
    bool empty = true;
    for (const auto& item : pipes)
    {
        const Pipe& p = item.second;
        if (!p.isConnected()) continue;
        empty = false;
        cout << "CS " << p.getIn() << " -> CS " << p.getOut()
            << " (pipe " << p.getId() << ", " << p.getDiam() << " mm)\n";
    }

    if (empty)
    {
        cout << "Network is empty.\n";
        return;
    }

    if (hasCycle())
        cout << "Warning: the network has a cycle.\n";
}

void GTS::topologicalSort() const
{
    vector<int> order;
    if (!sortStations(order))
    {
        cout << "Network has a cycle. Topological sort is impossible.\n";
        return;
    }

    if (order.empty())
    {
        cout << "Network is empty.\n";
        return;
    }

    cout << "Topological order of CS:\n";
    for (int id : order) cout << id << " ";
    cout << "\n";
}

void GTS::save() const
{
    if (pipes.empty() && stations.empty())
    {
        cout << "Nothing to save.\n";
        return;
    }

    string file_name = inputstring("File name to save: ");
    ofstream file(file_name);
    if (!file)
    {
        cout << "Cannot open file for writing.\n";
        return;
    }

    file << stations.size() << "\n";
    for (const auto& item : stations) item.second.save(file);
    file << pipes.size() << "\n";
    for (const auto& item : pipes) item.second.save(file);

    cout << "Saved to " << file_name << "\n";
}

void GTS::load()
{
    string file_name = inputstring("File name to load: ");
    ifstream file(file_name);
    if (!file)
    {
        cout << "File " << file_name << " not found.\n";
        return;
    }

    unordered_map<int, CS> new_stations;
    unordered_map<int, Pipe> new_pipes;
    int count = 0;

    file >> count;
    for (int i = 0; i < count && file; i++)
    {
        CS cs;
        if (!cs.load(file)) break;
        new_stations.emplace(cs.getId(), cs);
    }
    bool ok = !file.fail() && (int)new_stations.size() == count;

    if (ok)
    {
        count = 0;
        file >> count;
        for (int i = 0; i < count && file; i++)
        {
            Pipe p;
            if (!p.load(file)) break;
            new_pipes.emplace(p.getId(), p);
        }
        ok = !file.fail() && (int)new_pipes.size() == count;
    }

    if (ok)
    {
        for (const auto& item : new_pipes)
        {
            const Pipe& p = item.second;
            if (p.isConnected() && (!new_stations.contains(p.getIn()) || !new_stations.contains(p.getOut())))
                ok = false;
        }
    }

    if (!ok)
    {
        cout << "File is damaged or has wrong format.\n";
        return;
    }

    stations = new_stations;
    pipes = new_pipes;
    cout << "Loaded from " << file_name << "\n";
}