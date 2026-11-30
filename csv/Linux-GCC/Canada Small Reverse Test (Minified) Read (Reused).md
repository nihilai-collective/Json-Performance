
----
### Canada Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 850.275 | 0.05642 | 1341.63ms | 4630 | 1280 | 10988 | 5193.04 | 0.0283953 | 6.02581 | 27.3646 | 5.39417 | 0.00370663 | 3.88094e-05 | 5.73704e-06 | 1(Win) | true |
| simdjson (ondemand) | 806.868 | 0.147172 | 1374ms | 4630 | 160 | 10378.3 | 5472.41 | 0.02239 | 6.31154 | 31.0356 | 5.59395 | 0.00255805 | 6.61447e-05 | 1.34989e-05 | 2(Loss) | true |
