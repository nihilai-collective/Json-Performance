
----
### Apache Builds Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1823.98 | 0.0819441 | 8537.96ms | 124597 | 320 | 911929 | 65146 | 0.00251844 | 2.78571 | 13.3233 | 2.60662 | 0.00601198 | 8.35193e-06 | 3.411e-06 | 1(Win) | true |
| simdjson (ondemand) | 1077.08 | 0.0600775 | 6639.3ms | 124597 | 640 | 2.81141e+06 | 110322 | 0.203882 | 4.69566 | 23.7524 | 4.65518 | 0.00732006 | 1.66788e-05 | 1.19887e-05 | 2(Loss) | true |
