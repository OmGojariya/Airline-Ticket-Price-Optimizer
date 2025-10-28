#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#include <limits>
#include <climits>
#include <ctime>
#include <cstdlib>
#include <cstdio>

using namespace std;

struct Flight
{
    string id;
    string src;
    string dst;
    string date;
    int price;
    int durationMins;
    string airline;
};

static vector<string> split(const string &s, char delim)
{
    vector<string> out;
    string cur;
    for (char c : s)
    {
        if (c == delim)
        {
            out.push_back(cur);
            cur.clear();
        }
        else
            cur.push_back(c);
    }
    out.push_back(cur);
    return out;
}

static string trim(const string &s)
{
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos)
        return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

vector<Flight> load_csv(const string &filename)
{
    ifstream fin(filename);
    vector<Flight> flights;
    if (!fin.is_open())
        return flights;
    string line;
    getline(fin, line);
    while (getline(fin, line))
    {
        if (trim(line).empty())
            continue;
        auto cols = split(line, ',');
        if (cols.size() < 7)
            continue;
        Flight f;
        f.id = trim(cols[0]);
        f.src = trim(cols[1]);
        f.dst = trim(cols[2]);
        f.date = trim(cols[3]);
        f.price = stoi(trim(cols[4]));
        f.durationMins = stoi(trim(cols[5]));
        f.airline = trim(cols[6]);
        flights.push_back(f);
    }
    return flights;
}

void write_sample_csv(const string &filename)
{
    ofstream fout(filename);
    fout << "id,src,dst,date,price,duration,airline\n";
    vector<string> cities = {"Ahmedabad", "Mumbai", "Delhi", "Bengaluru", "Chennai", "Kolkata"};
    vector<string> airlines = {"Indigo", "AirAsia", "AirIndia", "SpiceJet", "Vistara", "GoAir"};
    int id = 100;
    vector<string> dates;

    for (int d = 0; d < 14; ++d)
    {
        int day = 1 + d;
        char buf[20];
        sprintf(buf, "2025-11-%02d", day);
        dates.push_back(string(buf));
    }

    for (auto &src : cities)
    {
        for (auto &dst : cities)
        {
            if (src != dst)
            {
                for (auto &date : dates)
                {
                    for (auto &air : airlines)
                    {
                        int base = 2500 + (int)((src[0] + dst[0]) % 1500);
                        int dayNum = stoi(date.substr(8, 2));
                        int dateVariance = (dayNum % 7 == 0 || dayNum % 7 == 6) ? 500 : 0;
                        int noise = rand() % 300 - 150;
                        int price = max(1200, base + dateVariance + noise);
                        int duration = 60 + (rand() % 180);
                        fout << "F" << id++ << "," << src << "," << dst << "," << date << "," << price << "," << duration << "," << air << "\n";
                    }
                }
            }
        }
    }
    fout.close();
}

struct TrendResult
{
    int minPrice;
    int minIndex;
    int startIdx, endIdx;
};

TrendResult findMinDivideConquer(const vector<int> &arr, int l, int r)
{
    if (l == r)
        return {arr[l], l, l, r};
    int m = (l + r) / 2;
    auto left = findMinDivideConquer(arr, l, m);
    auto right = findMinDivideConquer(arr, m + 1, r);
    if (left.minPrice <= right.minPrice)
    {
        return {left.minPrice, left.minIndex, left.startIdx, left.endIdx};
    }
    else
        return {right.minPrice, right.minIndex, right.startIdx, right.endIdx};
}

TrendResult analyze_price_trend(const vector<Flight> &seq)
{
    vector<int> prices;
    for (auto &f : seq)
        prices.push_back(f.price);
    if (prices.empty())
        return {INT_MAX, -1, -1, -1};
    return findMinDivideConquer(prices, 0, (int)prices.size() - 1);
}

const int INF = 1e9;

pair<int, vector<int>> tsp_bitmask_dp(const vector<vector<int>> &cost)
{
    int n = cost.size();
    int FULL = (1 << n);
    vector<vector<int>> dp(FULL, vector<int>(n, INF));
    vector<vector<int>> parent(FULL, vector<int>(n, -1));
    dp[1 << 0][0] = 0;
    for (int mask = 0; mask < FULL; ++mask)
    {
        for (int u = 0; u < n; ++u)
            if (dp[mask][u] < INF)
            {
                for (int v = 0; v < n; ++v)
                    if (!(mask & (1 << v)) && cost[u][v] < INF)
                    {
                        int nmask = mask | (1 << v);
                        int cand = dp[mask][u] + cost[u][v];
                        if (cand < dp[nmask][v])
                        {
                            dp[nmask][v] = cand;
                            parent[nmask][v] = u;
                        }
                    }
            }
    }
    int best = INF, endp = -1;
    for (int i = 0; i < n; i++)
        if (dp[FULL - 1][i] < best)
        {
            best = dp[FULL - 1][i];
            endp = i;
        }
    if (best >= INF)
        return {-1, {}};
    vector<int> path;
    int mask = FULL - 1, cur = endp;
    while (cur != -1)
    {
        path.push_back(cur);
        int p = parent[mask][cur];
        if (p == -1)
            break;
        mask ^= (1 << cur);
        cur = p;
    }
    reverse(path.begin(), path.end());
    return {best, path};
}

