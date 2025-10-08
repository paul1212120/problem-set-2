#include <fstream>
#include <vector>

using namespace std;
ifstream f("p1.in");
ofstream g("p1.out");
// zicea atentie cu litere mari in enunt si facem o verificare
#define MAX_MUCHII 1e6

int main() {
    int N, i, muchii_parc = 0;
    f>>N;  // citim numarul de noduri
    int verif[N] = {0};  // ca sa fie tot graful legat, trebuie sa trecem
    // prin noduri consecutive, adica daca avem o muchie de la 2-1
    // nu poate ca urmatoarea muchie sa fie 4-3, pentru ca am avea
    // doua grafuri separate
    vector<int> v(N + 1), capat_st, capat_dr;
    for (i = 1; i <= N; i++) {
        f>>v[i];  // vectorul de distante fata de sursa
        verif[v[i]]++;  // ne asiguram ca trecem prin toate
    }

    for (i = 2; i <= N; i++)
        if (v[i] == 0) {
            // daca avem inca un v = 0, inseamna ca avem 2 surse, deci pica
            // si afisam eroarea
            g<<-1;
            return 0;
        }
    // aici vedem care e distanta de la primul nod la ultimul, depth-ul maxim
    for (i = 1; i <= N; i++)
        if (v[i] > muchii_parc) muchii_parc = v[i];

    for (i = 1; i <= muchii_parc; i++)
        if (verif[i] == 0) {
            // ce am scris si mai sus, daca e 0 am avea doua grafuri nelegate
            // deci nici nu incercam sa facem alta parcurgere, pierdere de timp
            g<<-1;
            return 0;
        }
    // o matrice in care verificam nodul in care suntem pe prima pozitie
    // si nodurile la care putem sa plecam din el
    vector<vector<int>> grad_nod(muchii_parc + 1);
    for (i = 1; i <= N; i++) grad_nod[v[i]].push_back(i);

    for (i = 1; i <= muchii_parc; i++)
        for (int nod : grad_nod[i]) {
            // capatul din stanga e nodul din care incepe muchia
            capat_st.push_back(nod);
            // in capatul din dreapta punem parintele nodului
            // adica capatul din care a plecat muchia
            capat_dr.push_back(grad_nod[i - 1][0]);
        }

    if (capat_st.size() > MAX_MUCHII) {
        // alta verificare ca sa nu depasim maximul de muchii
        g<<-1;
        return 0;
    }
    // afisam muchiile din graful obtinut
    g<<N - 1<<endl;
    for (i = 0; i < N - 1; ++i) g<<capat_st[i]<<" "<<capat_dr[i]<<endl;
}
