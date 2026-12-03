#include <iostream>
#include <iomanip>
#include <chrono>
#include <memory>
#include "BST.cpp"

int main() {
    using namespace std::chrono;

    BST tree;
    auto day = sys_days{year{2026}/12/3};

    auto f1 = std::make_shared<Flight>("SU101", "Moscow", day + hours{14}, 12000);
    auto f2 = std::make_shared<Flight>("SU102", "Kazan", day + hours{10}, 8000);
    auto f3 = std::make_shared<Flight>("SU103", "Moscow", day + hours{18}, 15000);
    auto f4 = std::make_shared<Flight>("SU104", "Moscow", day + hours{8}, 9000);
    auto f5 = std::make_shared<Flight>("SU105", "Sochi", day + hours{12}, 11000);
    auto f6 = std::make_shared<Flight>("SU106", "Moscow", day + hours{20}, 17000);

    tree.add(f1);
    tree.add(f2);
    tree.add(f3);
    tree.add(f4);
    tree.add(f5);
    tree.add(f6);

    std::cout << "Tree size: " << tree.size_of_tree() << '\n';
    std::cout << "Tree height: " << tree.height() << '\n';

    std::cout << "\nInorder:\n";
    tree.inorder();

    std::cout << "\nReverse inorder:\n";
    tree.reverse_inorder();

    std::string city = "Moscow";
    FlightCriterion criterion(city, day + hours{9}, day + hours{19});
    AllCriterion all;

    Container selected = tree.select(criterion);
    Container all_flights = tree.select(all);

    auto print_container = [](const Container &cont) {
        std::cout << "Selection size: " << cont.get_size() << '\n';
        for (std::size_t i = 0; i < cont.get_size(); ++i) {
            if (auto flight = cont[i].lock()) {
                auto time = system_clock::to_time_t(flight->time());
                std::cout << flight->num() << ' '
                          << flight->town() << ' '
                          << std::put_time(std::gmtime(&time), "%Y-%m-%d %H:%M:%S") << ' '
                          << std::setprecision(6) << flight->cost() << '\n';
            } else {
                std::cout << "expired\n";
            }
        }
    };

    std::cout << "\nFiltered selection:\n";
    print_container(selected);

    std::cout << "\nAll flights:\n";
    print_container(all_flights);

    auto reference = std::make_shared<Flight>("", "", day + hours{14}, 0);
    tree.remove(reference);
    reference.reset();

    std::cout << "\nSelection after removal:\n";
    print_container(selected);

    std::cout << "\nTree after removal:\n";
    tree.inorder();

    std::cout << "\nLive flights: " << Flight::count_al() << '\n';

    return 0;
}