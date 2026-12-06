
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1800.89 | 0.0205474 | 7324.79ms | 124597 | 2560 | 470538 | 65981.2 | 0.0397144 | 2.81092 | 12.1459 | 2.25355 | 0.00682685 | 1.15654e-05 | 6.65897e-06 | 1(Win) | true |
| simdjson (ondemand) | 1568.44 | 0.0472036 | 8292.67ms | 124597 | 320 | 409239 | 75759.8 | 0.0180496 | 3.23172 | 12.9524 | 2.37493 | 0.00990912 | 3.58656e-06 | 1.25404e-06 | 2(Loss) | true |
