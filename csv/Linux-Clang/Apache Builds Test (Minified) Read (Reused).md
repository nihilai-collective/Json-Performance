
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2092.25 | 0.0462334 | 6366.17ms | 94653 | 640 | 254643 | 43144 | 0.0135755 | 2.42365 | 11.5993 | 2.07745 | 0.00561147 | 7.46146e-06 | 3.25201e-06 | 1(Win) | true |
| simdjson (ondemand) | 1658.33 | 0.125787 | 7416.28ms | 94653 | 80 | 375048 | 54433.2 | 0.0229587 | 3.07347 | 12.7929 | 2.23423 | 0.00974877 | 7.65956e-06 | 3.56566e-06 | 2(Loss) | true |
