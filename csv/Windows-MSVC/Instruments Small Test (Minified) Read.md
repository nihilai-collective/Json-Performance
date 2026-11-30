
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2223.47 | 0.0961284 | 203.743ms | 4669 | 4890 | 18121.7 | 2002.6 | 0.0731196 | 1.35403 | 1(Win) | true |
| Jsonifier (two-stage) | 1405.09 | 0.0769017 | 320.821ms | 4669 | 4890 | 29041.5 | 3168.98 | 0.424902 | 2.14986 | 2(Loss) | true |
| Glaze | 1333.33 | 0.128823 | 336.961ms | 4669 | 1280 | 23690.2 | 3339.53 | 0.144833 | 2.26594 | 3(Loss) | true |
| simdjson (ondemand) | 907.613 | 0.0651505 | 492.884ms | 4669 | 4890 | 49956.4 | 4905.95 | 0.0672017 | 3.33504 | 4(Loss) | true |
