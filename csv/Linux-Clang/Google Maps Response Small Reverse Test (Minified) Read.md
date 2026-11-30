
----
### Google Maps Response Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 761.286 | 0.0593518 | 1267.89ms | 4390 | 160 | 1704.6 | 5499.42 | 0.0859579 | 6.81703 | 29.1993 | 5.90911 | 0.0108471 | 4.27107e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 705.238 | 0.0319757 | 1314.64ms | 4390 | 4890 | 17620.1 | 5936.48 | 0.0862641 | 7.34229 | 32.8501 | 6.04214 | 0.0111971 | 7.09458e-05 | 1.87729e-05 | 2(Loss) | true |