vector<Flight> greedy_per_leg(const vector<vector<Flight>> &legs)
{
    vector<Flight> result;
    for (auto &fls : legs)
    {
        if (fls.empty())
            continue;
        const Flight *best = &fls[0];
        for (auto &f : fls)
        {
            if (f.price < best->price)
                best = &f;
        }
        result.push_back(*best);
    }
    return result;
}

class ConsoleUI
{
private:
    vector<Flight> flights;
    string datafile = "flights_sample.csv";

public:
    void run()
    {
        cout << "\n================================================================================\n";
        cout << "           AIRLINE TICKET PRICE OPTIMIZER\n";
        cout << "           Design and Analysis of Algorithms Project\n";
        cout << "================================================================================\n";
        cout << "\nAlgorithms Implemented:\n";
        cout << "  1. Divide & Conquer  : Price Trend Analysis (O(n log n))\n";
        cout << "  2. Dynamic Programming: Multi-City TSP Optimization (O(2^n * n))\n";
        cout << "  3. Greedy Algorithm  : Cheapest Airline Selection (O(n log n))\n";
        cout << "================================================================================\n\n";

        ifstream fin(datafile);
        if (!fin.is_open())
        {
            cout << "Sample flight data not found. Generating sample CSV (" << datafile << ")...\n";
            write_sample_csv(datafile);
            cout << "✓ Sample data generated successfully!\n";
        }
        flights = load_csv(datafile);
        cout << "✓ Loaded " << flights.size() << " flight records from " << datafile << "\n";
        menu_loop();
    }

    void menu_loop()
    {
        while (true)
        {
            cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
            cout << "║                         MAIN MENU                              ║\n";
            cout << "╠════════════════════════════════════════════════════════════════╣\n";
            cout << "║  1. Show Available Cities                                      ║\n";
            cout << "║  2. Price Trend Analysis (Divide & Conquer)                    ║\n";
            cout << "║  3. Greedy Cheapest Flight Selection                           ║\n";
            cout << "║  4. Multi-City Route Optimizer (Dynamic Programming)           ║\n";
            cout << "║  5. Browse Flights for a Route                                 ║\n";
            cout << "║  6. Display Algorithm Complexity Analysis                      ║\n";
            cout << "║  7. Exit                                                       ║\n";
            cout << "╚════════════════════════════════════════════════════════════════╝\n";
            cout << "Enter your choice (1-7): ";
            int ch;
            if (!(cin >> ch))
                return;

            if (ch == 1)
                show_cities();
            else if (ch == 2)
                do_trend_analysis();
            else if (ch == 3)
                do_greedy_selection();
            else if (ch == 4)
                do_multi_city();
            else if (ch == 5)
                show_sample_flights();
            else if (ch == 6)
                show_complexity_analysis();
            else if (ch == 7)
            {
                cout << "\n✓ Thank you for using Airline Ticket Price Optimizer!\n";
                cout << "  Goodbye!\n\n";
                break;
            }
            else
                cout << "✗ Invalid choice. Please enter a number between 1 and 7.\n";
        }
    }

    void show_complexity_analysis()
    {
        cout << "\n╔════════════════════════════════════════════════════════════════════════════╗\n";
        cout << "║              ALGORITHM COMPLEXITY ANALYSIS                                 ║\n";
        cout << "╠════════════════════════════════════════════════════════════════════════════╣\n";
        cout << "║ Algorithm              │ Technique        │ Time Complexity │ Space       ║\n";
        cout << "╠════════════════════════════════════════════════════════════════════════════╣\n";
        cout << "║ Divide & Conquer       │ Recursive trend  │ O(n log n)      │ O(log n)    ║\n";
        cout << "║ (Price Trend Analysis) │ detection        │                 │             ║\n";
        cout << "╠════════════════════════════════════════════════════════════════════════════╣\n";
        cout << "║ Dynamic Programming    │ Bitmask TSP      │ O(2^n × n²)     │ O(2^n × n)  ║\n";
        cout << "║ (Multi-City Optimizer) │ Flight combos    │                 │             ║\n";
        cout << "╠════════════════════════════════════════════════════════════════════════════╣\n";
        cout << "║ Greedy Algorithm       │ Cheapest airline │ O(n log n)      │ O(1)        ║\n";
        cout << "║ (Airline Selection)    │ per leg selector │                 │             ║\n";
        cout << "╚════════════════════════════════════════════════════════════════════════════╝\n";
        cout << "\nWhere:\n";
        cout << "  n = number of data points (flights/dates/cities)\n";
        cout << "  Divide & Conquer: Splits data recursively to find optimal booking point\n";
        cout << "  Dynamic Programming: Explores all possible city visit combinations\n";
        cout << "  Greedy: Makes locally optimal choice at each step\n";
    }

