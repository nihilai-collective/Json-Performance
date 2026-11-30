
----
### Apache Builds Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1160.25 | 0.0457449 | 8539.77ms | 94653 | 1280 | 1.6213e+06 | 77800.8 | 0.00375673 | 4.36211 | 20.3467 | 4.12987 | 0.0101141 | 2.51082e-05 | 1.60867e-05 | 1(Win) | true |
| simdjson (ondemand) | 696.851 | 0.0666393 | 7019.4ms | 94653 | 640 | 4.76902e+06 | 129537 | 0.110245 | 7.29173 | 34.1522 | 7.06774 | 0.0121195 | 0.000126251 | 0.000105963 | 2(Loss) | true |
