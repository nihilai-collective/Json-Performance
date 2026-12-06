
----
### Google Maps Response Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1641.2 | 0.072772 | 2223.86ms | 25388 | 40 | 4610.25 | 14752.6 | 0.02976 | 3.14774 | 14.4846 | 2.78915 | 0.00691764 | 3.44651e-05 | 2.65874e-05 | 1(Win) | true |
| simdjson (ondemand) | 1467.47 | 0.0468325 | 2381.77ms | 25388 | 2560 | 152845 | 16499 | 0.120569 | 3.46214 | 15.1725 | 2.86127 | 0.00622249 | 1.74018e-05 | 4.43123e-06 | 2(Loss) | true |
