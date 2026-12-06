
----
### Discord Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 736.898 | 0.198956 | 1355.43ms | 4857 | 160 | 25023.9 | 6285.81 | 0.0960425 | 7.03374 | 29.9051 | 6.02388 | 0.00634908 | 2.31624e-05 | 1.02944e-05 | 1(Win) | true |
| simdjson (ondemand) | 228.495 | 0.103948 | 2776.53ms | 4857 | 40 | 17761.3 | 20271.7 | 0.172725 | 22.5936 | 115.891 | 22.3401 | 0.0420012 | 2.57361e-05 | 5.14721e-06 | 2(Loss) | true |
