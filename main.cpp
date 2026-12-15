// DataVault - Week 1: Records, Tables and Basic Commands
//
// A tiny in-memory database. A "table" is a vector of records, and each
// record is a map of field name -> value (both strings).
//
// Supported commands: INSERT, SELECT ALL, HELP, QUIT
// Stretch goal included: records may have any number of key=value fields.

#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using Record = std::map<std::string, std::string>;
using Table = std::vector<Record>;

// ---------- small string helpers ----------

std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    return s.substr(start, end - start);
}

std::string toUpper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}

// Splits a line on whitespace. Double quotes group text containing spaces,
// e.g.  name="Asha Rao"  becomes the single token  name=Asha Rao
// Returns false if a quote is left open.
bool tokenize(const std::string& line, std::vector<std::string>& tokens) {
    tokens.clear();
    std::string current;
    bool inQuotes = false;
    bool hasToken = false;  // lets an empty "" still count as a token

    for (char c : line) {
        if (c == '"') {
            inQuotes = !inQuotes;
            hasToken = true;
        } else if (std::isspace(static_cast<unsigned char>(c)) && !inQuotes) {
            if (hasToken) {
                tokens.push_back(current);
                current.clear();
                hasToken = false;
            }
        } else {
            current += c;
            hasToken = true;
        }
    }
    if (inQuotes) return false;
    if (hasToken) tokens.push_back(current);
    return true;
}

// ---------- database state ----------

struct Database {
    Table table;
    std::vector<std::string> columns;  // column order = order fields first appeared

    void addColumnIfNew(const std::string& name) {
        if (std::find(columns.begin(), columns.end(), name) == columns.end())
            columns.push_back(name);
    }
};

// ---------- commands ----------

void printHelp() {
    std::cout << "Supported commands (case-insensitive):\n"
                 "  INSERT key=value [key=value ...]   Add a record, e.g. INSERT name=Asha age=21\n"
                 "                                     Use quotes for spaces: name=\"Asha Rao\"\n"
                 "  SELECT ALL                         Show every record as a table\n"
                 "  HELP                               Show this message\n"
                 "  QUIT                               Exit the program\n";
}

void doInsert(Database& db, const std::vector<std::string>& tokens) {
    if (tokens.size() < 2) {
        std::cout << "Error: INSERT needs at least one key=value pair. Example: INSERT name=Asha age=21\n";
        return;
    }

    Record rec;
    for (size_t i = 1; i < tokens.size(); ++i) {
        const std::string& tok = tokens[i];
        size_t eq = tok.find('=');
        if (eq == std::string::npos) {
            std::cout << "Error: '" << tok << "' is missing '='. Fields must look like key=value.\n";
            return;
        }
        std::string key = trim(tok.substr(0, eq));
        std::string value = trim(tok.substr(eq + 1));
        if (key.empty()) {
            std::cout << "Error: '" << tok << "' has an empty field name before '='.\n";
            return;
        }
        if (value.empty()) {
            std::cout << "Error: field '" << key << "' has no value after '='.\n";
            return;
        }
        if (rec.count(key)) {
            std::cout << "Error: field '" << key << "' appears more than once.\n";
            return;
        }
        rec[key] = value;
    }

    // Only change the database once the whole command is known to be valid.
    // Columns keep the order in which the user typed the fields.
    for (size_t i = 1; i < tokens.size(); ++i)
        db.addColumnIfNew(trim(tokens[i].substr(0, tokens[i].find('='))));
    db.table.push_back(rec);
    std::cout << "OK: inserted 1 record (" << db.table.size() << " total).\n";
}

void doSelectAll(const Database& db) {
    if (db.table.empty()) {
        std::cout << "(table is empty)\n";
        return;
    }

    // Column width = longest of header and every value in that column.
    std::vector<size_t> widths;
    for (const auto& col : db.columns) {
        size_t w = col.size();
        for (const auto& rec : db.table) {
            auto it = rec.find(col);
            w = std::max(w, it == rec.end() ? size_t(1) : it->second.size());
        }
        widths.push_back(w);
    }

    auto printSeparator = [&]() {
        std::cout << '+';
        for (size_t w : widths) std::cout << std::string(w + 2, '-') << '+';
        std::cout << '\n';
    };
    auto printRow = [&](const std::vector<std::string>& cells) {
        std::cout << '|';
        for (size_t i = 0; i < cells.size(); ++i)
            std::cout << ' ' << cells[i] << std::string(widths[i] - cells[i].size(), ' ') << " |";
        std::cout << '\n';
    };

    printSeparator();
    printRow(db.columns);
    printSeparator();
    for (const auto& rec : db.table) {
        std::vector<std::string> cells;
        for (const auto& col : db.columns) {
            auto it = rec.find(col);
            cells.push_back(it == rec.end() ? "-" : it->second);  // "-" = field not set
        }
        printRow(cells);
    }
    printSeparator();
    std::cout << db.table.size() << " record(s)\n";
}

// ---------- main loop ----------

int main() {
    Database db;
    std::cout << "DataVault v0.1 - type HELP for commands, QUIT to exit.\n";

    std::string line;
    while (true) {
        std::cout << "datavault> " << std::flush;
        if (!std::getline(std::cin, line)) {  // Ctrl+D / end of input
            std::cout << "\nBye!\n";
            break;
        }
        line = trim(line);
        if (line.empty()) continue;

        std::vector<std::string> tokens;
        if (!tokenize(line, tokens)) {
            std::cout << "Error: unmatched double quote (\") in command.\n";
            continue;
        }

        const std::string cmd = toUpper(tokens[0]);

        if (cmd == "INSERT") {
            doInsert(db, tokens);
        } else if (cmd == "SELECT") {
            if (tokens.size() == 2 && toUpper(tokens[1]) == "ALL")
                doSelectAll(db);
            else
                std::cout << "Error: unknown SELECT form. Week 1 supports only: SELECT ALL\n";
        } else if (cmd == "HELP") {
            printHelp();
        } else if (cmd == "QUIT" || cmd == "EXIT") {
            std::cout << "Bye!\n";
            break;
        } else {
            std::cout << "Error: unknown command '" << tokens[0] << "'. Type HELP to see what is supported.\n";
        }
    }
    return 0;
}
