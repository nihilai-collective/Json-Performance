
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2072.42 | 0.069292 | 850.077ms | 2821 | 1280 | 1035.69 | 1298.15 | 0.00662042 | 2.52265 | 9.1106 | 1.60298 | 0.000654965 | 5.04032e-05 | 1.55087e-05 | 1(Win) | true |
| simdjson (ondemand) | 1988.01 | 0.0449529 | 856.634ms | 2821 | 640 | 236.845 | 1353.27 | 0.143773 | 2.66622 | 9.94647 | 1.53456 | 0.00052508 | 1.21854e-05 | 5.53882e-07 | 2(Loss) | true |
