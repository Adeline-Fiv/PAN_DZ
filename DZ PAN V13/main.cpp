#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// Як-40, вариант 13. Высота в м, скорость на сетке в км/ч.
const int H0 = 500, Hk = 6200, dH = 150;
const int V0 = 270, Vk = 770, dV = 10;
const double m0 = 13900, S = 70;    // начальная масса уже включает топливо
const double thrust = 1.10;         // доля номинальной тяги
const double rad = acos(-1.0) / 180;
const double rate = 1.25 * rad;     // угловая скорость входа в снижение
const double maxAngle = 20 * rad;   // предел наклона при снижении

using Table = vector<pair<double, double>>;
Table density, sound, gravity;

bool readAtmosphere() {
    ifstream file("atmosphere.csv");
    string header;
    getline(file, header);
    double h, rho, a, g;
    char sep;
    while (file >> h >> sep >> rho >> sep >> a >> sep >> g) {
        if (rho <= 0 || a <= 0 || g <= 0 || (!density.empty() && h <= density.back().first))
            return false;
        density.push_back({h, rho});
        sound.push_back({h, a});
        gravity.push_back({h, g});
    }
    return !density.empty() && density.front().first == 0 && density.back().first == 8000;
}

double value(const Table& table, double x) {
    if (x <= table.front().first) return table.front().second;
    for (size_t i = 1; i < table.size(); i++) {
        auto [x1, y1] = table[i];
        if (x <= x1) {
            auto [x0, y0] = table[i - 1];
            return y0 + (y1 - y0) * (x - x0) / (x1 - x0);
        }
    }
    return table.back().second;
}

// Границы полётной области и скоростная характеристика одного АИ-25.
const Table vMin = {{0,200}, {1000,205}, {2000,210}, {3000,220}, {4000,235},
    {5000,265}, {6000,300}, {6500,335}, {7000,400}, {7200,440}, {7300,460}, {7350,480}, {7400,500}};
const Table vMax = {{0,630}, {1000,690}, {2000,745}, {3000,790}, {4000,820},
    {5000,850}, {6000,850}, {6500,825}, {7000,775}, {7200,740}, {7300,712}, {7350,680}, {7400,620}};
const Table engine = {{0,1110}, {100,1010}, {200,920}, {300,850}, {400,795}, {500,765}, {600,740}};

bool allowed(double h, double v) {
    return h >= 0 && h <= 8000 && h <= vMax.back().first
        && v >= value(vMin, h) && v <= value(vMax, h);
}

// Поляры. Строки соответствуют числам Маха, столбцы — Cy от 0 до 0.6.
double drag(double M, double cy) {
    const double mach[] = {0.2, 0.4, 0.6, 0.7};
    const double cx[4][7] = {
        {0.0250, 0.0240, 0.0245, 0.0265, 0.0295, 0.0335, 0.0390},
        {0.0265, 0.0255, 0.0260, 0.0275, 0.0305, 0.0350, 0.0405},
        {0.0285, 0.0275, 0.0275, 0.0290, 0.0320, 0.0370, 0.0440},
        {0.0320, 0.0305, 0.0310, 0.0340, 0.0400, 0.0490, 0.0610}
    };
    int i = 0;
    while (i < 2 && M > mach[i + 1]) i++;
    double col = clamp(cy, 0.0, 0.6) * 10;
    int j = min(int(col), 5);
    double x = col - j;
    double y = (M - mach[i]) / (mach[i + 1] - mach[i]);
    double a = cx[i][j] + x * (cx[i][j + 1] - cx[i][j]);
    double b = cx[i + 1][j] + x * (cx[i + 1][j + 1] - cx[i + 1][j]);
    double result = a + y * (b - a);
    if (cy > 0.6) result += 0.065 * (cy * cy - 0.36);
    return result;
}

struct Point {
    double h = 0, v = 0;
    double t = 0, fuel = 0, L = 0;
    double theta = 0, omega = 0;    // угол траектории и его производная, рад и рад/с
    char step = '-';    // S — старт, A/B/C/D — переход, прочерк — нет пути
    int parent = 0;     // номер варианта в предыдущем узле
};

struct Forces {
    double P, X, alpha, flow, g;
    double excess() const { return P * cos(alpha) - X; }
};

Forces forces(double h, double v, double m, double theta, double omega = 0) {
    double u = v / 3.6;
    double g = value(gravity, h);
    double M = u / value(sound, h);
    double qS = 0.5 * value(density, h) * u * u * S;

    // Режим 2. На 6000 м при 550 км/ч номинальная тяга одного двигателя 530 кгс.
    double x = h / 6000;
    double Pkg = 3 * thrust * value(engine, v) * (1 - x + x * 530 / value(engine, 550));
    double P = Pkg * 9.80665;
    double cp = 0.560 + x * (0.781 - 0.560);

    // Угол атаки из уравнения движения по нормали к траектории.
    double slope = 0.083 + 0.017 * clamp((M - 0.2) / 0.3, 0.0, 1.0);
    double alpha = 0, cy = 0;
    for (int i = 0; i < 6; i++) {
        cy = (m * (g * cos(theta) + u * omega) - P * sin(alpha)) / qS;
        alpha = cy / slope * rad;
    }
    return {P, qS * drag(M, cy), alpha, Pkg * cp / 3600, g};
}

