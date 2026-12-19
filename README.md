# C Lexical Analyzer

## Description
A Lexical Analyzer developed using C programming. It reads a C source file and identifies different tokens.

## Features
- Keyword identification
- Identifier identification
- Integer and floating-point literals
- String and character literals
- Operator identification
- Preprocessor directive identification

## Project Structure
```text
LEXICAL_ANALYER/
├── Example/
│   └── sample.c
├── lexical_analyer/
│   ├── main.c
│   ├── lexical.c
│   ├── lexical.h
│   └── type.h
└── README.md
```

## Compilation
```bash
gcc lexical_analyer/main.c lexical_analyer/lexical.c -o lexical.exe
```

## Execution
```bash
./lexical.exe Example/sample.c
```

## Language
C Programming