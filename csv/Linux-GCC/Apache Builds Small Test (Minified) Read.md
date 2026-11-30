
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1919.99 | 0.0713491 | 867.291ms | 2632 | 2560 | 2227.36 | 1307.33 | 0.00394394 | 2.73569 | 10.2432 | 1.91489 | 0.00131109 | 5.92171e-05 | 7.71752e-06 | 1(Win) | true |
| simdjson (ondemand) | 1543.4 | 0.0626121 | 895.192ms | 2632 | 1280 | 1327.22 | 1626.33 | 0.0577079 | 3.36072 | 11.6531 | 2.15008 | 0.00226094 | 6.82703e-05 | 2.16684e-05 | 2(Loss) | true |
