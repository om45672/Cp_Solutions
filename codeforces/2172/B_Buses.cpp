#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Bus {
    int s, t;
};

struct Person {
    int id;
    int p;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    long long l, x, y;

    if (!(cin >> n >> m >> l >> x >> y)) return 0;

    vector<Bus> buses(n);
    for(int i=0; i<n; ++i) {
        cin >> buses[i].s >> buses[i].t;
    }

    vector<Person> people(m);
    for(int i=0; i<m; ++i) {
        people[i].id = i;
        cin >> people[i].p;
    }

    sort(buses.begin(), buses.end(), [](const Bus& a, const Bus& b) {
        return a.s < b.s;
    });

    sort(people.begin(), people.end(), [](const Person& a, const Person& b) {
        return a.p < b.p;
    });

    double inv_x = 1.0 / x;
    double inv_y = 1.0 / y;
    double diff_inv = inv_y - inv_x;
    double l_div_y = (double)l / y;

    vector<double> results(m);
    int bus_idx = 0;
    double max_val = -1.0; 
    bool has_bus = false;

    for(int i=0; i<m; ++i) {
        int p_curr = people[i].p;

        while(bus_idx < n && buses[bus_idx].s <= p_curr) {
            double val = buses[bus_idx].s * inv_x + buses[bus_idx].t * diff_inv;
            if (!has_bus || val > max_val) {
                max_val = val;
                has_bus = true;
            }
            bus_idx++;
        }

        double walk_time = (double)(l - p_curr) * inv_y;
        
        if (has_bus) {
            double bus_time = l_div_y - max_val;
            results[people[i].id] = min(walk_time, bus_time);
        } else {
            results[people[i].id] = walk_time;
        }
    }

    cout << fixed << setprecision(7);
    for(int i=0; i<m; ++i) {
        cout << results[i] << "\n";
    }

    return 0;
}