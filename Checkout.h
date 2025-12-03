#pragma once
#include <string>
#include <stdexcept>
#include <utility>

class Checkout {
    std::string isbn;
    std::string memberId;
    std::string startDate;
    std::string dueDate;
    bool returned;

public:
    Checkout(std::string i, std::string m,
             std::string s, std::string d)
        : isbn(std::move(i)), memberId(std::move(m)),
          startDate(std::move(s)), dueDate(std::move(d)),
          returned(false)
    {
        if (dueDate < startDate)
            throw std::invalid_argument("Due date must be after the start date");
    }

    const std::string& getIsbn() const { return isbn; }
    const std::string& getMemberId() const { return memberId; }
    bool isReturned() const { return returned; }

    void markReturned() { returned = true; }

    bool isOverdue(const std::string& today) const {
        return (!returned && today > dueDate);
    }

    std::string to_string() const {
        return "Checkout: ISBN=" + isbn +
               ", member=" + memberId +
               ", " + startDate + " -> " + dueDate +
               ", returned=" + std::string(returned ? "yes" : "no");
    }
};
