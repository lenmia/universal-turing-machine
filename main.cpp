#include <iostream>
#include <fstream>
#include <vector>
#include <string>
//#include <thread>
//#include <chrono>
#include <conio.h>

using namespace std;

struct taisykles {
    string esama_busena;      // esama busena
    char simbolis;            // skaitomas simbolis
    char naujas_simbolis;     // naujas simbolis
    char kryptis;             // kryptis L arba R
    string nauja_busena;      // nauja busena
};

int main(int argc, char* argv[])
{
   /* if (argc < 2) {
        cout << "Naudojimas: programa <failas.txt>\n";
        return 1;
    }*/

    ifstream failas(argv[1]);
    /*if (!failas) {
        cout << "Nepavyko atidaryti failo\n";
        return 1;
    }*/

    int kiek;
    string juosta;
    int galvutes_pozicija;

    failas >> kiek >> juosta >> galvutes_pozicija;

    vector <taisykles> programa;
    taisykles temp;

    while (failas >> temp.esama_busena >> temp.simbolis >> temp.naujas_simbolis >> temp.kryptis >> temp.nauja_busena)
    {
        programa.push_back(temp);
    }

    failas.close();

    string galvutes_busena = "0";
    bool veikia = true; //nustato ar masina veikia

    while (veikia) {   /// taisykliu vykdymas
        bool rasta = false; //nustato ar buvo rasta taisykle

        for (auto t : programa) {
            if (galvutes_busena == t.esama_busena && juosta[galvutes_pozicija] == t.simbolis)
            {
                // Vizualizacija
                system("cls");// nuvalo consoli

                cout << juosta << " | state: " << galvutes_busena
                     << "; symbol: " << t.simbolis << endl;
                //galvutes isvedimas
                for (int i = 0; i < galvutes_pozicija; i++)
                    cout << " ";
                cout << "^" << endl;

                //cout << flush;

                // Simbolio perrasymas
                juosta[galvutes_pozicija] = t.naujas_simbolis;

                // Busenos keitimas
                galvutes_busena = t.nauja_busena;

                // Galvutes judejimas
                if (t.kryptis == 'L') {
                    if (galvutes_pozicija == 0) {
                        juosta = 'N' + juosta;
                    } else {
                        galvutes_pozicija--;
                    }
                }

                if (t.kryptis == 'R') {
                    galvutes_pozicija++;
                    if (galvutes_pozicija >= juosta.size())
                        juosta += 'N';
                }

                rasta = true;

                //Galutine busena
                if (galvutes_busena == "H") {
                    cout << "Tiuringo masina sustojo (H)\n";
                    veikia = false;
                }

                break;
            }
        }

        //Jei nera taisykles
        if (!rasta) {
            cout << "Busenai \"" << galvutes_busena << "\" nera aprasytos taisykles. Programa sustabdyta.\n";
            break;
        }

        // Vartotojo stabdymas
        if (_kbhit()) {
            char c = _getch();
            if (c == ' ' || c == 27) {
                cout << "Masinos darbas sustabdytas vartotojo" << endl;
                break;
            }
        }

        // Sulëtinimas
        //this_thread::sleep_for(chrono::milliseconds(150));
    }

    cout << endl << "Galutine juosta: " << juosta << endl;
    return 0;
}
