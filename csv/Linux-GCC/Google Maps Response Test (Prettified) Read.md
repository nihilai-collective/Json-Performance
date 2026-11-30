
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2812.57 | 0.0260397 | 1590.11ms | 25388 | 4890 | 24571.5 | 8608.45 | 0.0114535 | 1.82414 | 8.75063 | 1.55004 | 0.00197097 | 1.64804e-05 | 6.37146e-06 | 1(Win) | true |
| simdjson (ondemand) | 2297.53 | 0.0230213 | 1785.46ms | 25388 | 4890 | 28780.7 | 10538.2 | 0.0857833 | 2.22901 | 9.63932 | 1.70667 | 0.00261696 | 1.38787e-05 | 5.37265e-06 | 2(Loss) | true |
