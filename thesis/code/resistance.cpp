#include <iomanip>
#include <iostream>

int main() {
    const double voltage_v = 12.0;
    const double current_a = 0.150;
    const double resistance_ohm = voltage_v / current_a;

    std::cout << std::fixed << std::setprecision(1)
              << resistance_ohm << " ohm\n";
    return 0;
}
