
----
### Apache Builds Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1839.05 | 0.0876673 | 8394.43ms | 124597 | 160 | 513364 | 64612.3 | 0.0504487 | 2.74856 | 13.581 | 2.64662 | 0.00499967 | 2.80906e-06 | 3.51132e-07 | 1(Win) | true |
| simdjson (ondemand) | 1092.29 | 0.0463497 | 6584.8ms | 124597 | 640 | 1.62711e+06 | 108786 | 0.392634 | 4.62911 | 23.798 | 4.6611 | 0.00900886 | 1.46347e-05 | 9.3677e-06 | 2(Loss) | true |
