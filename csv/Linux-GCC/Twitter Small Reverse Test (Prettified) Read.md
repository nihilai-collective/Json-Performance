
----
### Twitter Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1082.08 | 0.147023 | 1056.8ms | 3770 | 160 | 3818.17 | 3322.63 | 0.0498724 | 4.81528 | 19.8029 | 3.63475 | 0.00291114 | 3.64721e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 524.654 | 0.0296947 | 1411.35ms | 3770 | 4890 | 20248.9 | 6852.8 | 0.0754605 | 9.83351 | 43.7761 | 8.75995 | 0.00934577 | 0.000104473 | 5.78781e-05 | 2(Loss) | true |
