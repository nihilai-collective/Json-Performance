
----
### Apache Builds Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1415.2 | 0.0171292 | 9133.72ms | 124597 | 4890 | 1.01149e+06 | 83963.2 | 0.00721565 | 3.57292 | 16.2631 | 3.25966 | 0.00842339 | 2.04635e-05 | 1.33486e-05 | 1(Win) | true |
| simdjson (ondemand) | 917.751 | 0.0278022 | 6980.15ms | 124597 | 2560 | 3.31714e+06 | 129474 | 0.0327031 | 5.51088 | 26.662 | 5.30052 | 0.00992512 | 2.34726e-05 | 1.90991e-05 | 2(Loss) | true |