    void show_cities()
    {
        set<string> s;
        for (auto &f : flights)
        {
            s.insert(f.src);
            s.insert(f.dst);
        }
        cout << "\n╔═══════════════════════════════════════════╗\n";
        cout << "║      AVAILABLE CITIES (" << s.size() << " cities)           ║\n";
        cout << "╚═══════════════════════════════════════════╝\n";
        for (auto &c : s)
            cout << "  ✈ " << c << "\n";
    }

    vector<Flight> flights_for_route_date(const string &src, const string &dst, const string &date)
    {
        vector<Flight> out;
        for (auto &f : flights)
            if (f.src == src && f.dst == dst && f.date == date)
                out.push_back(f);
        sort(out.begin(), out.end(), [](const Flight &a, const Flight &b)
             { return a.price < b.price; });
        return out;
    }

    vector<Flight> flights_for_route(const string &src, const string &dst)
    {
        vector<Flight> out;
        for (auto &f : flights)
            if (f.src == src && f.dst == dst)
                out.push_back(f);
        sort(out.begin(), out.end(), [](const Flight &a, const Flight &b)
             { return a.date < b.date; });
        return out;
    }

    void do_trend_analysis()
    {
        string src, dst;
        cout << "\n┌─────────────────────────────────────────────────┐\n";
        cout << "│ DIVIDE & CONQUER: Price Trend Analysis         │\n";
        cout << "└─────────────────────────────────────────────────┘\n";
        cout << "Enter source city: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, src);
        cout << "Enter destination city: ";
        getline(cin, dst);

        auto seq = flights_for_route(src, dst);
        if (seq.empty())
        {
            cout << "✗ No flights found for this route.\n";
            return;
        }

        cout << "\n✓ Analyzing " << seq.size() << " flight records for " << src << " → " << dst << "...\n";
        auto tr = analyze_price_trend(seq);

        cout << "\n┌─────────────── ANALYSIS RESULTS ───────────────┐\n";
        cout << "│ Cheapest Price : ₹" << tr.minPrice << "\n";
        cout << "│ Best Date      : " << seq[tr.minIndex].date << "\n";
        cout << "│ Flight ID      : " << seq[tr.minIndex].id << "\n";
        cout << "│ Airline        : " << seq[tr.minIndex].airline << "\n";
        cout << "│ Duration       : " << seq[tr.minIndex].durationMins << " minutes\n";
        cout << "│ Data Points    : " << seq.size() << " flights analyzed\n";
        cout << "└────────────────────────────────────────────────┘\n";

        draw_ascii_price_chart(seq);
    }

    void draw_ascii_price_chart(const vector<Flight> &seq)
    {
        vector<int> prices;
        vector<string> labels;
        for (auto &f : seq)
        {
            prices.push_back(f.price);
            labels.push_back(f.date);
        }
        int n = prices.size();
        int mx = *max_element(prices.begin(), prices.end());
        int mn = *min_element(prices.begin(), prices.end());

        cout << "\n┌──────────────── PRICE TREND CHART ─────────────────┐\n";
        cout << "│ Price range: ₹" << mn << " - ₹" << mx << " (vertical axis)      │\n";
        cout << "└────────────────────────────────────────────────────┘\n";

        int rows = 10;
        for (int r = rows; r >= 0; --r)
        {
            double thresh = mn + (mx - mn) * (r / (double)rows);
            printf("₹%4d │ ", (int)thresh);
            for (int i = 0; i < n; i++)
            {
                if (prices[i] >= thresh)
                    cout << "█";
                else
                    cout << " ";
                if (i < n - 1)
                    cout << " ";
            }
            cout << "\n";
        }
        cout << "     └─";
        for (int i = 0; i < n; i++)
            cout << "──";
        cout << "\n       ";
        for (int i = 0; i < n; i++)
        {
            cout << labels[i].substr(8, 2) << " ";
        }
        cout << "\n       Dates (Nov 2025)\n";
    }

