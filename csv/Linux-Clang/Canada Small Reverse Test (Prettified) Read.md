
----
### Canada Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1800.59 | 0.108784 | 1337.8ms | 11579 | 160 | 7121.45 | 6132.78 | 0.0270138 | 2.8783 | 14.0565 | 2.65507 | 0.00122744 | 1.83522e-05 | 5.3977e-07 | 1(Win) | true |
| simdjson (ondemand) | 1589.16 | 0.0306625 | 1415.32ms | 11579 | 4890 | 22198.9 | 6948.69 | 0.105501 | 3.25551 | 15.5344 | 2.715 | 0.0016883 | 6.38805e-05 | 3.63114e-05 | 2(Loss) | true |
