# Shelf - Library Management System

A high-integrity Library Information and Catalog Circulation System engineered in standard C with persistent binary record serialization, inventory control, and transaction logging.

## Core Capabilities & Architectural Concepts

- **C Structures (struct Book)**: Encapsulates Book ID, Title, Author, Category, Total Copies, Available Copies, and Physical Shelf Location.
- **Binary File Persistence (fread / fwrite)**: Books and circulation status persist across runs in local binary storage.
- **Integrity & Duplicate Prevention**: Rejects duplicate book IDs and validates inventory counts.
- **Circulation Lifecycle**:
  - Issue books with borrower ID registration and real-time inventory decrements.
  - Return books with late-fee penalty calculation.
  - Search books by numerical ID or case-insensitive title keyword.
- **Circulation Audit Log**: Every checkout and return operation is logged for auditing.

## Compilation and Execution

`ash
gcc -Wall -Wextra -std=c99 -Iinclude src/library.c src/main.c -o shelf
./shelf
`

## Live Web Demonstration

Interactive browser simulation available at:
https://iamraghavmehta.github.io/shelf-library-management-system/