    void do_greedy_selection()
    {
        string src, dst, date;
        cout << "\n┌─────────────────────────────────────────────────┐\n";
        cout << "│ GREEDY ALGORITHM: Cheapest Flight Selection    │\n";
        cout << "└─────────────────────────────────────────────────┘\n";
        cout << "Enter source city: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, src);
        cout << "Enter destination city: ";
        getline(cin, dst);
        cout << "Enter date (YYYY-MM-DD): ";
        getline(cin, date);

        auto available = flights_for_route_date(src, dst, date);
        if (available.empty())
        {
            cout << "✗ No flights found for this route & date.\n";
            return;
        }

        cout << "\n✓ Found " << available.size() << " available flights. Applying greedy selection...\n";
        auto best = greedy_per_leg(vector<vector<Flight>>{available});

        cout << "\n┌────────────── GREEDY BEST SELECTION ──────────────┐\n";
        for (auto &f : best)
            print_flight(f);
        cout << "└───────────────────────────────────────────────────┘\n";
        cout << "Algorithm: Sorted by price, selected minimum cost option\n";
        cout << "Time Complexity: O(n log n) for sorting " << available.size() << " flights\n";
    }

    void do_multi_city()
    {
        cout << "\n┌─────────────────────────────────────────────────────────┐\n";
        cout << "│ DYNAMIC PROGRAMMING: Multi-City Route Optimizer (TSP)  │\n";
        cout << "└─────────────────────────────────────────────────────────┘\n";
        cout << "Enter number of cities to visit (including start, 2-8): ";
        int k;
        cin >> k;
        cin.ignore();

        if (k < 2 || k > 8)
        {
            cout << "✗ Please choose between 2 and 8 cities for optimal performance.\n";
            return;
        }

        vector<string> cities(k);
        for (int i = 0; i < k; i++)
        {
            cout << "City " << i + 1 << ": ";
            getline(cin, cities[i]);
        }

        cout << "\n✓ Building cost matrix for " << k << " cities...\n";

        vector<vector<int>> cost(k, vector<int>(k, INF));
        for (int i = 0; i < k; i++)
        {
            for (int j = 0; j < k; j++)
            {
                if (i != j)
                {
                    auto cand = flights_for_route(cities[i], cities[j]);
                    int best = INF;
                    for (auto &f : cand)
                        best = min(best, f.price);
                    cost[i][j] = best;
                }
            }
        }

        cout << "✓ Applying Bitmask Dynamic Programming (TSP)...\n";
        auto sol = tsp_bitmask_dp(cost);

        if (sol.first < 0)
        {
            cout << "✗ No feasible multi-city route found with available flights.\n";
            return;
        }

        cout << "\n┌────────────── OPTIMIZATION RESULT ───────────────┐\n";
        cout << "│ Total Cost      : ₹" << sol.first << "\n";
        cout << "│ Cities Visited  : " << k << "\n";
        cout << "│ Route Path      : ";
        for (size_t i = 0; i < sol.second.size(); i++)
        {
            cout << cities[sol.second[i]];
            if (i < sol.second.size() - 1)
                cout << " → ";
        }
        cout << "\n└──────────────────────────────────────────────────┘\n";
        cout << "Algorithm: TSP solved using bitmask DP\n";
        cout << "Time Complexity: O(2^" << k << " × " << k << "²) = O(" << (1 << k) << " × " << k * k << ") operations\n";
        cout << "Space Complexity: O(2^" << k << " × " << k << ") = O(" << (1 << k) * k << ") states stored\n";
    }

    void show_sample_flights()
    {
        string src, dst, date;
        cout << "\n┌─────────────────────────────────────────────────┐\n";
        cout << "│ BROWSE FLIGHTS                                  │\n";
        cout << "└─────────────────────────────────────────────────┘\n";
        cout << "Enter source city: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, src);
        cout << "Enter destination city: ";
        getline(cin, dst);
        cout << "(Optional) Enter date (YYYY-MM-DD) or press Enter: ";
        getline(cin, date);

        vector<Flight> out;
        if (trim(date).empty())
            out = flights_for_route(src, dst);
        else
            out = flights_for_route_date(src, dst, date);

        if (out.empty())
        {
            cout << "✗ No flights found.\n";
            return;
        }

        cout << "\n✓ Showing up to 20 cheapest flights:\n";
        cout << "┌─────────────────────────────────────────────────────────────────────┐\n";
        int cnt = 0;
        for (auto &f : out)
        {
            print_flight(f);
            if (++cnt >= 20)
                break;
        }
        cout << "└─────────────────────────────────────────────────────────────────────┘\n";
        cout << "Total flights found: " << out.size() << "\n";
    }

    void print_flight(const Flight &f)
    {
        cout << "  [" << f.id << "] " << f.src << " → " << f.dst << " | " << f.date << " | ";
        cout << "₹" << f.price << " | " << f.durationMins << "min | " << f.airline << "\n";
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    srand((unsigned)time(nullptr));
    ConsoleUI ui;
    ui.run();
    return 0;
}
