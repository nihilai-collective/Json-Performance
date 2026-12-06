
----
### Twitter Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1157.85 | 0.100974 | 6735.15ms | 631514 | 320 | 8.82743e+07 | 520153 | 0.160674 | 4.40738 | 16.3821 | 3.15929 | 0.0213759 | 0.006534 | 4.22695e-05 | 1(Win) | true |
| simdjson (ondemand) | 596.893 | 0.0772523 | 6409.14ms | 631514 | 320 | 1.94422e+08 | 1.00899e+06 | 0.113236 | 8.46234 | 35.0077 | 7.07887 | 0.0436744 | 0.00616916 | 6.35427e-05 | 2(Loss) | true |
