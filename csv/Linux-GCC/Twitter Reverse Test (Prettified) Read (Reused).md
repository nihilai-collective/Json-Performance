
----
### Twitter Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1236.35 | 0.0717689 | 6527.35ms | 631514 | 640 | 7.82226e+07 | 487125 | 0.198425 | 4.14502 | 15.7536 | 3.01717 | 0.0192149 | 0.000816084 | 1.97516e-05 | 1(Win) | true |
| simdjson (ondemand) | 613.371 | 0.113382 | 6347.53ms | 631514 | 160 | 1.98303e+08 | 981884 | 0.0317923 | 8.18998 | 34.3805 | 6.93727 | 0.0416903 | 0.00100989 | 3.58068e-05 | 2(Loss) | true |
