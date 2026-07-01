# low-latency-candlestick-parser

## Overview
`low-latency-candlestick-parser` is a high-performance market-data processing project focused on parsing and aggregating candlestick (OHLCV) data with low latency. The repository combines a C++ core for speed-critical parsing and processing, with Python components for scripting, integration, or analysis workflows.

This setup is ideal for trading systems, quantitative research pipelines, and real-time analytics services that need fast and predictable handling of streaming candle data.

## Features
- **Low-latency candlestick parsing** optimized for real-time workloads
- **C++-first performance core** for throughput and deterministic behavior
- **Python integration layer** for rapid development and tooling
- **OHLCV-focused data handling** suitable for backtesting and live strategies
- **Modular architecture** designed for extension and custom data sources

## Tech Stack
- **C++ (84.3%)**: core parsing, data processing, and latency-sensitive paths
- **Python (15.7%)**: automation, scripting, and auxiliary workflows

## Installation

### Prerequisites
- A C++ compiler with modern standard support (GCC/Clang/MSVC)
- CMake (recommended for native builds)
- Python 3.9+ (for Python utilities/bindings)
- Git

### 1) Clone the repository
```bash
git clone https://github.com/mystiboom/low-latency-candlestick-parser.git
cd low-latency-candlestick-parser
```

### 2) Build the C++ components
> Adjust commands if this repository uses a different build layout.

```bash
mkdir -p build
cd build
cmake ..
cmake --build . --config Release -j
```

### 3) (Optional) Set up Python environment
From the repository root:

```bash
python -m venv .venv
source .venv/bin/activate   # On Windows: .venv\Scripts\activate
pip install -U pip
pip install -r requirements.txt
```

## Usage

### Example: Run parser on a candlestick stream/file (generic)
```bash
# Example binary name may differ based on repository source
./build/candlestick_parser --input data/candles.csv --format csv --symbol BTCUSDT
```

### Example: Python workflow
```python
# Illustrative usage; adapt imports and APIs to actual module names
from parser import CandleParser

parser = CandleParser(interval="1m")

for row in [
    {"ts": 1710000000, "open": 64000.0, "high": 64120.5, "low": 63980.3, "close": 64050.2, "volume": 12.4},
    {"ts": 1710000060, "open": 64050.2, "high": 64100.0, "low": 64020.0, "close": 64080.7, "volume": 9.1},
]:
    candle = parser.parse(row)
    print(candle)
```

### Expected candlestick schema
Most systems in this domain consume the following fields:
- `timestamp`
- `open`
- `high`
- `low`
- `close`
- `volume`

## Repository Structure (Suggested)
> Update this section to match actual files/directories in the repository.

```text
.
├── cpp/                  # C++ sources for low-latency parser engine
├── python/               # Python wrappers/utilities/examples
├── include/              # Public C++ headers
├── tests/                # Unit/integration tests
├── benchmarks/           # Performance benchmarks
├── data/                 # Sample candle datasets
└── CMakeLists.txt        # Native build configuration
```

## Performance Notes
- Compile with `Release` and architecture optimizations where appropriate.
- Benchmark with realistic market burst patterns to validate tail latency.
- Prefer lock-free or low-contention data structures on hot paths.

## Development

### Run tests
```bash
ctest --test-dir build --output-on-failure
```

### Lint/format (if configured)
```bash
# C++
clang-format -i $(find . -name "*.hpp" -o -name "*.cpp")

# Python
ruff check .
black .
```

## Roadmap Ideas
- Exchange-specific adapters (WebSocket/REST ingestion)
- SIMD parsing paths for structured text/binary formats
- Python wheel packaging for easier installation
- Extended metrics and observability hooks

## Contributing
Contributions are welcome.
1. Fork the repository
2. Create a feature branch
3. Add/modify tests
4. Open a pull request with a clear description of performance impact

## License
Add your project license here (e.g., MIT, Apache-2.0, GPL-3.0).
