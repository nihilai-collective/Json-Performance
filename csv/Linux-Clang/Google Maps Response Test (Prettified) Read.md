
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14955.8 | 0.0534321 | 878.079ms | 25388 | 320 | 239.437 | 1618.89 | 0.0691536 | 0.353173 | 1.91331 | 0.118914 | 4.91128e-05 | 4.55432e-06 | 7.38538e-07 | 1(Win) | true |
| simdjson (stage-1) | 13737.9 | 0.182494 | 895.415ms | 25388 | 320 | 3310.24 | 1762.41 | 0.00585171 | 0.380718 | 1.77726 | 0.0767687 | 4.01272e-05 | 5.16977e-06 | 4.92359e-07 | 2(Loss) | true |
