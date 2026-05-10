/**
 * @file main.cpp
 * @brief Program pro výpočet konvexního obalu a délky oplocení pro lesní správu
 * @author Pavel Košnar - KOS0445
 * @date 10.5.2026
 */

/**
 * @mainpage Projekt: Lesní karanténa
 * @section intro_sec Úvod
 * Tento program slouží k automatizaci plánování oplocení pro oblasti zasažené 
 * chorobou dřevin. Cílem je minimalizovat náklady na stavbu plotu nalezením 
 * nejkratšího spojitého a nezkříženého oplocení (konvexního obalu)
 * @section algo_sec Použitý algoritmus
 * Program implementuje **Andrewův algoritmus (Monotone Chain)** se složitostí O(n * log n)
 * 
 * Algoritmus je rozdělen na dvě části:
 * - Výpočet dolního obalu
 * - Výpočet horního obalu
 * @section usage_sec Spuštění
 * 1. Připravit soubor se souřadnicemi stromů.
 * 2. Kompilace: g++ -g std=c++11 main.cpp -o main
 * 3. Spuštění bez parametrů (je potřeba mít soubor trees.txt ve stejné složce): ./main
 * 4. Spuštění s parametrem: ./main [soubor]
 * 5. Do terminálu se vypíše seznam rohových sloupů a celková délka plotu
 * @section src_sec Zdroje
 * - Andrew's monotone chain convex hull algorithm: https://en.wikibooks.org/wiki/Algorithm_Implementation/Geometry/Convex_hull/Monotone_chain
 * - Doxygen manual: https://www.doxygen.nl/manual/index.html
 * - Google Gemini
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;

/**
 * @struct Point
 * @brief Reprezentuje bod ve 2D prostoru
 */
struct Point {
    double x; ///< Souřadnice X
    double y; ///< Souřadnice Y
    int id;   ///< Původní ID stromu (t0, t1, ...)

    /**
     * @brief Operátor pro lexikografické řazení bodů
     * @param p Druhý bod k porovnání
     * @return True, pokud je tento bod "menší" (primárně vlevo, sekundárně dole)
     */
    bool operator<(const Point& p) const {
        return x < p.x || (x == p.x && y < p.y);
    }
};

/**
 * @brief Vypočítá 2D vektorový součin (cross product)
 * @param a Referenční bod (původ)
 * @param b První vektorový bod
 * @param c Druhý vektorový bod
 * @return Kladná hodnota pro levotočivou zatáčku, záporná pro pravotočivou, 0 pro přímku
 */
double cross(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

/**
 * @brief Vypočítá euklidovskou vzdálenost mezi dvěma body
 * * Používá standardní vzorec pro vzdálenost ve 2D: sqrt((x2-x1)^2 + (y2-y1)^2)
 * @param a První bod
 * @param b Druhý bod
 * @return Vzdálenost jako hodnota typu double
 */
double get_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

/**
 * @brief Hlavní funkce programu
 * 1. Načtení souřadnic ze souboru "trees.txt"
 * 2. Výpočet konvexního obalu pomocí Andrewova algoritmu (Monotone Chain)
 * 3. Výpis identifikátorů rohových stromů v protisměru hodinových ručiček
 * 4. Výpočet a výpis celkové délky oplocení
 * @param argc Počet argumentů
 * @param argv Pole argumentů
 * @return Návratový kód 0 při úspěšném dokončení
 */
int main(int argc, char* argv[]) {
    if (argc > 2) {
        cerr << "Chyba: Prilis mnoho parametru. Pouziti: program [soubor]" << endl;
        return 1;
    }
        
    if (argc == 2) {
        if (freopen(argv[1], "r", stdin) == nullptr) {
            cerr << "Chyba: Soubor '" << argv[1] << "' nelze otevrit." << endl;
            return 1;
        }
    } else if (freopen("trees.txt", "r", stdin) == nullptr) {
        cerr << "Chyba: Nelze otevrit soubor trees.txt" << endl;
        return 1;
    }

    vector<Point> pts, hull;
    double x, y;
    int id = 0;

    // Načtení bodů
    while (cin >> x >> y) {
        pts.push_back({x, y, id++});
    }
    
    // Pro vytvoření obalu jsou potřeba alespoň 3 body
    if (pts.size() < 3)
        return 0;

    // Seřazení bodů od nejmenšího po největšího
    sort(pts.begin(), pts.end());

    // Monotone Chain - Dolní část
    for (const auto& p : pts) {
        while (hull.size() >= 2 && cross(hull[hull.size()-2], hull.back(), p) <= 0) {
            hull.pop_back();
        }
        hull.push_back(p);
    }

    // Monotone Chain - Horní část
    size_t lower_limit = hull.size();
    for (int i = (int)pts.size() - 2; i >= 0; i--) {
        while (hull.size() > lower_limit && cross(hull[hull.size()-2], hull.back(), pts[i]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }

    // Odstranění duplicitního prvního bodu
    hull.pop_back(); 

    // Výpis obalu stromů
    for (size_t i = 0; i < hull.size(); i++) {
        cout << "t" << hull[i].id << (i == hull.size() - 1 ? "" : ", ");
    }
    cout << endl;

    // Výpočet celkového obvodu obalu
    double total_length = 0;
    size_t n = hull.size();

    for (size_t i = 0; i < n; ++i) {
        total_length += get_distance(hull[i], hull[(i + 1) % n]);
    }

    cout << fixed << setprecision(2); // Nastavení výpisu na 2 desetinná místa
    cout << "Celkova delka oploceni: " << total_length << " jednotek." << endl;

    return 0;
}