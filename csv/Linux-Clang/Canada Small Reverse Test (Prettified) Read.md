
----
### Canada Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1768.86 | 0.178547 | 1347.48ms | 11579 | 40 | 4969.56 | 6242.77 | 0.122558 | 2.93425 | 14.3501 | 2.76829 | 0.000680111 | 2.80681e-05 | 1.94317e-05 | 1(Win) | true |
| simdjson (ondemand) | 1596.26 | 0.176329 | 1419.39ms | 11579 | 40 | 5951.7 | 6917.8 | 0.213484 | 3.24678 | 15.4462 | 2.70118 | 0.00172726 | 6.69315e-05 | 4.10225e-05 | 2(Loss) | true |
