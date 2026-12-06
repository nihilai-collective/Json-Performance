
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1882.12 | 0.0347271 | 1309.85ms | 11579 | 4890 | 20299.9 | 5867.1 | 0.055876 | 2.74452 | 12.9927 | 2.48199 | 0.00059603 | 6.71479e-05 | 2.30832e-05 | 1(Win) | true |
| simdjson (ondemand) | 1753.69 | 0.257764 | 1348.79ms | 11579 | 80 | 21075.1 | 6296.77 | 0.00039703 | 2.95137 | 13.8224 | 2.33932 | 0.00098778 | 3.45453e-05 | 8.63632e-06 | 2(Loss) | true |
