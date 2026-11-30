
----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15913.8 | 0.0794662 | 926.735ms | 31235 | 4890 | 10819.6 | 1871.84 | 0.0790766 | 0.321872 | 1.42987 | 0.239059 | 9.44355e-05 | 1.07765e-05 | 4.33419e-06 | 1(Win) | true |
| Glaze | 5170.69 | 0.13722 | 1317.52ms | 31235 | 1280 | 79988.7 | 5760.93 | 0.0847885 | 0.979544 | 3.70088 | 0.65337 | 0.00230958 | 2.35363e-05 | 1.18057e-05 | 2(Loss) | true |
