
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1875.24 | 0.0489713 | 415.333ms | 8051 | 320 | 1286.53 | 4094.43 | 0.00816725 | 1(Win) | true |
| Jsonifier (two-stage) | 1657.73 | 0.102135 | 466.559ms | 8051 | 2560 | 57288 | 4631.67 | 0.137271 | 2(Loss) | true |
| Glaze | 1265.2 | 0.0957737 | 612.522ms | 8051 | 2560 | 86479.6 | 6068.63 | 0.020542 | 3(Loss) | true |
| simdjson (ondemand) | 1002.07 | 0.0847252 | 770.545ms | 8051 | 2560 | 107887 | 7662.19 | 0.0298812 | 4(Loss) | true |
