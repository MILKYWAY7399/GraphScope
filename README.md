# GraphScope

**A JSON-powered graph explorer built in C++ and Raylib.**

GraphScope transforms structured JSON data into an interactive graph, allowing you to explore relationships between different entities through a visual representation of nodes and edges.

Instead of navigating through deeply nested JSON objects, GraphScope lets you see how everything connects.

## Overview

GraphScope is a C++ project that parses JSON data, converts it into a graph structure, and visualizes that graph using [Raylib](https://www.raylib.com/).

The project currently uses Discord music bot statistics from **DJ U BEE** as its primary dataset.

It represents entities such as users, guilds, songs, and artists as nodes, while their relationships are represented as weighted, directed edges.

## Features

- **JSON to Graph Conversion** — Converts structured JSON data into nodes and edges.
- **Multiple Node Types** — Supports Users, Guilds, Songs, and Artists.
- **Weighted Edges** — Relationships can carry numerical weights representing activity or play counts.
- **Directed Graph Support** — Supports directed relationships between nodes.
- **Clustered Visualization** — Organizes nodes into separate clusters based on their types.
- **Interactive Node Selection** — Click on a node to explore its direct connections.
- **Focus Mode** — Isolates a selected node and displays its neighbours in a circular layout.
- **Typed Relationships** — Uses different colours to distinguish between relationship types.
- **Graph Navigation** — Supports zooming and panning around the graph.

## How It Works

GraphScope follows a simple pipeline:

1. **Load JSON:** Reads the input JSON file using nlohmann/json.
2. **Parse Data:** Extracts entities and their properties.
3. **Build Graph:** Creates nodes and establishes relationships using edges.
4. **Generate Layout:** Arranges nodes into clusters according to their types.
5. **Render:** Uses Raylib to draw the graph and handle user interaction.

## Graph Structure

### Node Types

| Node Type | Description | Colour |
|---|---|---|
| USER | Discord users | Sky Blue |
| GUILD | Discord servers | Orange |
| SONG | Music tracks | Green |
| ARTIST | Music artists | Purple |

Each node contains:

- `id` — Unique identifier.
- `label` — Human-readable name.
- `type` — Category of the node.
- `properties` — Additional JSON data associated with the node.

### Edge Types

| Edge Type | Relationship |
|---|---|
| ACTIVE_IN | User is active in a guild |
| LISTENS_TO | User listens to a song |
| LISTENS_TO_ARTIST | User listens to an artist |
| PLAYED | A guild played a song |
| PLAYED_ARTIST | A guild played an artist |

Each edge contains:

- `source` — Starting node ID.
- `target` — Destination node ID.
- `type` — Type of relationship.
- `weight` — Numerical value associated with the relationship.

## Controls

| Input | Action |
|---|---|
| Left Click | Select a node / enter focus mode |
| Mouse Wheel | Zoom in and out |
| Right Mouse Button + Drag | Pan around the graph |
| TAB | Exit focus mode and return to the full graph |

## Project Structure

```text
GraphScope/
│
├── include/
│   ├── node.h
│   ├── edge.h
│   ├── graph.h
│   ├── json_parser.h
│   └── renderer.h
│
├── src/
│   ├── main.cpp
│   ├── graph.cpp
│   ├── json_parser.cpp
│   └── renderer.cpp
│
├── data/
│   └── dj_u_bee_stats_copy.json
│
├── CMakeLists.txt
└── README.md
```

## Technologies Used

- **C++17** — Core programming language.
- **Raylib** — Graph rendering and interactive visualization.
- **nlohmann/json** — JSON parsing and data extraction.
- **CMake** — Build system.

## Building From Source

### Prerequisites

Make sure you have installed:

- A C++17-compatible compiler (GCC, Clang or MSVC).
- CMake 3.16 or newer.
- Raylib.
- nlohmann/json.

### Build

Clone the repository:

```bash
git clone https://github.com/MILKYWAY7399/GraphScope.git
cd GraphScope
```

Configure the project:

```bash
cmake -B build
```

Compile:

```bash
cmake --build build
```

Run the executable:

**Windows:**
```bash
.\build\GraphScope.exe
```

**Linux:**
```bash
./build/GraphScope
```

Make sure the JSON dataset is available at the path expected by `main.cpp`:

```text
data/dj_u_bee_stats_copy.json
```

## Current Limitations

- The JSON parser is currently tailored to the DJ U BEE statistics schema.
- The visualization currently supports four predefined node types.
- The current layout uses predefined clusters and circular positioning.
- Focus mode currently displays the selected node and its direct neighbours rather than the entire graph.

## Motivation

GraphScope started as an exploration of how structured data can be represented visually using graph theory and systems programming.

The goal is to make relationships hidden inside JSON data easier to understand, navigate, and explore.

---

**Built with C++, Raylib, and a curiosity for how data connects.**
