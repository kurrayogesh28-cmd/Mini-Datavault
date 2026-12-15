# DataVault

A tiny in-memory database engine for the command line, written in C++17.

**Status:** Week 1 of 4 — records, a table, and basic commands.

## Build & Run

```bash
g++ -std=c++17 -Wall -Wextra -o datavault main.cpp
./datavault
```

## How it works

- A **record** is a `std::map<std::string, std::string>` (field name → value).
- A **table** is a `std::vector<Record>`.
- Each line you type is split into tokens, the first token is the command, and the rest are parsed as `key=value` pairs.
- Records can have **any number of fields**, and different records can have different fields. Missing values show as `-` in `SELECT ALL`.
- Data lives in memory only (persistence arrives in Week 2).

## Command reference

Commands are case-insensitive.

| Command | Description |
|---|---|
| `INSERT key=value [key=value ...]` | Adds a record with the given fields. |
| `SELECT ALL` | Prints every record as an aligned table. |
| `HELP` | Lists all supported commands. |
| `QUIT` | Exits cleanly (`EXIT` also works). Ctrl+D also exits. |

### INSERT

```
datavault> INSERT name=Asha age=21
OK: inserted 1 record (1 total).
datavault> INSERT name="Ravi Kumar" age=25 city=Hyderabad
OK: inserted 1 record (2 total).
```

Use double quotes around values that contain spaces.

### SELECT ALL

```
datavault> SELECT ALL
+------------+-----+-----------+
| name       | age | city      |
+------------+-----+-----------+
| Asha       | 21  | -         |
| Ravi Kumar | 25  | Hyderabad |
+------------+-----+-----------+
2 record(s)
```

## Error handling

Malformed commands print a message and the program keeps running. Nothing is inserted if any part of an `INSERT` is invalid.

| Input | Result |
|---|---|
| `INSERT` | Needs at least one `key=value` pair |
| `INSERT name` | `'name' is missing '='` |
| `INSERT =5` | Empty field name |
| `INSERT age=` | Field has no value |
| `INSERT a=1 a=2` | Duplicate field |
| `INSERT name="oops` | Unmatched double quote |
| `SELECT` | Only `SELECT ALL` is supported this week |
| `foo` | Unknown command |

## Roadmap

- **Week 2:** `SELECT WHERE`, `UPDATE ... SET`, `DELETE WHERE`, save/load to disk
- **Week 3:** hash index and timing comparison
- **Week 4:** multiple tables, automated tests, final demo
