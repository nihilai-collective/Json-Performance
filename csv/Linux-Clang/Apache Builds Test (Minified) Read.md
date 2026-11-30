
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1438.53 | 0.0265459 | 7031.36ms | 94653 | 4890 | 1.35686e+06 | 62750.3 | 0.102057 | 3.50819 | 15.1273 | 2.9308 | 0.010235 | 3.84009e-05 | 2.96898e-05 | 1(Win) | true |
| simdjson (ondemand) | 1245.38 | 0.0143604 | 8015.17ms | 94653 | 4890 | 529800 | 72482.7 | 0.00804739 | 4.05943 | 16.6132 | 3.10284 | 0.0120603 | 3.95374e-05 | 2.97135e-05 | 2(Loss) | true |
