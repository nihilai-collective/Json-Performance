
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 771.705 | 0.0324634 | 1299.84ms | 4630 | 4890 | 16871.6 | 5721.76 | 0.169094 | 6.6642 | 30.5896 | 5.95465 | 0.00353262 | 4.51399e-05 | 1.10421e-05 | 1(Win) | true |
| simdjson (ondemand) | 727.787 | 0.122957 | 1324.59ms | 4630 | 80 | 4451.96 | 6067.04 | 0.0335944 | 6.99528 | 32.7393 | 5.754 | 0.00394438 | 2.15983e-05 | 0 | 2(Loss) | true |
