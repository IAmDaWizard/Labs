#include <iomanip>
#pragma once
#include <iostream>
#include <memory>
#include "Container.cpp"
#include "Criteria.cpp"

class BST {
    std::size_t size;

    struct node {
        std::unique_ptr<node> left;
        std::unique_ptr<node> right;
        std::shared_ptr<Flight> flight;

        explicit node(std::shared_ptr<Flight> &voyage) : left(nullptr), right(nullptr),
                                                         flight(std::move(voyage)) {
        }
    };

    std::unique_ptr<node> root;

    std::size_t height(const std::unique_ptr<node> &r) const {
        if (!r) return 0;
        return 1 + std::max(height(r->left), height(r->right));
    }

    std::weak_ptr<Flight> search(std::shared_ptr<Flight> &voyage, std::unique_ptr<node> &r) {
        if (!r) return {};
        if (*voyage < *r->flight) return search(voyage, r->left);
        if (*r->flight < *voyage) return search(voyage, r->right);
        return r->flight;
    }

    bool add(std::shared_ptr<Flight> &voyage, std::unique_ptr<node> &r) {
        if (!r) {
            std::unique_ptr<node> noda = std::make_unique<node>(voyage);
            r = std::move(noda);
            ++size;
            return true;
        }
        if (*voyage < *r->flight) return add(voyage, r->left);
        if (*r->flight < *voyage) return add(voyage, r->right);
        return false;
    }

    bool remove(std::unique_ptr<node> &r, std::shared_ptr<Flight> &fl) {
        if (!r) return false;
        if (*r->flight < *fl) return remove(r->right, fl);
        if (*fl < *r->flight) return remove(r->left, fl);
        if (!r->left && !r->right) r.reset();
        else if (!r->right && r->left) {
            std::unique_ptr<node> tmp = std::move(r->left);
            r = std::move(tmp);
        } else if (r->right && !r->left) {
            std::unique_ptr<node> tmp = std::move(r->right);
            r = std::move(tmp);
        } else {
            std::unique_ptr<node> *successor = &r->right;
            while ((*successor)->left) {
                successor = &(*successor)->left;
            }
            r->flight = (*successor)->flight;
            std::unique_ptr<node> tmp = std::move((*successor)->right);
            *successor = std::move(tmp);
        }
        --size;
        return true;
    }

    void inorder(const std::unique_ptr<node> &r) const {
        if (!r) return;
        inorder(r->left);
        print(*r->flight);
        inorder(r->right);
    }

    void reverse_inorder(const std::unique_ptr<node> &r) const {
        if (!r) return;
        reverse_inorder(r->right);
        print(*r->flight);
        reverse_inorder(r->left);
    }

    void print(const Flight &fl) const {
        std::time_t departure = std::chrono::system_clock::to_time_t(fl.time());
        std::cout << fl.num() << ' '
                << fl.town() << ' '
                << std::put_time(std::gmtime(&departure), "%Y-%m-%d %H:%M:%S") << ' '
                << fl.cost() << '\n';
    }

    void select(const Base &crit, const std::unique_ptr<node> &r, Container &cont) const {
        if (!r) return;
        select(crit, r->left, cont);
        if (crit.matches(*r->flight)) cont.push_back(r->flight);
        select(crit, r->right, cont);
    }

public:
    BST() : size(0), root(nullptr) {
    }

    BST(const BST &other) = delete;

    BST &operator=(const BST &other) = delete;

    BST(BST &&other) noexcept : size(other.size), root(std::move(other.root)) {
        other.size = 0;
    }

    BST &operator=(BST &&other) noexcept {
        if (this != &other) {
            size = other.size;
            root = std::move(other.root);
            other.size = 0;
            other.root = nullptr;
        }
        return *this;
    }

    ~BST() = default;

    bool add(std::shared_ptr<Flight> &voyage) {
        if (!voyage) return false;
        return add(voyage, root);
    }

    std::weak_ptr<Flight> search(std::shared_ptr<Flight> &voyage) {
        if (!voyage) return {};
        return search(voyage, root);
    }

    std::size_t size_of_tree() const {
        return size;
    }

    std::size_t height() const {
        if (!root) return 0;
        return height(root);
    }

    bool remove(std::shared_ptr<Flight> &fl) {
        if (!fl) return false;
        return remove(root, fl);
    }

    void inorder() const {
        inorder(root);
    }

    void reverse_inorder() const {
        reverse_inorder(root);
    }

    Container select(const Base &crit) const {
        Container cont;
        select(crit, root, cont);
        return cont;
    }
};
