#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Check whether a character is allowed in the part before @.
bool isAllowedLocalCharacter(unsigned char ch) {
    return isalnum(ch) || ch == '.' || ch == '_' ||
           ch == '%' || ch == '+' || ch == '-';
}

// Check the part before @.
bool isValidLocalPart(const string& localPart) {
    if (localPart.empty()) {
        return false;
    }

    // A local part cannot start/end with a dot or contain two consecutive dots.
    if (localPart.front() == '.' || localPart.back() == '.' ||
        localPart.find("..") != string::npos) {
        return false;
    }

    for (unsigned char ch : localPart) {
        if (!isAllowedLocalCharacter(ch)) {
            return false;
        }
    }

    return true;
}

// Check the part after @.
bool isValidDomain(const string& domain) {
    if (domain.empty() || domain.find('.') == string::npos ||
        domain.front() == '.' || domain.back() == '.' ||
        domain.find("..") != string::npos) {
        return false;
    }

    size_t start = 0;
    string lastLabel;

    while (start < domain.size()) {
        size_t dotPosition = domain.find('.', start);
        string label;

        if (dotPosition == string::npos) {
            label = domain.substr(start);
            start = domain.size();
        } else {
            label = domain.substr(start, dotPosition - start);
            start = dotPosition + 1;
        }

        if (label.empty() || label.front() == '-' || label.back() == '-') {
            return false;
        }

        for (unsigned char ch : label) {
            if (!isalnum(ch) && ch != '-') {
                return false;
            }
        }

        lastLabel = label;
    }

    // For this assignment, the final domain label must contain at least
    // two English letters, for example: com, net, edu.
    if (lastLabel.size() < 2) {
        return false;
    }

    for (unsigned char ch : lastLabel) {
        if (!isalpha(ch)) {
            return false;
        }
    }

    return true;
}

// Main function used by the Mentcare system to validate an email address.
bool isValidEmail(const string& email) {
    if (email.empty()) {
        return false;
    }

    // An email address must contain exactly one @ symbol.
    size_t atPosition = email.find('@');
    if (atPosition == string::npos ||
        email.find('@', atPosition + 1) != string::npos) {
        return false;
    }

    string localPart = email.substr(0, atPosition);
    string domain = email.substr(atPosition + 1);

    return isValidLocalPart(localPart) && isValidDomain(domain);
}

struct TestCase {
    string email;
    bool expected;
};

int main() {
    vector<TestCase> tests = {
        {"ghidaa@gmail.com", true},
        {"student.name+1@university.edu", true},
        {"USER_1@example.co", true},
        {"ghidaaexample.com", false},
        {"@example.com", false},
        {"ghidaa@", false},
        {"ghidaa@example", false},
        {"ghidaa name@example.com", false},
        {"ghidaa..m@example.com", false},
        {"ghidaa@example..com", false},
        {"ghidaa@-example.com", false},
        {"ghidaa@example-.com", false},
        {"ghidaa@example.c", false},
        {"ghidaa@@example.com", false},
        {"", false}
    };

    int passed = 0;

    cout << "Mentcare - Email Validation Tests\n";
    cout << "---------------------------------\n";

    for (size_t i = 0; i < tests.size(); ++i) {
        bool actual = isValidEmail(tests[i].email);
        bool success = (actual == tests[i].expected);

        cout << "Test " << i + 1 << ": "
             << (success ? "PASS" : "FAIL")
             << " | Email: \"" << tests[i].email << "\""
             << " | Expected: " << (tests[i].expected ? "Valid" : "Invalid")
             << " | Actual: " << (actual ? "Valid" : "Invalid") << '\n';

        if (success) {
            ++passed;
        }
    }

    cout << "---------------------------------\n";
    cout << "Result: " << passed << " / " << tests.size() << " tests passed.\n";

    return (passed == static_cast<int>(tests.size())) ? 0 : 1;
}