// Шаг по сетке. Время определяется по силам в середине участка.
Point segment(const Point& a, int dh, int dv, char type) {
    Point b{a.h + dh, a.v + dv};
    double h = a.h + dh / 2.0, v = a.v + dv / 2.0;
    double u = v / 3.6, dt = 0, theta = 0, used = 0;
    double m = m0 - a.fuel;

    // Из продольного уравнения с sin(theta) = dh / (u * dt).
    // На каждой итерации уточняем массу в середине шага.
    for (int i = 0; i < 15; i++) {
        double midMass = m - used / 2;
        Forces f = forces(h, v, midMass, theta);
        if (f.excess() <= 0) return b;
        double prev = dt;
        dt = midMass * (dv / 3.6 + f.g * dh / u) / f.excess();
        used = f.flow * dt;
        if (used >= m || u * dt < dh) return b;
        theta = asin(dh / (u * dt));
        if (abs(dt - prev) < 1e-8) break;
        if (i == 14) return b;
    }
    if (forces(a.h, a.v, m, theta).excess() <= 0 ||
        forces(b.h, b.v, m - used, theta).excess() <= 0) return b;
    b.t = a.t + dt;
    b.fuel = a.fuel + used;
    b.L = a.L + u * dt * cos(theta);
    b.theta = theta;
    b.step = type;
    return b;
}

using Path = vector<Point>;

// Шаг метода средней точки. В точке r берём производные для шага из a.
Point advance(const Point& a, const Point& r, double dt, double omega) {
    double m = m0 - r.fuel;
    double u = r.v / 3.6;
    Forces f = forces(r.h, r.v, m, r.theta, omega);
    double acc = f.excess() / m - f.g * sin(r.theta);

    Point b = a;
    b.t += dt;
    b.v += 3.6 * acc * dt;
    b.h += u * sin(r.theta) * dt;
    b.L += u * cos(r.theta) * dt;
    b.fuel += f.flow * dt;
    b.theta += omega * dt;
    b.omega = omega;
    b.step = 'D';
    return b;
}

// D. Плавно входим в снижение и сохраняем выбранный угол.
// В таблицу заносим только точки очередного прироста скорости на 10 км/ч.
Path descent(Point p, double angle, double dtMax) {
    Path path;
    int speed = int(p.v) + dV;
    while (speed <= Vk) {
        double dt = dtMax, omega = 0;
        if (p.theta > -angle + 1e-10) {
            omega = -rate;
            dt = min(dt, (p.theta + angle) / rate);
        }
        Point mid = advance(p, p, dt / 2, omega);
        Point next = advance(p, mid, dt, omega);
        if (next.v <= p.v || !allowed(next.h, next.v)) return {};
        if (next.v >= speed) {
            // Доля последнего шага до пересечения заданной скорости.
            double part = (speed - p.v) / (next.v - p.v);
            path.push_back(advance(p, mid, dt * part, omega));
            speed += dV;
        }
        if (next.h < Hk && speed <= Vk) return {};
        p = next;
    }
    if (path.back().h < Hk) return {};
    return path;
}

// Подбираем угол, при котором 770 км/ч набираются как раз на 6200 м.
Path finish(const Point& p, double dtMax) {
    double lo = 0, hi = maxAngle;
    Path best = descent(p, hi, dtMax);
    if (best.empty()) return {};
    // Если нужная высота пройдена слишком рано, увеличиваем угол снижения.
    for (int i = 0; i < 36; i++) {
        double angle = (lo + hi) / 2;
        Path trial = descent(p, angle, dtMax);
        if (trial.empty()) lo = angle;
        else {
            hi = angle;
            best = trial;
        }
    }
    if (abs(best.back().h - Hk) > 0.001) return {};
    return best;
}

