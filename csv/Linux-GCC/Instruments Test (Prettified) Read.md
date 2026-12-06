
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14004.1 | 0.0269053 | 1977.08ms | 183677 | 40 | 453.036 | 12508.3 | 0.0391893 | 0.369171 | 1.98065 | 0.113117 | 3.44354e-05 | 1.08887e-06 | 1.36108e-07 | 1(Win) | true |
| simdjson (stage-1) | 13301.5 | 0.024147 | 2040.96ms | 183677 | 1280 | 12943.4 | 13169.1 | 0.109092 | 0.388659 | 2.13402 | 0.0823457 | 3.83656e-05 | 3.19855e-06 | 2.10968e-06 | 2(Loss) | true |
