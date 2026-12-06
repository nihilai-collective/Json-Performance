
----
### Twitter Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 817.922 | 0.0748777 | 1057.21ms | 2889 | 1280 | 8143.04 | 3368.49 | 0.0567207 | 6.34652 | 26.8851 | 5.11631 | 0.00258199 | 7.43661e-05 | 8.65351e-06 | 1(Win) | true |
| simdjson (ondemand) | 372.038 | 0.0419065 | 1462.42ms | 2889 | 2560 | 24656.1 | 7405.61 | 0.0054016 | 13.8975 | 64.0564 | 10.9965 | 0.014513 | 9.55943e-05 | 2.24451e-05 | 2(Loss) | true |
