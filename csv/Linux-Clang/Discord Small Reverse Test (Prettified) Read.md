
----
### Discord Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 945.353 | 0.0379762 | 1403.87ms | 6701 | 2560 | 16871.5 | 6759.99 | 0.0461105 | 5.46992 | 23.4302 | 4.59185 | 0.00500036 | 0.000127138 | 7.42077e-05 | 1(Win) | true |
| simdjson (ondemand) | 313.02 | 0.221068 | 2763.8ms | 6701 | 80 | 162959 | 20415.8 | 0.00759156 | 16.2542 | 84.017 | 16.1337 | 0.032816 | 8.39427e-05 | 3.35771e-05 | 2(Loss) | true |
