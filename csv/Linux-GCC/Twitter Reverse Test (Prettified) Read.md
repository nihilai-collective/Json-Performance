
----
### Twitter Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 898.154 | 0.0638107 | 10000.3ms | 360584 | 640 | 3.82013e+07 | 382874 | 0.0619252 | 5.67249 | 21.1074 | 3.89726 | 0.0226499 | 0.00284175 | 9.9721e-05 | 1(Win) | true |
| simdjson (ondemand) | 439.763 | 0.109843 | 10021.6ms | 360584 | 640 | 4.72175e+08 | 781966 | 0.0852081 | 11.4086 | 46.84 | 9.44663 | 0.0510252 | 0.000506123 | 5.37496e-05 | 2(Loss) | true |
