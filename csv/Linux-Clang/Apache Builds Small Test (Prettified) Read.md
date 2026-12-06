
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2949.94 | 0.0925247 | 111.696ms | 3370 | 80 | 81.2905 | 1089.47 | 0.0987688 | 0.818257 | 1(Win) | true |
| Jsonifier (two-stage) | 2860.72 | 0.225124 | 114.955ms | 3370 | 4890 | 31279.5 | 1123.45 | 0.067739 | 0.84318 | 2(Loss) | true |
| Glaze | 2179.15 | 0.0932117 | 148.337ms | 3370 | 30 | 56.6954 | 1474.83 | 0.249235 | 1.11407 | 3(Loss) | true |
| simdjson (ondemand) | 1805.79 | 0.103851 | 183.115ms | 3370 | 80 | 273.297 | 1779.76 | 0.119956 | 1.35098 | 4(Loss) | true |
