
----
### Twitter Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 698.892 | 0.0418099 | 9384.61ms | 264040 | 1280 | 2.90461e+07 | 360296 | 0.0430519 | 7.2356 | 27.4171 | 5.04235 | 0.0282923 | 0.00107215 | 0.000103 | 1(Win) | true |
| simdjson (ondemand) | 307.124 | 0.0876368 | 5220.49ms | 264040 | 320 | 1.6521e+08 | 819892 | 0.061494 | 16.4118 | 64.2628 | 13.0614 | 0.0902745 | 0.000503262 | 0.000125159 | 2(Loss) | true |
