
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1917.94 | 0.0905492 | 1297.66ms | 11579 | 40 | 1087.18 | 5757.52 | 0.0537267 | 2.70527 | 12.1139 | 2.29623 | 0.00147897 | 1.72726e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1826.86 | 0.0447026 | 1328.49ms | 11579 | 4890 | 35703.1 | 6044.58 | 0.149014 | 2.83218 | 13.5677 | 2.35262 | 0.00115291 | 5.68337e-05 | 3.38035e-05 | 2(Loss) | true |
