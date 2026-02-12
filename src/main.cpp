#include <iostream>
#include "SparseVector.hpp"

using namespace std;


int main()
{
    SparseVector Beispiel = SparseVector(10);
    Beispiel.set(1, 50);
    Beispiel.set(4, 4);
    Beispiel.set(7, 15);
    auto Bei = Beispiel;
    Bei.set(4, 10);
    for(auto i : Beispiel.getAll()) cout << "Ja " << i.first << " " << i.second << endl;
    cout << "----------" << endl;
    for(auto i : Bei.getAll()) cout << "Ja " << i.first << " " << i.second << endl;
    SparseVector Neu = Beispiel - Bei;
    cout << "----------" << endl;
    for(auto i : Neu.getAll()) cout << "Ja " << i.first << " " << i.second << endl;
    cout << "----------" << endl;
    for(auto i : Beispiel.getAll()) cout << "Ja " << i.first << " " << i.second << endl;
    cout << "----------" << endl;
    for(auto i : Bei.getAll()) cout << "Ja " << i.first << " " << i.second << endl;

    return 0;
}
    