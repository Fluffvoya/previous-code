#ifndef ADGAME_CONTACT_LISTENER_HPP
#define ADGAME_CONTACT_LISTENER_HPP

#include "src/error/printer.hpp"
#include "box.hpp"
#include <vector>
#include <unordered_set>

struct ContactPair {
    Contactable *a;
    Contactable *b;
};

bool operator==(const ContactPair &lhs, const ContactPair &rhs);

namespace std {
    template<>
    struct hash<ContactPair> {
        size_t operator()(const ContactPair &cp) const {
            size_t h1 = hash<Contactable *>{}(cp.a);
            size_t h2 = hash<Contactable *>{}(cp.b);
            return h1 ^ (h2 << 1);
        }
    };
}

class ContactListener {
public:
    ContactListener();

    ~ContactListener();

    void contact();

    void addBoxA(const Box &box);

    void addBoxB(const Box &box);

private:
    std::vector<Box> _aList{};
    std::vector<Box> _bList{};
    std::unordered_set<ContactPair> _objSet{};
};


#endif //ADGAME_CONTACT_LISTENER_HPP
