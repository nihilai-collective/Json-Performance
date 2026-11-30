
----
### Canada Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 781.342 | 0.106007 | 1289.37ms | 4630 | 640 | 22968.3 | 5651.19 | 0.00135478 | 6.62901 | 33.189 | 6.51231 | 0.00322827 | 8.60556e-05 | 2.96976e-05 | 1(Win) | true |
| simdjson (ondemand) | 675.028 | 0.0877598 | 1378.64ms | 4630 | 640 | 21090.7 | 6541.23 | 0.128109 | 7.6518 | 37.0814 | 6.71534 | 0.00408174 | 6.04077e-05 | 2.46355e-05 | 2(Loss) | true |
