#include "magicsquare/entity/models/user.hpp"

#include <cassert>
#include <stdexcept>
#include <string>

using magicsquare::entity::models::User;

namespace {

void CreatesUserWithIdAndName() {
    // Arrange
    const std::string id = "user-1";
    const std::string name = "Ada";

    // Act
    const User user{id, name};

    // Assert
    assert(user.id() == id);
    assert(user.name() == name);
}

void RejectsEmptyId() {
    // Arrange / Act / Assert
    try {
        const User user{"", "Ada"};
        static_cast<void>(user);
        assert(false && "Expected empty id to throw std::invalid_argument");
    } catch (const std::invalid_argument&) {
        assert(true);
    }
}

void RejectsEmptyName() {
    // Arrange / Act / Assert
    try {
        const User user{"user-1", ""};
        static_cast<void>(user);
        assert(false && "Expected empty name to throw std::invalid_argument");
    } catch (const std::invalid_argument&) {
        assert(true);
    }
}

void ComparesIdentityById() {
    // Arrange
    const User first{"user-1", "Ada"};
    const User renamed{"user-1", "Grace"};
    const User other{"user-2", "Ada"};

    // Act / Assert
    assert(first.HasSameIdentityAs(renamed));
    assert(!first.HasSameIdentityAs(other));
}

}  // namespace

int main() {
    CreatesUserWithIdAndName();
    RejectsEmptyId();
    RejectsEmptyName();
    ComparesIdentityById();

    return 0;
}
