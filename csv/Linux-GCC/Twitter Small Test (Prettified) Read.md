
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2868.05 | 0.131232 | 842.757ms | 3770 | 1280 | 3464.15 | 1253.59 | 0.361336 | 1.84311 | 6.88382 | 1.1626 | 0.000458596 | 5.03564e-05 | 2.59035e-05 | 1(Win) | true |
| simdjson (ondemand) | 2650.4 | 0.155023 | 853.201ms | 3770 | 30 | 132.671 | 1356.53 | 0.0147456 | 1.96798 | 7.40133 | 1.16897 | 0.000530504 | 0.000221043 | 5.30504e-05 | 2(Loss) | true |
