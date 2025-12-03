#pragma once
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

#include "Book.h"
#include "Member.h"
#include "Checkout.h"

class Library {
    std::vector<Book> books;
    std::vector<Member> members;
    std::vector<Checkout> checkouts;

public:
    void addBook(const Book& b) { books.push_back(b); }
    void addMember(const Member& m) { members.push_back(m); }

    bool hasBook(const std::string& isbn) const {
        return std::any_of(books.begin(), books.end(),
            [&](const Book& b){ return b.getIsbn() == isbn; });
    }

    bool isBookAvailable(const std::string& isbn) const {
        for (const auto& c : checkouts)
            if (c.getIsbn() == isbn && !c.isReturned())
                return false;
        return true;
    }

    bool checkoutBook(const std::string& isbn, const std::string& memberId,
                      const std::string& start, const std::string& due)
    {
        if (!hasBook(isbn) || !isBookAvailable(isbn))
            return false;

        bool memberFound = std::any_of(members.begin(), members.end(),
            [&](const Member& m){ return m.getId() == memberId; });

        if (!memberFound)
            return false;

        checkouts.emplace_back(isbn, memberId, start, due);
        return true;
    }

    bool returnBook(const std::string& isbn, const std::string& memberId) {
        for (auto& c : checkouts)
            if (c.getIsbn() == isbn && c.getMemberId() == memberId && !c.isReturned()) {
                c.markReturned();
                return true;
            }
        return false;
    }

    std::vector<Book> findByAuthor(const std::string& authorName) const {
        std::vector<Book> result;
        for (const auto& b : books)
            if (b.getAuthor().getName().find(authorName) != std::string::npos)
                result.push_back(b);
        return result;
    }

    std::string to_string() const {
        int active = 0;
        for (const auto& c : checkouts)
            if (!c.isReturned()) active++;

        return "Library: books=" + std::to_string(books.size()) +
               ", members=" + std::to_string(members.size()) +
               ", active checkouts=" + std::to_string(active);
    }
};
