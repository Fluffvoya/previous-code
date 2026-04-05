#include "contact_listener.hpp"

bool operator==(const ContactPair &lhs, const ContactPair &rhs) {
    return lhs.a == rhs.a && lhs.b == rhs.b;
}

ContactListener::ContactListener() = default;

ContactListener::~ContactListener() = default;

void ContactListener::contact() {
    auto temp = _objSet;
    _objSet.clear();
    for (auto a: _aList) {
        for (auto b: _bList) {
            if (a && b) {
                _objSet.insert({a.contactObj, b.contactObj});
                if (a.contactObj) {
                    a.contactObj->onContact(*(b.contactObj));
                }
                //前一帧并没有碰撞
                if (temp.find({a.contactObj, b.contactObj}) == temp.end()) {
                    a.contactObj->onEnter(*(b.contactObj));
                }
            }
        }
    }
    _aList.clear();
    _bList.clear();
}

void ContactListener::addBoxA(const Box &box) {
    _aList.push_back(box);
}

void ContactListener::addBoxB(const Box &box) {
    _bList.push_back(box);
}
