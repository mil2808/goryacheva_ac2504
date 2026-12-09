#include <iostream>
#include "GTS.h"
#include "utils.h"
using namespace std;

void menu()
{
    cout << "\n1. add pipe\n";
    cout << "2. add cs\n";
    cout << "3. view all objects\n";
    cout << "4. edit pipe\n";
    cout << "5. edit cs\n";
    cout << "6. delete pipe\n";
    cout << "7. delete cs\n";
    cout << "8. search pipes\n";
    cout << "9. search cs\n";
    cout << "10. batch edit pipes\n";
    cout << "11. connect cs by pipe\n";
    cout << "12. disconnect pipe\n";
    cout << "13. show network\n";
    cout << "14. topological sort\n";
    cout << "15. save\n";
    cout << "16. load\n";
    cout << "0. exit\n";
}

int main()
{
    GTS gts;

    while (true)
    {
        menu();
        int option = inputint("\nSelect one of the menu items: ", 0);

        if (option == 1) gts.addPipe();
        else if (option == 2) gts.addCS();
        else if (option == 3) gts.showAll();
        else if (option == 4) gts.editPipe();
        else if (option == 5) gts.editCS();
        else if (option == 6) gts.deletePipe();
        else if (option == 7) gts.deleteCS();
        else if (option == 8) gts.searchPipes();
        else if (option == 9) gts.searchCS();
        else if (option == 10) gts.batchPipes();
        else if (option == 11) gts.connect();
        else if (option == 12) gts.disconnectPipe();
        else if (option == 13) gts.showNetwork();
        else if (option == 14) gts.topologicalSort();
        else if (option == 15) gts.save();
        else if (option == 16) gts.load();
        else if (option == 0) break;
        else cout << "Wrong menu item.\n";
    }
    return 0;
}