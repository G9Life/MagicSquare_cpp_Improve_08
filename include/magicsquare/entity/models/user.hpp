#pragma once

#include <string>
#include <string_view>

namespace magicsquare::entity::models {

/**
 * @brief Represents a MagicSquare user domain entity.
 *
 * User is an Entity-layer type. It owns domain data and validates its own
 * invariants without depending on Control or Boundary-layer code.
 */
class User {
public:
    /**
     * @brief Creates a user with a stable identifier and display name.
     *
     * @param id Stable user identifier.
     * @param name User display name.
     * @throws std::invalid_argument if id or name is empty.
     */
    User(std::string id, std::string name);

    /**
     * @brief Returns the stable user identifier.
     *
     * @return User identifier.
     */
    const std::string& id() const noexcept;

    /**
     * @brief Returns the user display name.
     *
     * @return User display name.
     */
    const std::string& name() const noexcept;

    /**
     * @brief Checks whether another user has the same identity.
     *
     * @param other User to compare.
     * @return True when both users have the same identifier.
     */
    bool HasSameIdentityAs(const User& other) const noexcept;

private:
    static void ValidateRequiredText(std::string_view value, std::string_view field_name);

    std::string id_;
    std::string name_;
};

}  // namespace magicsquare::entity::models