// Динамическое программирование Беллмана по высоте и скорости.
Path solve(bool byFuel) {
    const int keep = 64;
    int nh = (int(vMax.back().first) - H0) / dH;
    int nv = (Vk - V0) / dV;
    auto cost = [byFuel](const Point& p) { return byFuel ? p.fuel : p.t; };
    auto better = [&](const Point& a, const Point& b) { return cost(a) < cost(b); };

    // К одному узлу можно прийти с разной оставшейся массой.
    // Сохраняем несколько лучших вариантов, массу не округляем.
    using Cell = vector<Point>;
    vector<vector<Cell>> grid(nh + 1, vector<Cell>(nv + 1));
    Point start{H0, V0};
    start.step = 'S';
    grid[0][0].push_back(start);

    for (int i = 0; i <= nh; i++) {
        for (int j = 0; j <= nv; j++) {
            if (!allowed(H0 + i * dH, V0 + j * dV)) continue;
            Cell& cell = grid[i][j];
            auto consider = [&](int di, int dj, char type) {
                if (i < di || j < dj) return;
                const Cell& prev = grid[i - di][j - dj];
                for (int k = 0; k < int(prev.size()); k++) {
                    Point p = segment(prev[k], di * dH, dj * dV, type);
                    if (p.step == '-') continue;
                    p.parent = k;
                    cell.push_back(p);
                }
            };
            consider(0, 1, 'A');   // разгон
            consider(1, 0, 'B');   // набор
            consider(1, 1, 'C');   // набор с разгоном
            sort(cell.begin(), cell.end(), better);
            if (cell.size() > keep) cell.resize(keep);
        }
    }

    // Сначала рассматриваем выход в цель только по сетке A, B, C.
    int targetRow = (Hk - H0) / dH;
    int row = targetRow, col = nv, k = 0;
    double best = grid[row][col].empty() ? INFINITY : cost(grid[row][col][0]);
    Point turn;

    // Из горизонтального полёта выше цели можно перейти к снижению D.
    for (int i = targetRow + 1; i <= nh; i++) {
        for (int j = 0; j < nv - 1; j++) {
            if (!allowed(H0 + i * dH, V0 + (j + 1) * dV)) continue;
            const Cell& cell = grid[i][j];
            for (int n = 0; n < int(cell.size()); n++) {
                Point p = segment(cell[n], 0, dV, 'A');
                if (p.step == '-' || cost(p) >= best) continue;
                Path d = finish(p, 0.1);
                if (d.empty() || cost(d.back()) >= best) continue;
                best = cost(d.back());
                row = i;
                col = j;
                k = n;
                turn = p;
            }
        }
    }

    // Восстанавливаем путь от выбранной точки к старту.
    if (grid[row][col].empty()) return {};
    Path path;
    while (true) {
        Point p = grid[row][col][k];
        path.push_back(p);
        if (p.step == 'S') break;
        if (p.step == 'B' || p.step == 'C') row--;
        if (p.step == 'A' || p.step == 'C') col--;
        k = p.parent;
    }
    reverse(path.begin(), path.end());
    if (turn.step == 'A') {
        // Для таблицы уточняем снижение с меньшим шагом интегрирования.
        path.push_back(turn);
        Path d = finish(turn, 0.005);
        if (d.empty()) return {};
        path.insert(path.end(), d.begin(), d.end());
    }
    return path;
}

bool save(const Path& path, string name, ofstream& summary) {
    ofstream out(name + ".csv");
    if (!out) return false;
    out << "step,mode,H_m,V_kmh,dH_m,dV_kmh,t_s,dt_s,G_kg,dG_kg,m_kg,L_km,"
           "alpha_deg,theta_deg,P_N,X_N\n";
    out << fixed << setprecision(6);
    Point prev = path.front();
    double top = H0;
    int i = 0;
    for (const Point& p : path) {
        Forces f = forces(p.h, p.v, m0 - p.fuel, p.theta, p.omega);
        out << i++ << ',' << p.step << ',' << p.h << ',' << lround(p.v) << ','
            << p.h - prev.h << ',' << lround(p.v - prev.v) << ','
            << p.t << ',' << p.t - prev.t << ',' << p.fuel << ',' << p.fuel - prev.fuel
            << ',' << m0 - p.fuel << ',' << p.L / 1000 << ',' << f.alpha / rad << ','
            << p.theta / rad << ',' << f.P << ',' << f.X << '\n';
        prev = p;
        top = max(top, p.h);
    }
    const Point& p = path.back();
    summary << name << ',' << path.size() - 1 << ',' << p.h << ',' << lround(p.v) << ',' << top
            << ',' << p.t << ',' << p.fuel << ',' << m0 - p.fuel << ',' << p.L / 1000 << '\n';
    cout << fixed << setprecision(2) << name << ": " << p.h << " m, " << p.v
         << " km/h, " << p.t << " s, " << p.fuel << " kg, " << p.L / 1000 << " km\n";
    out.close();
    return out.good();
}

int main() {
    if (!allowed(H0, V0) || !allowed(Hk, Vk) || Hk < H0 || Vk < V0 ||
        (Hk - H0) % dH != 0 || (Vk - V0) % dV != 0) {
        cerr << "Check flight limits and grid steps\n";
        return 1;
    }
    if (!readAtmosphere()) {
        cerr << "Check atmosphere.csv\n";
        return 1;
    }
    Path timePath = solve(false);
    Path fuelPath = solve(true);
    if (timePath.empty() || fuelPath.empty()) {
        cerr << "No route to the target\n";
        return 1;
    }
    ofstream summary("summary.csv");
    summary << "criterion,steps,H_m,V_kmh,Hmax_m,t_s,G_kg,m_kg,L_km\n" << fixed << setprecision(6);
    if (!summary || !save(timePath, "time", summary) || !save(fuelPath, "fuel", summary)) {
        cerr << "Cannot write CSV files\n";
        return 1;
    }
    return 0;
}
