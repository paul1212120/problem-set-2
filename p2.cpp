#include <fstream>
#include <queue>

using namespace std;
ifstream f("p2.in");
ofstream g("p2.out");

int main() {
    int N, M, K, x, y, i, j, arie_optima = 0,
        val_min, val_max, arie, poz, minim, maxim;
    f>>N>>M>>K;  // citim liniile, coloanele si maximul de diferenta K
    int matr[N][M];  // matrice declarata fara structura vector
    // pentru ca salveaza timp
    queue<pair<int, int>> q;  // queue-ul pentru bfs
    pair<int, int> coordonate;

    for (i = 0; i < N; ++i)
        for (j = 0; j < M; ++j) f>>matr[i][j];

    for (i = 0; i < N; ++i)
        for (j = 0; j < M; ++j) {
            int visited[N*M] = {0};  // ca in lab-uri
            // facem un vector de verificare a casutelor in care am ajuns
            val_min = matr[i][j]; val_max = matr[i][j];
            // initial avem doar o casuta, deci minimul = maximuk
            visited[i * M + j] = 1;
            arie = 0;
            q.push({i, j});  // incepem bfs-ul pe fiecare casuta din suprafata

            while (!q.empty()) {
                coordonate = q.front();
                x = coordonate.first; y = coordonate.second;
                arie++;
                q.pop();

                // verificam dupa pozitiile unde se poate parcurge, intai in jos
                if (x + 1 <= N - 1 && visited[(x + 1) * M + y] == 0) {
                    poz = matr[x + 1][y];
                    minim = min(poz, val_min); maxim = max(poz, val_max);
                    // cautam un min si max nou
                    if (K >= maxim - minim) {
                        // daca ne incadram in diferenta K putem actualiza
                        val_min = minim; val_max = maxim;
                        visited[(x + 1) * M + y] = 1;
                        q.push({x + 1, y});
                        // putem sa continuam sa extindem aria
                    }
                }
                // verificam in dreapta, acelasi lucru
                if (y + 1 <= M - 1 && visited[x * M + (y + 1)] == 0) {
                    poz = matr[x][y + 1];
                    minim = min(poz, val_min); maxim = max(poz, val_max);
                    if (K >= maxim - minim) {
                        val_min = minim; val_max = maxim;
                        visited[x * M + (y + 1)] = 1;
                        q.push({x, y + 1});
                    }
                }
                // verificare deasupra
                if (x - 1 >= 0 && visited[(x - 1) * M + y] == 0) {
                    poz = matr[x - 1][y];
                    minim = min(poz, val_min); maxim = max(poz, val_max);
                    if (K >= maxim - minim) {
                        val_min = minim; val_max = maxim;
                        visited[(x - 1) * M + y] = 1;
                        q.push({x - 1, y});
                    }
                }
                // verificare stanga
                if (y - 1 >= 0 && visited[x * M + (y - 1)] == 0) {
                    poz = matr[x][y - 1];
                    minim = min(poz, val_min); maxim = max(poz, val_max);
                    if (K >= maxim - minim) {
                        val_min = minim; val_max = maxim;
                        visited[x * M + (y - 1)] = 1;
                        q.push({x, y - 1});
                    }
                }
            }
            // daca gasim o noua suprafata de casute mai mare, o actualizam
            arie_optima = max(arie_optima, arie);
        }
    // printam aria maximala in fisier
    g<<arie_optima;
}
