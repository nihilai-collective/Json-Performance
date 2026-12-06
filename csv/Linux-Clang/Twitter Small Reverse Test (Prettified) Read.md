
----
### Twitter Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 986.814 | 0.0539512 | 1088.15ms | 3808 | 160 | 630.734 | 3680.12 | 0.0259775 | 5.2788 | 21.645 | 4.07983 | 0.00437073 | 4.59559e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 487.124 | 0.0649359 | 1463.92ms | 3808 | 1280 | 29998.2 | 7455.17 | 0.214488 | 10.5131 | 48.1799 | 8.21718 | 0.0101993 | 4.67765e-05 | 6.77029e-06 | 2(Loss) | true |
