
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14734.9 | 0.0751756 | 884.104ms | 25388 | 640 | 976.548 | 1643.16 | 0.0538876 | 0.358138 | 1.85162 | 0.103277 | 4.38199e-05 | 5.3544e-06 | 4.92359e-07 | 1(Win) | true |
| simdjson (stage-1) | 13765.4 | 0.0686445 | 902.48ms | 25388 | 80 | 116.623 | 1758.9 | 0.0142154 | 0.377053 | 1.97822 | 0.0768867 | 0.000143769 | 9.35481e-06 | 2.95415e-06 | 2(Loss) | true |
