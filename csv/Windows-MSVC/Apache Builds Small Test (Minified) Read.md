
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1188.2 | 0.195231 | 220.345ms | 2632 | 80 | 1360.76 | 2112.5 | 0 | 2.05422 | 1(Win) | true |
| Jsonifier (two-stage) | 1032.59 | 0.415718 | 242.389ms | 2632 | 2560 | 261431 | 2430.86 | 0.383921 | 2.36456 | 2(Loss) | true |
| Glaze | 848.714 | 0.206401 | 313.316ms | 2632 | 80 | 2981.01 | 2957.5 | 0.0844595 | 2.89364 | 3(Loss) | true |
| simdjson (ondemand) | 754.058 | 0.152974 | 345.329ms | 2632 | 80 | 2074.37 | 3328.75 | 0.336826 | 3.25148 | 4(Loss) | true |
