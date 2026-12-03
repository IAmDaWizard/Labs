#include <iostream>
#include <memory>
#include <utility>

#include "Capacitor.cpp"
#include "Collector.cpp"
#include "Inductor.cpp"
#include "Resistor.cpp"

int main() {
    double frequency;
    std::cout << "Enter frequency (Hz): ";
    if (!(std::cin >> frequency) || !std::isfinite(frequency) || frequency <= 0) {
        std::cerr << "Invalid frequency\n";
        return 1;
    }
    Base::set_frequency(frequency);

    Collector collector;
    collector.add(new Resistor(100, 5));
    collector.add(new Capacitor(0.0001, true));
    collector.add(new Inductor(0.5, false));

    std::cout << "\n=== Collection ===\n";
    for (std::size_t i = 0; i < collector.len(); i++) {
        std::cout << collector[i];
        std::cout << "Metric: " << collector[i].metric() << " Ohm\n";
    }

    std::cout << "\n=== Total metric ===\n";
    std::cout << collector.sum_metrics() << " Ohm\n";

    std::cout << "\n=== Dynamic cast ===\n";
    for (std::size_t i = 0; i < collector.len(); i++) {
        Base& object = collector[i];
        if (auto* r = dynamic_cast<Resistor*>(&object)) {
            std::cout << "Tolerance: " << r->tolerance() << "%\n";
        } else if (auto* c = dynamic_cast<Capacitor*>(&object)) {
            std::cout << "Electrolytic: " << c->isElectrolytic() << '\n';
        } else if (auto* l = dynamic_cast<Inductor*>(&object)) {
            std::cout << "Air core: " << l->isAirCore() << '\n';
        }
    }

    std::cout << "\n=== Conversion to double ===\n";
    std::cout << static_cast<double>(collector[0]) << '\n';

    std::cout << "\n=== Equality operator ===\n";
    Resistor resistor(100, 10);
    std::cout << (collector[0] == resistor) << '\n';

    std::cout << "\n=== Input operator ===\n";
    std::cout << "Enter resistance and tolerance: ";
    if (!(std::cin >> resistor)) {
        std::cerr << "Invalid input\n";
        return 1;
    }
    std::cout << resistor;

    std::cout << "\n=== Prototype ===\n";
    std::unique_ptr<Base> cloned = collector[0].clone();
    std::cout << *cloned;
    std::cout << "Equal metrics: " << (*cloned == collector[0]) << '\n';
    std::cout << "Same address: " << (cloned.get() == &collector[0]) << '\n';

    std::cout << "\n=== Copy constructor ===\n";
    Collector copied(collector);
    std::cout << "Original size: " << collector.len() << '\n';
    std::cout << "Copied size: " << copied.len() << '\n';

    std::cout << "\n=== Move constructor ===\n";
    Collector moved(std::move(copied));
    std::cout << "Moved size: " << moved.len() << '\n';
    std::cout << "Source size: " << copied.len() << '\n';

    std::cout << "\n=== Copy assignment ===\n";
    copied = collector;
    std::cout << "Copied size: " << copied.len() << '\n';

    std::cout << "\n=== Move assignment ===\n";
    moved = std::move(copied);
    std::cout << "Moved size: " << moved.len() << '\n';
    std::cout << "Source size: " << copied.len() << '\n';

    std::cout << "\n=== Remove ===\n";
    collector.remove(&collector[0]);
    for (std::size_t i = 0; i < collector.len(); i++) {
        std::cout << collector[i];
    }

    std::cout << "Remaining size: " << collector.len() << '\n';
    std::cout << "Remaining metric: " << collector.sum_metrics() << " Ohm\n";

    return 0;
}
