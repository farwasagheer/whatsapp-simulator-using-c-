# C++ WhatsApp Simulator

A C++ application that simulates core WhatsApp messaging workflows, including contact management, chat conversations, message history, and status tracking.

## Overview
This project models how chat interactions and message records are structured and processed in C++. It provides an interactive way to create conversations, exchange messages, and review chat logs.

## Key Features
- **Contact & Chat Management:** Add contacts and open one-on-one or group chat threads.
- **Messaging & History:** Send, view, and organize chronological messages within each chat.
- **Message Status / Timestamps:** Track message states (such as sent, delivered, or read) and timestamps.
- **Data Persistence (if applicable):** Save or load chat histories using text or data files.

## Tech Stack & C++ Concepts
- **Language:** C++ (C++17 / standard C++)
- **Core Concepts:** Object-Oriented Programming (OOP), STL containers (`vector`, `map`, `queue`), file I/O (`fstream`), modular header/source files
- **Compiler / IDE:** `g++` / Visual Studio / VS Code

## Project Structure
```text
cpp-whatsapp-simulator/
├── include/          # Header files (.h / .hpp)
├── src/              # Source implementation files (.cpp) and main.cpp
├── data/             # Optional sample chat or contact files
└── README.md
