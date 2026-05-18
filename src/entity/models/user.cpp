#include "magicsquare/entity/models/user.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace magicsquare::entity::models {

User::User(std::string id, std::string name) : id_(std::move(id)), name_(std::move(name)) {
    ValidateRequiredText(id_, "id");
    ValidateRequiredText(name_, "name");
}

const std::string& User::id() const noexcept {
    return id_;
}

const std::string& User::name() const noexcept {
    return name_;
}

bool User::HasSameIdentityAs(const User& other) const noexcept {
    return id_ == other.id_;
}

void User::ValidateRequiredText(std::string_view value, std::string_view field_name) {
    if (!value.empty()) {
        return;
    }

    throw std::invalid_argument(std::string(field_name) + " must not be empty");
}

}  // namespace magicsquare::entity::models
