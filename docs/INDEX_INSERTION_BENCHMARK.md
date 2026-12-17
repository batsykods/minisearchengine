# Index insertion benchmark

Run a Release build: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release, then cmake --build build --config Release --target index_insertion_benchmark. Run build/index_insertion_benchmark (or build/Release/index_insertion_benchmark.exe with Visual Studio).

The benchmark measures insertion only for ascending and descending document IDs at 1,000, 5,000 and 10,000 documents, with three repetitions each. It checks sorted unique postings, term frequencies, document lengths and token totals outside the timed region. The CSV reports elapsed milliseconds. Compare medians on the same machine. No timing thresholds or performance claims are assumed. The existing sorted-vector representation is preserved until measured evidence justifies a change.
