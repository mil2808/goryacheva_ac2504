#include "Pipe.h"
#include "utils.h"
using namespace std;

int Pipe::next_id = 1;

bool Pipe::isValidDiam(int value)
{
    return value == 500 || value == 700 || value == 1000 || value == 1400;
}

int Pipe::inputDiam()
{
    while (true)
    {
        int value = inputint("Diameter in mm (500, 700, 1000, 1400): ", 1);
        if (isValidDiam(value)) return value;
        cout << "Diameter must be 500, 700, 1000 or 1400.\n";
    }
}

void Pipe::input(int fixed_diam)
{
    id = next_id++;     
    name = inputstring("Name: ");
    length = inputdouble("Length in km: ");
    diam = fixed_diam != 0 ? fixed_diam : inputint("Diameter in mm: ", 1);
    repair = inputyesno("Is it under repair?");
}

void Pipe::show() const
{
    cout << "Pipe id: " << id << "\n";
    cout << "Name pipe: " << name << "\n";
    cout << "Length: " << length << "\n";
    cout << "Diameter: " << diam << "\n";
    cout << "In repair: " << (repair ? "yes" : "no") << "\n";
    if (isConnected())
        cout << "Connection: CS " << in_cs << " -> CS " << out_cs << "\n";
    else
        cout << "Connection: free\n";
}

void Pipe::save(ostream& out) const
{
    out << id << "\n";
    out << name << "\n";
    out << length << "\n";
    out << diam << "\n";
    out << repair << "\n";
    out << in_cs << "\n";
    out << out_cs << "\n";

}

bool Pipe::load(istream& in)
{
    in >> id;
    in.ignore(1000, '\n');
    getline(in, name);
    in >> length >> diam >> repair;
    if (id >= next_id) next_id = id + 1;
    return !in.fail();
}