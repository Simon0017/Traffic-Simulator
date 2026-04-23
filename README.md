# Traffic Simulation Project

## Overview

This project is a comprehensive traffic simulation system for road networks, specifically designed to model and analyze traffic flow in roads' infrastructure. It leverages directed graphs and R-tree data structures to provide route recommendations and traffic management capabilities.

The simulation includes features for road network modeling, shortest path calculations using Dijkstra's algorithm, traffic light management, and extensible traffic simulation components.

## Features

- **Road Network Modeling**: Load and process road network data from JSON format
- **Graph-Based Representation**: Directed graph implementation for road junctions and connections
- **Shortest Path Calculation**: Dijkstra's algorithm for route optimization
- **Traffic Light Simulation**: Automated traffic light assignment and management
- **Data-Driven**: Uses real Kenya road network data (KeNHA, KRB sources)
- **Extensible Architecture**: Modular design for adding new simulation features
- **Modern C++**: Built with C++20 standard and modern libraries

## Prerequisites

- **Operating System**: Windows 10/11 (configured for Visual Studio)
- **Build System**: CMake 3.21 or higher
- **Compiler**: MSVC (Visual Studio 2019/2022) with C++20 support
- **Package Manager**: vcpkg for dependency management

## Installation

1. **Clone the Repository**
   ```bash
   git clone <repository-url>
   cd trafficSim
   ```

2. **Install Dependencies via vcpkg**
   ```bash
   vcpkg install
   ```
   This will install the required dependencies:
   - `fmt` (version 12.1.0) - Modern formatting library
   - `nlohmann-json` (version 3.12.0) - JSON parsing library

## Building the Project

1. **Configure with CMake**
   ```bash
   cmake -S . -B build
   ```

2. **Build the Executable**
   ```bash
   cmake --build build --config Debug
   ```
   Or for Release build:
   ```bash
   cmake --build build --config Release
   ```

3. **Alternative: Open in Visual Studio**
   - Open `build/traffic_sim.sln` in Visual Studio
   - Build the solution

## Running the Simulation

After building, run the executable:

```bash
./build/Debug/traffic_sim.exe
```

The program will:
1. Load road network data from `data/kenya_roads.json`
2. Build the graph representation
3. Initialize the traffic simulator
4. Display junction/town information

## Project Structure

```
trafficSim/
├── CMakeLists.txt          # CMake build configuration
├── vcpkg.json             # vcpkg dependency manifest
├── README.md              # This file
├──data/
│   ├── kenya_city_roads.json    # City-specific road data
│   └── kenya_roads.json         # Main Kenya road network 
├──include/
│   ├── traffic_simulation.hpp   # Traffic simulation classes
│   ├── tut_graphs.hpp          # Tutorial graph utilities
│   └── utils.hpp               # Utility functions
├── src/
│   ├── main.cpp                # Program entry point
│   ├── net_models.cpp          # Graph implementation
│   ├── traffic_simulation.cpp  # Traffic simulator implementation
│   └── utils.cpp               # Utility function implementations
└── build/                     # Build output directory (generated)
    ├── Debug/                 # Debug build artifacts
    ├── Release/               # Release build artifacts
    └── traffic_sim.vcxproj    # Visual Studio project files
```

## Dependencies

### Core Dependencies
- **fmt**: Fast, safe formatting library for C++
- **nlohmann/json**: Modern JSON parsing library for C++

### Build Dependencies
- **CMake**: Cross-platform build system
- **vcpkg**: C++ package manager
- **MSVC**: Microsoft Visual C++ compiler

## Architecture

### Core Components

1. **RoadNetGraph**: Directed graph representation of road networks
   - Node management (junctions/towns)
   - Edge management (roads with weights/distances)
   - Dijkstra's shortest path algorithm

2. **TrafficSimulator**: Extends RoadNetGraph for traffic simulation
   - Traffic light assignment and management
   - Road network state tracking
   - Simulation state management

3. **Data Models**:
   - `Node`: Represents road junctions or towns
   - `Edge`: Represents road segments with distance and weight
   - `TrafficLight`: Traffic control devices

### Data Flow

1. JSON road data is parsed and loaded
2. Graph structure is built from node and edge data
3. Traffic simulator initializes with graph state
4. Traffic lights are assigned to junctions
5. Simulation can run with various traffic scenarios

## Data Format

The project uses JSON format for road network data:

```json
{
  "metadata": {
    "title": "Kenya Road Network Database",
    "version": "1.0",
    "source": "Compiled from KeNHA, KRB, Wikipedia and public records",
    "total_entries": 1102
  },
  "roads": [
    {
      "name": "Road Name",
      "class": "A",
      "start_junction": "Junction A",
      "end_junction": "Junction B",
      "distance": 150.5,
      "weight": 1
    }
  ]
}
```

## Configuration

### CMake Configuration
- C++ Standard: C++20
- Build Types: Debug, Release, MinSizeRel, RelWithDebInfo
- Include Directories: `include/`

### vcpkg Configuration
Dependencies are managed through `vcpkg.json` with automatic integration into CMake.

## Development

### Adding New Features

1. **Graph Extensions**: Add new graph algorithms in `RoadNetGraph`
2. **Traffic Models**: Extend `TrafficSimulator` for new traffic behaviors
3. **Data Sources**: Add new JSON data files in `data/` directory
4. **Utilities**: Add helper functions in `utils.hpp`/`utils.cpp`

### Code Style

- Use C++20 features and modern idioms
- Follow RAII principles for resource management
- Use `const` correctness
- Include comprehensive error handling
- Use meaningful variable and function names

### Testing

Currently, the project uses manual testing. Future enhancements may include:
- Unit tests for graph algorithms
- Integration tests for simulation scenarios
- Performance benchmarks for large networks

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/new-feature`)
3. Commit your changes (`git commit -am 'Add new feature'`)
4. Push to the branch (`git push origin feature/new-feature`)
5. Create a Pull Request

### Guidelines
- Ensure code compiles with C++14 an above
- Add documentation for new features
- Test changes thoroughly
- Follow existing code style

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Acknowledgments

- **Data Sources**: KeNHA (Kenya National Highways Authority), KRB (Kenya Roads Board)
- **Libraries**: fmt by Victor Zverovich, nlohmann/json by Niels Lohmann
- **Build Tools**: CMake, vcpkg, Microsoft Visual Studio

## Future Enhancements

- Real-time traffic simulation with time-based flow
- GUI visualization using SFML or Qt
- Machine learning integration for traffic prediction
- Multi-threaded simulation for performance
- Web API for route planning
- Mobile application interface
- Integration with GPS and real-time traffic data

## Troubleshooting

### Common Build Issues

1. **vcpkg not found**: Ensure vcpkg is installed and in PATH
2. **CMake version**: Upgrade to CMake 3.21+
3. **MSVC version**: Use Visual Studio 2019+ with C++20 support

### Runtime Issues

1. **Data file not found**: Ensure `data/` directory contains required JSON files
2. **Memory issues**: For large networks, consider Release build
3. **Performance**: Use Release configuration for production runs

## Contact

For questions, issues, or contributions, please open an issue on the GitHub repository.